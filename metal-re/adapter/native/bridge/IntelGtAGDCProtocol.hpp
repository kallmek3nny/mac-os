// SPDX-License-Identifier: MIT
// Dependency-free AppleGraphicsDeviceControl (AGDC) attribute marshalling for
// Tiger Lake (8086:9a68) on macOS Tahoe 25G342.
// Split out of IntelGtNativeAccelerator.cpp so host tests verify every binary
// struct offset, size check, and negative control off-kernel.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace IntelGtAGDC {

enum : uint32_t {
    AttrVendorInfo               = 0x001u, // 0x2c (44 bytes)
    AttrDisplayPipeCapExtended   = 0x711u, // 0x196c (6508 bytes)
    AttrGetLinkConfig            = 0x921u, // 0xb0 (176 bytes)
    AttrGetPortStatus            = 0x925u, // 0x0c (12 bytes)
    AttrGPUCapability            = 0x980u, // 0xdc (220 bytes)
    AttrGetStreamConfig          = 0x988u, // 0x24 (36 bytes)
};

enum : uint32_t {
    SeenVendorInfo     = 1u << 0,
    SeenGPUCapability  = 1u << 1,
    SeenPortStatus     = 1u << 2,
    SeenLinkConfig     = 1u << 3,
    SeenStreamConfig   = 1u << 4,
    SeenDisplayPipeCap = 1u << 5,
};

enum : uint32_t {
    CapTypePlane = 0x10u,
};

enum class Status : uint32_t {
    Success     = 0u,
    BadArgument = 1u,
    Unsupported = 2u,
};

// Binary-verified layout checks for 0x711 (kAGDCGetDisplayPipeCapabilityExtended):
//   Header (12B): port (+0), capType (+4), count (+8)
//   8 plane slots at +0x0c, stride 0x32c = 0x1c + 2 * (8 + 16 * 24) = 812B
//   Total: 12 + 8 * 812 = 6508B == 0x196c.
static constexpr size_t kVendorInfoBytes      = 0x2cu;
static constexpr size_t kGPUCapabilityBytes   = 0xdcu;
static constexpr size_t kPortStatusBytes      = 0x0cu;
static constexpr size_t kLinkConfigBytes      = 0xb0u;
static constexpr size_t kStreamConfigBytes    = 0x24u;
static constexpr size_t kDisplayPipeCapBytes  = 0x196cu;
static constexpr size_t kPlaneEntryStride     = 0x32cu;
static_assert(0x0cu + 8u * kPlaneEntryStride == kDisplayPipeCapBytes, "AGDC 0x711 table size");

// Format mask verified live via CoreDisplay::IOPPixelFormatMaskForIOSurfacePixelFormat:
//   BGRA8   -> bits 0+16  (0x00010001)
//   RGB10A2 -> bits 1+17  (0x00020002)
//   RGBA16F -> bit 24     (0x01000000)
//   Union   -> 0x01030003
static constexpr uint32_t kPlanePixelFormats = 0x01030003u;
static constexpr uint32_t kPlaneFlags        = 0x000a01c4u;

struct DispatchInfo {
    uint32_t seenBit;          // non-zero if a recognized attribute was dispatched
    uint32_t capType711;       // populated when attribute == 0x711
    bool     hasCapType711;
    bool     unsupported711Cap;
};

inline Status handleAttribute(uint32_t attribute,
                              const void *inBuf, size_t inLen,
                              void *outBuf, size_t *outLen,
                              void *bootFbPtr,
                              DispatchInfo *info = nullptr) {
    if (info) *info = {};

    // 0x1: kAGDCVendorInfo (44 bytes = 0x2c)
    if (attribute == AttrVendorInfo) {
        if (!outBuf || !outLen || *outLen < kVendorInfoBytes) return Status::BadArgument;
        if (info) info->seenBit = SeenVendorInfo;
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kVendorInfoBytes);
        const uint32_t ver = 0x00010000u;
        const uint32_t vendorId = 0x00008086u; // Intel PCI vendor ID
        const uint32_t agdcVer = 1u;
        static const char kVendorName[] = "AppleIntelFramebufferController";
        memcpy(b + 0x00u, &ver, 4);
        memcpy(b + 0x04u, kVendorName, sizeof(kVendorName));
        memcpy(b + 0x24u, &vendorId, 4);
        memcpy(b + 0x28u, &agdcVer, 4);
        *outLen = kVendorInfoBytes;
        return Status::Success;
    }

    // 0x980: kAGDCGPUCapability (220 bytes = 0xdc)
    if (attribute == AttrGPUCapability) {
        if (!outBuf || !outLen || *outLen < kGPUCapabilityBytes) return Status::BadArgument;
        if (info) info->seenBit = SeenGPUCapability;
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kGPUCapabilityBytes);
        const uint64_t portMask = 0x2ull; // Port 1 (eDP)
        const uint32_t maxStreams = 2u;
        const uint32_t maxLinks = 3u;
        memcpy(b + 0x00u, &portMask, 8); // portMap
        memcpy(b + 0x08u, &portMask, 8); // dpMap
        memcpy(b + 0x18u, &portMask, 8); // edpMap
        memcpy(b + 0x28u, &maxStreams, 4);
        memcpy(b + 0x2cu, &maxLinks, 4);
        // Binary-verified Tahoe 25G342 AppleGraphicsDeviceControl::filtered_doDeviceAttribute (0x980):
        // outBuf+0x34 and outBuf+0x3c..+0x74 hold kernel IORegistryEntry* pointers; AGDC's
        // marshaller calls ptr->getRegistryEntryID() on each non-null pointer before copying to userspace.
        const uint32_t fbCount = bootFbPtr ? 1u : 0u;
        memcpy(b + 0x30u, &fbCount, 4);
        if (bootFbPtr) memcpy(b + 0x3cu, &bootFbPtr, sizeof(bootFbPtr));
        *outLen = kGPUCapabilityBytes;
        return Status::Success;
    }

    // 0x925: kAGDCGetPortStatus (12 bytes)
    if (attribute == AttrGetPortStatus) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < kPortStatusBytes)
            return Status::BadArgument;
        if (info) info->seenBit = SeenPortStatus;
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kPortStatusBytes);
        const uint32_t status = (port == 1u) ? 1u : 0u;
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x08u, &status, 4);
        *outLen = kPortStatusBytes;
        return Status::Success;
    }

    // 0x921: kAGDCGetLinkConfig (176 bytes = 0xb0)
    // Measured 1920x1080 @ 144Hz panel timing (353.8 MHz pixel clock).
    if (attribute == AttrGetLinkConfig) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < kLinkConfigBytes)
            return Status::BadArgument;
        if (info) info->seenBit = SeenLinkConfig;
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kLinkConfigBytes);
        const uint32_t flags = 0x15u;          // valid (0x1) | internal eDP (0x4) | online (0x10)
        const uint64_t pclk = 353800000ull;    // measured 1920x1080 @ 144Hz pixel clock (Hz)
        const uint32_t hAct = 1920u, hBlk = 160u, hSyncOff = 48u, hSyncW = 32u;
        const uint32_t vAct = 1080u, vBlk = 100u, vSyncOff = 3u, vSyncW = 5u;
        const uint32_t activePort = 1u;
        const uint32_t tailFlag = 0x80000000u;
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x08u, &flags, 4);
        memcpy(b + 0x2cu, &pclk, 8);
        memcpy(b + 0x34u, &pclk, 8);
        memcpy(b + 0x3cu, &pclk, 8);
        memcpy(b + 0x44u, &hAct, 4);
        memcpy(b + 0x48u, &hBlk, 4);
        memcpy(b + 0x4cu, &hSyncOff, 4);
        memcpy(b + 0x50u, &hSyncW, 4);
        memcpy(b + 0x54u, &vAct, 4);
        memcpy(b + 0x58u, &vBlk, 4);
        memcpy(b + 0x5cu, &vSyncOff, 4);
        memcpy(b + 0x60u, &vSyncW, 4);
        memcpy(b + 0xa4u, &activePort, 4);
        memcpy(b + 0xacu, &tailFlag, 4);
        *outLen = kLinkConfigBytes;
        return Status::Success;
    }

    // 0x711: kAGDCGetDisplayPipeCapabilityExtended (6508 bytes = 0x196c)
    if (attribute == AttrDisplayPipeCapExtended) {
        if (!inBuf || inLen < kDisplayPipeCapBytes || !outBuf || !outLen || *outLen < kDisplayPipeCapBytes)
            return Status::BadArgument;
        uint32_t port = 0u, capType = 0u, reqCount = 0u;
        const auto *in = static_cast<const uint8_t *>(inBuf);
        memcpy(&port, in + 0x00u, 4);
        memcpy(&capType, in + 0x04u, 4);
        memcpy(&reqCount, in + 0x08u, 4);
        if (info) {
            info->seenBit = SeenDisplayPipeCap;
            info->capType711 = capType;
            info->hasCapType711 = true;
        }
        if (!reqCount || reqCount > 8u) return Status::BadArgument;
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kDisplayPipeCapBytes);
        memcpy(b + 0x00u, &port, 4);
        memcpy(b + 0x04u, &capType, 4);
        if (capType == CapTypePlane) {
            const uint32_t planeCount = (reqCount >= 2u) ? 2u : 1u;
            memcpy(b + 0x08u, &planeCount, 4);
            const uint32_t pFlags = kPlaneFlags;
            const uint64_t blendType = 1ull;
            const uint64_t scaleCnt = 1ull;
            // {minW, minH, maxW, maxH}: accept 1x1 up through full 1920x1080 panel
            // so both full-screen primary planes and sub-screen overlay/cursor surfaces pass!
            const uint32_t dims[4] = {1u, 1u, 1920u, 1080u};
            const uint32_t fmts = kPlanePixelFormats;
            const uint32_t filt = 2u;
            for (uint32_t i = 0u; i < planeCount; ++i) {
                uint8_t *e = b + 0x0cu + i * kPlaneEntryStride;
                memcpy(e + 0x00u, &pFlags, 4);
                memcpy(e + 0x04u, &blendType, 8);
                memcpy(e + 0x1cu, &scaleCnt, 8);
                memcpy(e + 0x24u, dims, 16);
                memcpy(e + 0x34u, &fmts, 4);
                memcpy(e + 0x38u, &filt, 4);
                memcpy(e + 0x1a4u, &scaleCnt, 8);
                memcpy(e + 0x1acu, dims, 16);
                memcpy(e + 0x1bcu, &fmts, 4);
                memcpy(e + 0x1c0u, &filt, 4);
            }
            *outLen = kDisplayPipeCapBytes;
            return Status::Success;
        }
        if (info) info->unsupported711Cap = true;
        return Status::Unsupported;
    }

    // 0x988: kAGDCGetStreamConfig (36 bytes = 0x24)
    if (attribute == AttrGetStreamConfig) {
        if (!inBuf || inLen < 4u || !outBuf || !outLen || *outLen < kStreamConfigBytes)
            return Status::BadArgument;
        if (info) info->seenBit = SeenStreamConfig;
        uint32_t port = 0u;
        memcpy(&port, inBuf, 4);
        auto *b = static_cast<uint8_t *>(outBuf);
        memset(b, 0, kStreamConfigBytes);
        memcpy(b + 0x00u, &port, 4);
        *outLen = kStreamConfigBytes;
        return Status::Success;
    }

    return Status::Unsupported;
}

} // namespace IntelGtAGDC
