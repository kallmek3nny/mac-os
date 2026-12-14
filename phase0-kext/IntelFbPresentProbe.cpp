//
//  IntelFbPresentProbe.cpp
//
//  The Gen12 inherited-framebuffer presenter. See IntelFbPresentProbe.hpp for
//  what this class is and is not; the short version is that it adopts a scanout
//  the firmware already programmed, describes it to IOKit, and writes nothing to
//  the GPU -- not one register.
//
//  IntelFbPresent.hpp validates the plane and IntelTiming.hpp decodes its
//  nominal timing. All BAR reads pass through regRead32() during startup.
//

#include "IntelFbPresentProbe.hpp"

OSDefineMetaClassAndStructors(IntelFbPresentProbe, IOFramebuffer);

#define IGLOG(fmt, ...) IOLog("IntelFbPresentProbe: " fmt "\n", ## __VA_ARGS__)

#define super IOFramebuffer

//
// ---- lifecycle -------------------------------------------------------------
//

bool IntelFbPresentProbe::init(OSDictionary *dict)
{
    if (!super::init(dict))
        return false;

    fPCIDevice      = nullptr;
    fBar0Map        = nullptr;
    fBar0Base       = nullptr;
    fBar0Length     = 0;
    fApertureBytes  = 0;
    fApertureRange  = nullptr;
    fDeviceId       = 0;
    fTiming         = {};

    fCtl            = IG_PRESENT_INVALID32;
    fStride         = IG_PRESENT_INVALID32;
    fSize           = IG_PRESENT_INVALID32;
    fSurf           = IG_PRESENT_INVALID32;

    //
    // fPresentVerdict is zeroed here and zero IS IG_PRESENT_OK. That is why
    // fSampleTaken exists and why it is initialised false: a verdict field alone
    // cannot separate "the group was read and accepted" from "the group was never
    // read", and an initialiser zero that reads as the success code is exactly
    // the shape that put three fabricated register words into the NVIDIA track's
    // IORegistry.
    //
    // The four sample words above are initialised to the REFUSAL sentinel rather
    // than to zero for the same asymmetry, one level down: zero is a legal value
    // for every one of them (handoff15 SS2 -- every unprogrammed display page on
    // this silicon reads 0x00000000), so a zero here would be indistinguishable
    // from a register that genuinely read all-clear.
    //
    fPresentVerdict = IG_PRESENT_OK;
    fSampleTaken    = false;

    return true;
}

void IntelFbPresentProbe::free(void)
{
    OSSafeReleaseNULL(fApertureRange);
    unmapBar0();
    OSSafeReleaseNULL(fPCIDevice);

    super::free();
}

bool IntelFbPresentProbe::start(IOService *provider)
{
    fPCIDevice = OSDynamicCast(IOPCIDevice, provider);
    if (fPCIDevice == nullptr) {
        IGLOG("start: provider is not an IOPCIDevice");
        return false;
    }
    fPCIDevice->retain();

    fDeviceId = fPCIDevice->configRead16(kIOPCIConfigDeviceID);
    IGLOG("start: device id 0x%04x, tiger lake %s",
          fDeviceId, igIsTglDevice(fDeviceId) ? "yes" : "no");

    if (!mapBar0())
        goto fail;

    if (!describeAperture())
        goto fail;

    //
    // THE ONE SAMPLE. Four reads, judged once, and never re-read for the
    // lifetime of the attachment -- see the header for why a re-read is worse
    // than a stale answer.
    //
    if (!samplePlane()) {
        IGLOG("start: refusing to attach -- the inherited plane is not "
              "presentable (%s)", igPresentVerdictName(fPresentVerdict));
        goto fail;
    }

    //
    // The range IOKit maps as the framebuffer, built only now that the verdict
    // has accepted the sample, so fApertureRange is never the whole BAR.
    // IOFramebuffer fetches it with getApertureRange(kIOFBSystemAperture) and
    // reports a VENDOR_BUG (IOLog, or panic) when its length is zero or shorter
    // than the mode needs -- apple-oss-distributions/IOGraphics main,
    // IOGraphicsFamily/IOFramebuffer.cpp:10399-10428. The in-tree model of a
    // framebuffer answering that call is IONDRVFramebuffer::getApertureRange,
    // IONDRVSupport/IONDRVFramebuffer.cpp:1997.
    //
    if (!sliceScanout())
        goto fail;

    sampleTiming();
    publishPresentation();

    // IOFramebuffer::start registers the service. An immediate client may
    // query both the mode and the aperture before that call returns.
    if (!super::start(provider)) {
        IGLOG("start: super::start() declined");
        goto fail;
    }

    IGLOG("start: complete -- presenting %ux%u, %u bpp, %u bytes per row",
          igPresentWidth(fCtl, fStride, fSize, fSurf, fApertureBytes),
          igPresentHeight(fCtl, fStride, fSize, fSurf, fApertureBytes),
          igPresentBitsPerPixel(fCtl, fStride, fSize, fSurf, fApertureBytes),
          igPresentBytesPerRow(fCtl, fStride, fSize, fSurf, fApertureBytes));
    return true;

fail:
    fSampleTaken = false;
    OSSafeReleaseNULL(fApertureRange);
    unmapBar0();
    OSSafeReleaseNULL(fPCIDevice);
    return false;
}

void IntelFbPresentProbe::stop(IOService *provider)
{
    IGLOG("stop");

    super::stop(provider);
    fSampleTaken = false;
    OSSafeReleaseNULL(fApertureRange);
    unmapBar0();
    OSSafeReleaseNULL(fPCIDevice);
}

//
// ---- the two mappings ------------------------------------------------------
//
// They are DIFFERENT BARs and the fields holding their lengths are deliberately
// separate. BAR0 supplies the plane and mode timing registers.
// the aperture is the graphics memory the scanout surface itself lives in.
// igPresentVerdict() takes the APERTURE size, because what it checks is whether
// the surface's byte extent fits the memory holding it -- handing it a register
// window length would compare a framebuffer extent against the size of a
// register file, and the comparison would be arithmetically fine and mean
// nothing.
//

bool IntelFbPresentProbe::mapBar0(void)
{
    IODeviceMemory *bar =
        fPCIDevice->getDeviceMemoryWithRegister(IG_PRESENT_BAR0_REGISTER);
    if (bar == nullptr) {
        IGLOG("mapBar0: no device memory for BAR register 0x%x",
              (unsigned) IG_PRESENT_BAR0_REGISTER);
        return false;
    }

    fBar0Map = bar->map();
    if (fBar0Map == nullptr) {
        IGLOG("mapBar0: map() failed");
        return false;
    }

    fBar0Base = (volatile UInt8 *) fBar0Map->getVirtualAddress();
    if (fBar0Base == nullptr) {
        IGLOG("mapBar0: mapping has no virtual address");
        OSSafeReleaseNULL(fBar0Map);
        return false;
    }

    //
    // IOByteCount is 64 bits and fBar0Length is IGU64 for that reason. The
    // narrowing is ASYMMETRIC: 0x1_0000_0000 truncates to 0, which refuses
    // everything and is loudly wrong; 0x1_0007_0000 truncates to 0x70000, which
    // ACCEPTS reads it should refuse. The second direction scribbles.
    //
    IOByteCount length = fBar0Map->getLength();
    fBar0Length = (IGU64) length;

    IGLOG("mapBar0: %llu bytes at %p",
          (unsigned long long) fBar0Length, (void *) fBar0Base);

    //
    // A warning rather than a refusal, same call IntelDisplayProbe makes:
    // declining here would delete the IORegistry node that makes a short BAR
    // inspectable. regRead32()'s IG_READ_PAST_MAPPING arm is where the warning
    // acquires a consequence.
    //
    if (fBar0Length < IG_PRESENT_BAR0_EXPECTED) {
        IGLOG("mapBar0: WARNING BAR0 is %llu bytes, shorter than the 0x%x the "
              "display block needs -- reads past the end are undefined, not "
              "faults",
              (unsigned long long) fBar0Length, IG_PRESENT_BAR0_EXPECTED);
    }

    return true;
}

void IntelFbPresentProbe::unmapBar0(void)
{
    fBar0Base   = nullptr;
    fBar0Length = 0;
    OSSafeReleaseNULL(fBar0Map);
}

//
// The aperture is measured here and sliced in sliceScanout(), never mapped.
//
// getApertureRange() hands IOKit an IODeviceMemory and IOKit maps it itself when
// it wants the pixels; this class has no reason to hold a second virtual mapping
// of a surface it never touches. What describeAperture() needs is the
// aperture's LENGTH, because that is the one input igPresentVerdict() cannot
// derive from the four plane words.
//
// The whole-BAR range is NOT retained. IOPCIDevice.h says the IODeviceMemory
// getDeviceMemoryWithRegister() returns "is retained by the provider, so is
// valid while attached, or while any mappings to it exist. It should not be
// released by the caller." And the whole BAR is never what IOKit is handed.
//
bool IntelFbPresentProbe::describeAperture(void)
{
    IODeviceMemory *range =
        fPCIDevice->getDeviceMemoryWithRegister(IG_PRESENT_APERTURE_REGISTER);

    if (range == nullptr) {
        IGLOG("describeAperture: no device memory for BAR register 0x%x -- "
              "refusing", (unsigned) IG_PRESENT_APERTURE_REGISTER);
        return false;
    }

    IOByteCount bytes = range->getLength();
    fApertureBytes = (IGPR64) bytes;

    IGLOG("describeAperture: aperture is %llu bytes",
          (unsigned long long) fApertureBytes);

    //
    // A zero-length aperture is refused HERE rather than left for
    // igPresentVerdict() to catch, because the two refusals mean different
    // things: this one says the OS handed us a BAR with no extent, which is a
    // fact about the machine, while a SCANOUT refusal from the verdict says the
    // surface does not fit an aperture we DID measure. Collapsing them would
    // report a missing BAR as an oversized surface.
    //
    if (fApertureBytes == 0) {
        IGLOG("describeAperture: aperture has zero length -- refusing");
        return false;
    }

    return true;
}

//
// The scanout slice: the one range getApertureRange() ever hands IOKit.
//
// IOFramebuffer maps byte 0 of the kIOFBSystemAperture range as pixel (0,0), so
// handing it the whole GMADR puts every pixel IGPresentBaseOffset bytes away
// from where the plane actually scans out whenever PLANE_SURF is non-zero. The
// surface's offset within GMADR is its graphics address, because the aperture
// maps the GGTT one-to-one from offset 0.
//
// Built ONCE, after samplePlane() accepted, from the two IntelFbPresent.hpp
// helpers and nothing else -- no arithmetic over a register value here. Held in
// fApertureRange for the lifetime of the attachment; free(), stop() and
// start()'s fail path already release that field, so every exit releases the
// slice. fApertureRange stays nullptr until the slice exists, so no caller can
// be handed the whole BAR even inside start().
//
bool IntelFbPresentProbe::sliceScanout(void)
{
    if (!presentable()) {
        IGLOG("sliceScanout: not presentable (%s) -- refusing",
              igPresentVerdictName(fPresentVerdict));
        return false;
    }

    IODeviceMemory *gmadr =
        fPCIDevice->getDeviceMemoryWithRegister(IG_PRESENT_APERTURE_REGISTER);
    if (gmadr == nullptr) {
        IGLOG("sliceScanout: no device memory for BAR register 0x%x -- "
              "refusing", (unsigned) IG_PRESENT_APERTURE_REGISTER);
        return false;
    }

    IGPR32 offset = igPresentBaseOffset(fCtl, fStride, fSize, fSurf,
                                        fApertureBytes);
    IGPR64 extent = igPresentExtentBytes(fCtl, fStride, fSize, fSurf,
                                         fApertureBytes);

    //
    // withSubRange() refuses a slice that runs past the end of its parent, so a
    // nullptr here is an allocation failure or a slice igPresentVerdict() should
    // already have refused. Either way IOKit is handed nothing.
    //
    IODeviceMemory *slice =
        IODeviceMemory::withSubRange(gmadr, (IOPhysicalAddress) offset,
                                     (IOPhysicalLength) extent);
    if (slice == nullptr) {
        IGLOG("sliceScanout: withSubRange(0x%x, %llu) of the %llu-byte "
              "aperture failed -- refusing", (unsigned) offset,
              (unsigned long long) extent,
              (unsigned long long) fApertureBytes);
        return false;
    }

    OSSafeReleaseNULL(fApertureRange);
    fApertureRange = slice;

    IGLOG("sliceScanout: handing IOKit %llu bytes at aperture offset 0x%x",
          (unsigned long long) extent, (unsigned) offset);
    return true;
}

//
// ---- the read funnel -------------------------------------------------------
//
// Keep a single read path. The PLL and clock selection registers fall outside
// the plane window. Admit only those specific offsets on the measured device.
//
UInt32 IntelFbPresentProbe::regRead32(UInt32 offset)
{
    switch (igReadDecision(fBar0Base != nullptr, fBar0Length, offset)) {
    case IG_READ_UNMAPPED:
        IGLOG("regRead32(0x%x): BAR0 is not mapped", offset);
        return IG_MMIO_INVALID;

    case IG_READ_SENTINEL_OFFSET:
        IGLOG("regRead32: refusing IG_MMIO_INVALID -- an offset helper declined");
        return IG_MMIO_INVALID;

    case IG_READ_OUT_OF_POLICY:
        if (fDeviceId == IG_DEVICE_OBSERVED_2026_08_16 && igTimingExtraClockRegister(offset) &&
            (IGU64)offset + IG_MMIO_ACCESS_BYTES <= fBar0Length)
            break;
        IGLOG("regRead32(0x%x): outside the display policy range "
              "0x%x..0x%x -- refusing",
              offset, IG_DISPLAY_POLICY_BASE, IG_DISPLAY_POLICY_LIMIT);
        return IG_MMIO_INVALID;

    case IG_READ_PAST_MAPPING:
        IGLOG("regRead32(0x%x): BAR0 is only %llu bytes -- a %u-byte read here "
              "would land past the end of the mapping, refusing",
              offset, (unsigned long long) fBar0Length, IG_MMIO_ACCESS_BYTES);
        return IG_MMIO_INVALID;

    case IG_READ_OK:
        break;
    default:
        return IG_MMIO_INVALID;
    }

    return *(volatile UInt32 *) (fBar0Base + offset);
}

//
// ---- the one sample --------------------------------------------------------
//

bool IntelFbPresentProbe::samplePlane(void)
{
    fCtl    = regRead32(igPlaneReg(IG_PRESENT_PIPE, IG_PRESENT_PLANE,
                                   IG_PLANE_CTL));
    fStride = regRead32(igPlaneReg(IG_PRESENT_PIPE, IG_PRESENT_PLANE,
                                   IG_PLANE_STRIDE));
    fSize   = regRead32(igPlaneReg(IG_PRESENT_PIPE, IG_PRESENT_PLANE,
                                   IG_PLANE_SIZE));
    fSurf   = regRead32(igPlaneReg(IG_PRESENT_PIPE, IG_PRESENT_PLANE,
                                   IG_PLANE_SURF));

    //
    // Set BEFORE the verdict is computed and AFTER all four reads have returned.
    //
    // Before the verdict because the flag's claim is "the four reads happened",
    // which is now true regardless of what they returned -- a refused read is
    // still a read that was attempted, and igPresentVerdict() is what judges the
    // values. After the reads because a flag set first would report a group as
    // sampled on the one path where nothing was.
    //
    fSampleTaken = true;

    fPresentVerdict = igPresentVerdict(fCtl, fStride, fSize, fSurf,
                                       fApertureBytes);

    IGLOG("samplePlane: ctl=0x%08x stride=0x%08x size=0x%08x surf=0x%08x -> %s",
          fCtl, fStride, fSize, fSurf,
          igPresentVerdictName(fPresentVerdict));

    return fPresentVerdict == IG_PRESENT_OK;
}

// Optional timing evidence for the accepted plane. Read twice during start
// so a changing raster, link or PLL cannot supply a mixed mode description.
// The accessors below use only this cached result.
void IntelFbPresentProbe::sampleTiming(void)
{
    fTiming = {};
    if (fDeviceId != IG_DEVICE_OBSERVED_2026_08_16 ||
        fPCIDevice->configRead16(kIOPCIConfigVendorID) != IG_PCI_VENDOR_INTEL ||
        fBar0Length < (IGU64)IG_TIMING_TGL_DPLL0_CFGCR1 + IG_MMIO_ACCESS_BYTES)
        return;

    const UInt32 confReg = igTransConfReg(IG_TRANSCODER_A);
    const UInt32 conf = regRead32(confReg);
    if (igReadRefused(conf) || !igTransconfLive(conf)) return;
    const UInt32 offsets[] = {
        IG_TIMING_TRANS_A_HTOTAL, IG_TIMING_TRANS_A_HBLANK, IG_TIMING_TRANS_A_HSYNC,
        IG_TIMING_TRANS_A_VTOTAL, IG_TIMING_TRANS_A_VBLANK, IG_TIMING_TRANS_A_VSYNC,
        IG_TIMING_PIPE_A_SRC, IG_TIMING_TRANS_A_DDI_FUNC_CTL, IG_TIMING_DPCLKA_CFGCR0,
        IG_TIMING_DPLL0_ENABLE, IG_TIMING_DSSM, IG_TIMING_TGL_DPLL0_CFGCR0,
        IG_TIMING_TGL_DPLL0_CFGCR1, IG_TIMING_TRANS_A_LINK_M1, IG_TIMING_TRANS_A_LINK_N1
    };
    constexpr unsigned count = sizeof(offsets) / sizeof(offsets[0]);
    UInt32 words[count];
    for (unsigned i = 0; i < count; ++i) {
        words[i] = regRead32(offsets[i]);
        if (igReadRefused(words[i])) return;
    }
    for (unsigned i = 0; i < count; ++i)
        if (words[i] != regRead32(offsets[i])) return;
    if (regRead32(confReg) != conf) return;

    const IgTimingWords timing = {words[0], words[1], words[2], words[3], words[4], words[5], words[6]};
    const IgTimingClockWords clock = {words[7], words[8], words[9], words[10], words[11],
                                       words[12], words[13], words[14]};
    if (!igTimingForPlane(timing, clock, conf,
                          igPresentWidth(fCtl, fStride, fSize, fSurf, fApertureBytes),
                          igPresentHeight(fCtl, fStride, fSize, fSurf, fApertureBytes), fTiming))
        IGLOG("sampleTiming: inherited mode or clock could not be validated");
}

//
// The single guard every accessor runs first.
//
// It checks BOTH fields, and the redundancy with start()'s refusal is the point:
// this tree's fabricated-publication class has occurred five times, in two
// tracks, and every occurrence was a caller that had a refusal available and did
// not consult it. An accessor that trusts start() to have refused is exactly
// that shape -- correct today, silently wrong the moment somebody adds a path
// that attaches on a partial verdict.
//
// The equality against IG_PRESENT_OK is deliberate rather than a negation of any
// error arm: != IG_PRESENT_ERR_SAMPLE_REFUSED is true for a group refused as
// NOT_INHERITABLE, and would present a compressed surface as a plain one.
//
bool IntelFbPresentProbe::presentable(void) const
{
    return fSampleTaken && fPresentVerdict == IG_PRESENT_OK;
}

//
// ---- what we publish -------------------------------------------------------
//

void IntelFbPresentProbe::publishPresentation(void)
{
    //
    // The verdict and the sampled flag go FIRST and unconditionally, for the
    // reason handoff18 SS1d settled on for GSPEngineReadable: a flag that appears
    // only when something went wrong is indistinguishable from an older kext that
    // never published it. An absent key is a question, not an answer.
    //
    setProperty("IGPresentSampled", fSampleTaken);
    setProperty("IGPresentVerdict", igPresentVerdictName(fPresentVerdict));

    //
    // The four raw words, published because they are the evidence every number
    // below is derived from. An operator who disagrees with a decode needs the
    // input to it, not just the output.
    //
    setProperty("IGPresentPlaneCtl",    (UInt64) fCtl,    32);
    setProperty("IGPresentPlaneStride", (UInt64) fStride, 32);
    setProperty("IGPresentPlaneSize",   (UInt64) fSize,   32);
    setProperty("IGPresentPlaneSurf",   (UInt64) fSurf,   32);

    setProperty("IGPresentApertureBytes", (UInt64) fApertureBytes, 64);

    //
    // Everything below is a DECODE, and every one of them is behind the guard.
    //
    // Not because the accessors would fault -- they each re-derive the verdict
    // and answer the sentinel for a refused group, so they are safe to call. It
    // is because setProperty() with a sentinel is byte-identical to setProperty()
    // with a measurement, and publishing 0xFFFFFFFF as IGPresentWidth would put a
    // number in the IORegistry that looks like a width.
    //
    if (!presentable()) {
        IGLOG("publishPresentation: verdict is %s -- publishing the sample and "
              "no decode of it",
              igPresentVerdictName(fPresentVerdict));
        return;
    }

    setProperty("IGPresentWidth",
                (UInt64) igPresentWidth(fCtl, fStride, fSize, fSurf,
                                        fApertureBytes), 32);
    setProperty("IGPresentHeight",
                (UInt64) igPresentHeight(fCtl, fStride, fSize, fSurf,
                                         fApertureBytes), 32);
    setProperty("IGPresentBytesPerRow",
                (UInt64) igPresentBytesPerRow(fCtl, fStride, fSize, fSurf,
                                              fApertureBytes), 32);
    setProperty("IGPresentBitsPerPixel",
                (UInt64) igPresentBitsPerPixel(fCtl, fStride, fSize, fSurf,
                                               fApertureBytes), 32);
    setProperty("IGPresentComponentBits",
                (UInt64) igPresentComponentBits(fCtl, fStride, fSize, fSurf,
                                                fApertureBytes), 32);
    setProperty("IGPresentComponentCount",
                (UInt64) igPresentComponentCount(fCtl, fStride, fSize, fSurf,
                                                 fApertureBytes), 32);
    setProperty("IGPresentBaseOffset",
                (UInt64) igPresentBaseOffset(fCtl, fStride, fSize, fSurf,
                                             fApertureBytes), 64);
    setProperty("IGPresentExtentBytes",
                (UInt64) igPresentExtentBytes(fCtl, fStride, fSize, fSurf,
                                              fApertureBytes), 64);

    // A programmed mode clock does not measure frame delivery.
    setProperty("IGPresentRefreshIsMeasured", false);
    setProperty("IGPresentRefreshSource", fTiming.refresh16_16 ? "pipe-a-clock" : "fallback");
    setProperty("IGPresentRefresh16_16", (UInt64)(fTiming.refresh16_16 ? fTiming.refresh16_16 :
                IG_PRESENT_REFRESH_UNMEASURED), 32);
    if (fTiming.refresh16_16)
        setProperty("IGPresentPixelClockKHz", (UInt64)fTiming.pixelClockKHz, 32);
    else
        removeProperty("IGPresentPixelClockKHz");
}

//
// ---- IOFramebuffer ---------------------------------------------------------
//
// The eight pure virtuals, then the three concrete ones this class overrides.
// Every one of them consults presentable() first. That claim was FALSE between
// this file landing and 2026-08-20 -- getPixelFormatsForDisplayMode() had no
// guard while this line and its own comment both said it did. It is true as
// written now, and tests/test_intel_fb_present_shape.py is what keeps it true:
// the subject set is DERIVED from the APPLE_KEXT_OVERRIDE declarations in the
// header, so a ninth override added later reddens on the commit that adds it
// rather than joining a list nobody updated.
//

IODeviceMemory *IntelFbPresentProbe::getApertureRange(IOPixelAperture aperture)
{
    if (!presentable()) {
        IGLOG("getApertureRange: not presentable (%s) -- refusing",
              igPresentVerdictName(fPresentVerdict));
        return nullptr;
    }

    //
    // Exactly one aperture is described, so every other selector is refused
    // rather than answered with the system one. Answering the base range for an
    // unknown selector would hand IOKit a range that is correct for a different
    // question.
    //
    if (aperture != kIOFBSystemAperture) {
        IGLOG("getApertureRange: aperture %u is not kIOFBSystemAperture -- "
              "refusing", (unsigned) aperture);
        return nullptr;
    }

    if (fApertureRange == nullptr) {
        IGLOG("getApertureRange: no aperture range -- refusing");
        return nullptr;
    }

    //
    // Retained on the way out. Apple's callers release what they are handed, and
    // this class keeps its own reference for the lifetime of the attachment
    // because it may be asked again.
    //
    fApertureRange->retain();
    return fApertureRange;
}

const char *IntelFbPresentProbe::getPixelFormats(void)
{
    //
    // A NUL-NUL terminated list in Apple's format, which is why the literal ends
    // with an explicit \0 -- the string's own terminator closes the one entry and
    // this one closes the list. One entry, because the plane has one format and
    // this driver does not reformat it.
    //
    if (!presentable()) {
        IGLOG("getPixelFormats: not presentable (%s) -- returning an empty list",
              igPresentVerdictName(fPresentVerdict));
        return "\0";
    }

    return IO32BitDirectPixels "\0";
}

IOItemCount IntelFbPresentProbe::getDisplayModeCount(void)
{
    //
    // Zero when the group was refused, and that is the honest answer rather than
    // a defensive one: a framebuffer offering a mode over a surface it could not
    // describe is offering a mode it cannot honour.
    //
    if (!presentable())
        return 0;

    return IG_PRESENT_MODE_COUNT;
}

IOReturn IntelFbPresentProbe::getDisplayModes(IODisplayModeID *allDisplayModes)
{
    if (allDisplayModes == nullptr)
        return kIOReturnBadArgument;

    if (!presentable())
        return kIOReturnUnsupported;

    allDisplayModes[0] = IG_PRESENT_MODE_ID;
    return kIOReturnSuccess;
}

IOReturn IntelFbPresentProbe::getInformationForDisplayMode(
    IODisplayModeID displayMode,
    IODisplayModeInformation *info)
{
    if (info == nullptr)
        return kIOReturnBadArgument;

    if (!presentable())
        return kIOReturnUnsupported;

    //
    // The one mode is compared against, never assumed. IOKit is not obliged to
    // ask only about modes this class advertised.
    //
    if (displayMode != IG_PRESENT_MODE_ID) {
        IGLOG("getInformationForDisplayMode: mode %d is not the one inherited "
              "mode (%d) -- refusing", (int) displayMode, IG_PRESENT_MODE_ID);
        return kIOReturnBadArgument;
    }

    bzero(info, sizeof(*info));

    info->nominalWidth  = igPresentWidth(fCtl, fStride, fSize, fSurf,
                                         fApertureBytes);
    info->nominalHeight = igPresentHeight(fCtl, fStride, fSize, fSurf,
                                          fApertureBytes);

    info->refreshRate   = fTiming.refresh16_16 ? fTiming.refresh16_16 : IG_PRESENT_REFRESH_UNMEASURED;

    //
    // maxDepthIndex is the largest legal INDEX, not the count -- so one depth
    // means zero here. Writing the count would advertise a second depth that
    // getPixelInformation() refuses, and IOKit would be holding a depth this
    // class cannot describe.
    //
    info->maxDepthIndex = IG_PRESENT_DEPTH_COUNT - 1;

    return kIOReturnSuccess;
}

UInt64 IntelFbPresentProbe::getPixelFormatsForDisplayMode(
    IODisplayModeID displayMode,
    IOIndex depth)
{
    //
    // Apple's own drivers return 0 here and the value is vestigial -- the real
    // answer comes from getPixelInformation().
    //
    // THE GUARD BELOW IS BEHAVIOURALLY INERT AND IS KEPT ANYWAY. Say that
    // plainly rather than let a future reader infer a refusal that does not
    // happen: the refusal value and the answer are both 0, so no caller can
    // distinguish a guarded run from an unguarded one. Until 2026-08-20 this
    // function had no guard at all and the comment here CLAIMED one, which is
    // the same class of defect as a stale prose constant -- a sentence nothing
    // executes, describing code that does the opposite.
    //
    // The reason to add the guard rather than correct the sentence: it makes
    // "every IOFramebuffer override consults presentable() first" true with NO
    // exemptions, and a rule with no exemptions is gateable. The alternative is
    // an exemption set spelled by hand in tests/test_intel_fb_present_shape.py,
    // and a hand-typed subject set is exactly the anchor that silently narrows
    // (intel-handoff28.md SS3, intel-handoff30.md SS4b). One inert branch is
    // cheaper than a gate that can shrink without reddening.
    //
    (void) displayMode;
    (void) depth;

    if (!presentable())
        return 0;

    return 0;
}

IOReturn IntelFbPresentProbe::getPixelInformation(IODisplayModeID displayMode,
                                                  IOIndex depth,
                                                  IOPixelAperture aperture,
                                                  IOPixelInformation *pixelInfo)
{
    if (pixelInfo == nullptr)
        return kIOReturnBadArgument;

    if (!presentable())
        return kIOReturnUnsupported;

    if (displayMode != IG_PRESENT_MODE_ID) {
        IGLOG("getPixelInformation: mode %d is not the one inherited mode (%d) "
              "-- refusing", (int) displayMode, IG_PRESENT_MODE_ID);
        return kIOReturnBadArgument;
    }

    if (depth != IG_PRESENT_DEPTH_INDEX) {
        IGLOG("getPixelInformation: depth index %u is not the one depth (%u) "
              "-- refusing", (unsigned) depth, IG_PRESENT_DEPTH_INDEX);
        return kIOReturnBadArgument;
    }

    if (aperture != kIOFBSystemAperture) {
        IGLOG("getPixelInformation: aperture %u is not kIOFBSystemAperture "
              "-- refusing", (unsigned) aperture);
        return kIOReturnBadArgument;
    }

    bzero(pixelInfo, sizeof(*pixelInfo));

    pixelInfo->bytesPerRow      = igPresentBytesPerRow(fCtl, fStride, fSize,
                                                       fSurf, fApertureBytes);
    pixelInfo->bitsPerPixel     = igPresentBitsPerPixel(fCtl, fStride, fSize,
                                                        fSurf, fApertureBytes);
    pixelInfo->bitsPerComponent = igPresentComponentBits(fCtl, fStride, fSize,
                                                         fSurf, fApertureBytes);
    pixelInfo->componentCount   = igPresentComponentCount(fCtl, fStride, fSize,
                                                          fSurf, fApertureBytes);

    pixelInfo->activeWidth      = igPresentWidth(fCtl, fStride, fSize, fSurf,
                                                 fApertureBytes);
    pixelInfo->activeHeight     = igPresentHeight(fCtl, fStride, fSize, fSurf,
                                                  fApertureBytes);

    pixelInfo->pixelType        = kIORGBDirectPixels;

    //
    // bytesPerPlane is zero for a packed format, and this is one -- there is no
    // second plane. Writing the surface extent here would describe a planar
    // layout that does not exist.
    //
    pixelInfo->bytesPerPlane    = 0;

    //
    // The three component masks, taken from IntelPixel.hpp through
    // IntelFbPresent.hpp rather than spelled here. igPresentMasks() writes the
    // refusal sentinel into all three out-params BEFORE deciding, so a refused
    // group cannot leave a stale or partial mask behind -- and its return value
    // is checked rather than assumed, because presentable() being true is a claim
    // about the GROUP and this is a separate call that can refuse on its own
    // out-params.
    //
    UInt32 rMask = IG_PRESENT_INVALID32;
    UInt32 gMask = IG_PRESENT_INVALID32;
    UInt32 bMask = IG_PRESENT_INVALID32;

    if (!igPresentMasks(fCtl, fStride, fSize, fSurf, fApertureBytes,
                        &rMask, &gMask, &bMask)) {
        IGLOG("getPixelInformation: igPresentMasks() declined -- refusing "
              "rather than publishing a partial pixel description");
        return kIOReturnUnsupported;
    }

    pixelInfo->componentMasks[0] = rMask;
    pixelInfo->componentMasks[1] = gMask;
    pixelInfo->componentMasks[2] = bMask;

    //
    // strlcpy rather than strcpy, and the destination size comes from sizeof the
    // FIELD rather than from a counted number. IOPixelEncoding is a fixed 32-byte
    // array and IO32BitDirectPixels is exactly 32 characters plus a terminator,
    // so this is the one place in the file where a one-byte mistake would
    // truncate a format string into a different, plausible one.
    //
    strlcpy((char *) pixelInfo->pixelFormat, IO32BitDirectPixels,
            sizeof(pixelInfo->pixelFormat));

    return kIOReturnSuccess;
}

IOReturn IntelFbPresentProbe::getCurrentDisplayMode(IODisplayModeID *displayMode,
                                                    IOIndex *depth)
{
    if (displayMode == nullptr || depth == nullptr)
        return kIOReturnBadArgument;

    if (!presentable())
        return kIOReturnUnsupported;

    *displayMode = IG_PRESENT_MODE_ID;
    *depth       = IG_PRESENT_DEPTH_INDEX;

    return kIOReturnSuccess;
}

//
// setDisplayMode() accepts exactly the mode it found and refuses every other.
//
// This is not a mode setter and the refusal is the whole point: accepting a mode
// this class cannot program would report success over a display that did not
// change, which is worse than declining -- IOKit would then describe the panel
// with numbers that no longer match the scanout.
//
IOReturn IntelFbPresentProbe::setDisplayMode(IODisplayModeID displayMode,
                                             IOIndex depth)
{
    if (!presentable())
        return kIOReturnUnsupported;

    if (displayMode != IG_PRESENT_MODE_ID || depth != IG_PRESENT_DEPTH_INDEX) {
        IGLOG("setDisplayMode: refusing mode %d depth %u -- this driver "
              "inherits one mode (%d/%u) and programs nothing",
              (int) displayMode, (unsigned) depth,
              IG_PRESENT_MODE_ID, IG_PRESENT_DEPTH_INDEX);
        return kIOReturnUnsupported;
    }

    //
    // Success, and nothing happened. That is accurate: the requested mode is the
    // mode already programmed, so there is no work to do and no register to
    // write.
    //
    return kIOReturnSuccess;
}

//
// enableController() does not enable anything.
//
// It reports whether the inherited plane was presentable, which is the only
// honest thing a class with no write path can say here. Returning success
// unconditionally -- which is what a stub would do -- would tell IOKit a
// controller was brought up when nothing was touched.
//
IOReturn IntelFbPresentProbe::enableController(void)
{
    if (!presentable()) {
        IGLOG("enableController: the inherited plane is not presentable (%s) "
              "-- this driver has no write path, so there is nothing to enable",
              igPresentVerdictName(fPresentVerdict));
        return kIOReturnUnsupported;
    }

    IGLOG("enableController: the inherited plane is presentable -- adopting it "
          "without programming anything");
    return kIOReturnSuccess;
}

//
// False, deliberately.
//
// Claiming the console would make this the framebuffer the kernel draws panics
// and early boot text through, on a driver that has never run on silicon. The
// surface is inherited, so whatever the firmware set up is already on screen;
// there is nothing to gain and a boot to lose.
//
// THE GUARD BELOW IS BEHAVIOURALLY INERT, and it is here on purpose.
//
// Both arms answer false, so no caller can distinguish a guarded run from an
// unguarded one -- exactly the situation getPixelFormatsForDisplayMode() is in,
// where the refusal value and the answer are both 0. The reason to write it
// anyway is the same reason: it makes "every IOFramebuffer override consults
// presentable() first" true with NO exemptions, and a rule with no exemptions
// is gateable. The alternative is a hand-typed exemption set inside
// tests/test_intel_fb_present_shape.py, which is the anchor shape that silently
// narrows its own subject and reports green over a smaller set --
// intel-handoff28.md SS3 and intel-handoff30.md SS4b are both that defect.
//
// One inert branch is cheaper than a gate that can shrink without reddening.
// It also does NOT weaken the policy above: this method answers false whether
// or not the plane is presentable, and the guard must never be read as a hint
// that a presentable plane would claim the console.
//
bool IntelFbPresentProbe::isConsoleDevice(void)
{
    if (!presentable())
        return false;

    return false;
}

//
// ---- FB-2: connection and timing -------------------------------------------
//
// IntelFbPresentProbe.hpp carries the audit behind these two: which of the hooks
// FB-2 named IOFramebuffer and IODisplay actually consult for one fixed built-in
// panel, the Apple IOGraphics file:line for each, and why the rest are left to
// the base class. Neither writes a register. Both consult presentable() first,
// like every override above, and the shape gate holds them to it because both
// are declared APPLE_KEXT_OVERRIDE.
//

IOReturn IntelFbPresentProbe::getAttributeForConnection(IOIndex connectIndex,
                                                        IOSelect attribute,
                                                        uintptr_t *value)
{
    //
    // NOT PRESENTABLE MEANS "DISABLED", AND DISABLED IS A SUCCESS.
    //
    // IOFramebuffer.cpp:7788 reads online-ness as
    //     nowOnline = (!dead && ((kIOReturnSuccess != err) || connectEnabled));
    // so an ERROR from kConnectionCheckEnable puts the display ONLINE. The usual
    // refusal would say the opposite of what it means here: a panel this class
    // could not describe would be brought online on the strength of the refusal.
    // So the two enable attributes answer success-and-zero, and every other
    // attribute is refused.
    //
    if (!presentable()) {
        if (attribute == kConnectionEnable || attribute == kConnectionCheckEnable) {
            if (value == nullptr)
                return kIOReturnBadArgument;
            *value = 0;
            return kIOReturnSuccess;
        }
        return kIOReturnUnsupported;
    }

    if (connectIndex != IG_PRESENT_CONNECTION_INDEX) {
        IGLOG("getAttributeForConnection: connection %u is not the one panel "
              "(%u) -- refusing", (unsigned) connectIndex,
              (unsigned) IG_PRESENT_CONNECTION_INDEX);
        return kIOReturnBadArgument;
    }

    switch (attribute) {
        case kConnectionEnable:
        case kConnectionCheckEnable:
            //
            // Enabled. The panel is the machine's own, lit by the firmware's
            // programming before this class attached, and nothing in this class
            // can disconnect it. Both attributes are answered directly rather
            // than through the base's CheckEnable -> Enable recursion
            // (IOFramebuffer.cpp:13325-13331), so neither answer depends on the
            // other's arm staying in this switch.
            //
            if (value == nullptr)
                return kIOReturnBadArgument;
            *value = 1;
            return kIOReturnSuccess;

        case kConnectionFlags:
            //
            // Built in, and nothing else. The only other flag defined beside it
            // is kIOConnectionStereoSync (IOGraphicsTypes.h:1097), and a laptop
            // eDP panel is not a stereo-sync connection.
            //
            if (value == nullptr)
                return kIOReturnBadArgument;
            *value = kIOConnectionBuiltIn;
            return kIOReturnSuccess;

        case kConnectionSupportsHLDDCSense:
        case kConnectionSupportsLLDDCSense:
            //
            // No DDC and no EDID. value is NOT touched: IODisplay.cpp:863-864
            // asks for HLDDCSense with a NULL value, so a write here would be a
            // null store on the one path known to reach this arm.
            //
            return kIOReturnUnsupported;

        default:
            break;
    }

    //
    // Every attribute FB-2 did not name goes to the base, exactly as it did
    // before this override existed. The display-parameter, gamma-scale, overscan
    // and VBL-multiplier arms at IOFramebuffer.cpp:13255-13323 are IOFramebuffer's
    // own bookkeeping rather than a claim about this hardware, and changing what
    // they answer is not this card's to decide.
    //
    return super::getAttributeForConnection(connectIndex, attribute, value);
}

IOReturn IntelFbPresentProbe::getTimingInfoForDisplayMode(
    IODisplayModeID displayMode,
    IOTimingInformation *info)
{
    if (!presentable())
        return kIOReturnUnsupported;

    if (info == nullptr)
        return kIOReturnBadArgument;

    if (displayMode != IG_PRESENT_MODE_ID) {
        IGLOG("getTimingInfoForDisplayMode: mode %d is not the one inherited "
              "mode (%d) -- refusing", (int) displayMode, IG_PRESENT_MODE_ID);
        return kIOReturnBadArgument;
    }

    // IOFramebuffer uses the incoming flag to request the v2 union. A caller
    // asking only for the Apple ID may supply just the fixed-size prefix.
    const bool detailed = (info->flags & kIODetailedTimingValid) != 0;
    info->appleTimingID = kIOTimingIDInvalid;
    info->flags        &= ~((UInt32) (kIODetailedTimingValid | kIOScalingInfoValid));
    if (!detailed) return kIOReturnSuccess;

    IODetailedTimingInformationV2 &v = info->detailedInfo.v2;
    bzero(&v, sizeof(v));
    if (!fTiming.refresh16_16) return kIOReturnSuccess;

    const IgModeTiming &m = fTiming.mode;
    v.signalConfig = kIODigitalSignal;
    v.pixelClock = (UInt64)fTiming.pixelClockKHz * 1000u;
    v.horizontalActive = m.hdisplay;
    v.horizontalBlanking = m.htotal - m.hdisplay;
    v.horizontalSyncOffset = m.hsyncStart - m.hdisplay;
    v.horizontalSyncPulseWidth = m.hsyncEnd - m.hsyncStart;
    v.verticalActive = m.vdisplay;
    v.verticalBlanking = m.vtotal - m.vdisplay;
    v.verticalSyncOffset = m.vsyncStart - m.vdisplay;
    v.verticalSyncPulseWidth = m.vsyncEnd - m.vsyncStart;
    v.horizontalSyncConfig = fTiming.positiveHSync ? kIOSyncPositivePolarity : 0;
    v.verticalSyncConfig = fTiming.positiveVSync ? kIOSyncPositivePolarity : 0;
    info->flags |= kIODetailedTimingValid;

    return kIOReturnSuccess;
}
