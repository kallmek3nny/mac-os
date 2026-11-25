'''Lead one-shot for eager-lynx-c3: post the operator-directed DRIVER cards,
answer the six waiting questions, broadcast file ownership and park gate work.

Replaces a bash one-liner that died on shell quoting. Every crew call goes
through subprocess with an argument list, so no card text is ever shell-parsed.
Card adds are idempotent: a card whose title prefix is already on the board is
reused, never added twice. The answers, broadcast and note are not idempotent,
so do not re-run this after those steps have succeeded.
'''
import os
import re
import subprocess
import sys

CREW = 'C:/Users/Kentl/.claude/skills/crew/crew.py'
LEAD = 'eager-lynx-c3'
ROOT = 'D:/nerd shit/other projects/mac os'
FAILURES = []


def norm(text):
    return ' '.join(text.split())


def crew(*args):
    env = dict(os.environ, PYTHONIOENCODING='utf-8')
    proc = subprocess.run([sys.executable, CREW] + list(args), cwd=ROOT,
                          env=env, capture_output=True, text=True,
                          encoding='utf-8', errors='replace')
    return proc.returncode, (proc.stdout or '') + (proc.stderr or '')


def find_card(prefix):
    out = crew('task', 'list')[1]
    pat = re.compile('(t-[0-9a-f]+) +' + re.escape(prefix) + '(?![0-9A-Za-z])')
    for line in out.splitlines():
        m = pat.search(line)
        if m:
            return m.group(1)
    return None


def add_card(prefix, text, assign, needs=()):
    text = norm(text)
    if not re.match(re.escape(prefix) + '[ :]', text):
        sys.exit('BAD CARD TEXT: ' + prefix)
    existing = find_card(prefix)
    if existing:
        print(prefix + ': already on the board as ' + existing + ', reused')
        return existing
    args = ['task', '--id', LEAD, 'add', text]
    if needs:
        args += ['--needs', ','.join(needs)]
    args += ['--assign', assign]
    rc, out = crew(*args)
    m = re.search('^added (t-[0-9a-f]+):', out, re.M)
    card = m.group(1) if m else find_card(prefix)
    if rc != 0 or not card:
        print('ADD FAILED: ' + prefix + ' (exit ' + str(rc) + ')')
        print(out.strip()[:800])
        sys.exit(1)
    print(prefix + ': added ' + card + ' for ' + assign)
    return card


def step(label, *args):
    rc, out = crew(*args)
    head = ' | '.join(out.strip().splitlines()[:2])
    print(label + ': exit ' + str(rc) + ': ' + head[:300])
    if rc != 0:
        FAILURES.append(label)


FB1 = add_card('DRIVER FB-1', '''
DRIVER FB-1 (operator direction: driver progress, no new tests or gates):
IntelFbPresentProbe measures and hands IOKit the wrong memory. (1)
describeAperture() calls getDeviceMemoryWithIndex(IG_PRESENT_APERTURE_INDEX=2),
but that index counts entries in the device memory list, not BAR registers.
On 8086:9a68 the 64-bit BAR0 (config 0x10) and the 64-bit BAR2 GMADR (config
0x18) each take one entry, so index 2 is most likely the I/O BAR or nothing.
Then fApertureBytes is wrong and igPresentVerdict() refuses, or passes,
against the wrong size. Confirm this against
step7-results/apple-headers/IOKit/pci/IOPCIDevice.h and switch both mappings
to getDeviceMemoryWithRegister(kIOPCIConfigBaseAddress0 /
kIOPCIConfigBaseAddress2). (2) getApertureRange(kIOFBSystemAperture) returns
the whole aperture, but IOFramebuffer maps byte 0 of that range as pixel
(0,0), and publishPresentation() already publishes a separate
IGPresentBaseOffset, so a non-zero PLANE_SURF puts every pixel in the wrong
place. Read igPresentBaseOffset() and igPresentExtentBytes() in
IntelFbPresent.hpp first, and confirm the offset is relative to the GMADR base
and that igPresentVerdict() already proves offset+extent fits. Then, after
samplePlane() accepts, build ONE IODeviceMemory::withSubRange(aperture,
offset, extent) from those two helpers (no arithmetic in the shell), hold it
for the attachment, return it retained from getApertureRange(), and release it
on every fail/stop/free path. Check whether the default getVRAMRange() then
needs an override too. Confirm the subrange convention against the Apple
IOGraphics source (IONDRVFramebuffer::getApertureRange and
IOFramebuffer::open in github.com/apple-oss-distributions/IOGraphics) and cite
file:line in a comment. Files: phase0-kext/IntelFbPresentProbe.hpp/.cpp.
Touch tests/kextshim/IOKit/graphics/IOFramebuffer.h or the
IOPCIDevice/IODeviceMemory shims only if the syntax probe needs the new
members. Zero register writes, and isConsoleDevice() stays false. Done when
clang -fsyntax-only with the gate FLAGS is clean on IntelFbPresentProbe.cpp
and tests/test_intel_fb_present_shape.py still passes. git add only your
paths, no push, no payload rebuild, no VM or hardware.
''', 'eager-ibis-51')

FB2 = add_card('DRIVER FB-2', '''
DRIVER FB-2 (needs FB-1; same two files, same owner): make the inherited panel
something WindowServer treats as an online built-in display.
IntelFbPresentProbe overrides only the eight pure virtuals plus
setDisplayMode, enableController and isConsoleDevice, so every connection and
timing query falls through to IOFramebuffer defaults. From the Apple
IOGraphics source (IOFramebuffer.cpp/.h and IODisplay.cpp in
apple-oss-distributions/IOGraphics), work out which of these WindowServer and
IODisplay need for one fixed built-in panel, cite file:line for each, and
implement exactly those: getConnectionCount(), getAttributeForConnection() for
kConnectionEnable, kConnectionCheckEnable, kConnectionFlags and
kConnectionSupportsHLDDCSense, getTimingInfoForDisplayMode(),
getStartupDisplayMode(), hasDDCConnect(), and getAttribute(kIOPowerAttribute).
Every new override checks presentable() first; the shape gate builds its list
of methods from the APPLE_KEXT_OVERRIDE declarations, so it covers them
automatically. Answers must be honest. Report the connection as built-in and
enabled. Report a timing only through an appleTimingID or flags that the
source proves are enough. Never fill IODetailedTimingInformation with made-up
numbers; refresh stays IG_PRESENT_REFRESH_UNMEASURED until DISP-1 lands.
Return kIOReturnUnsupported for anything we cannot do (DDC/EDID, gamma, CLUT).
Zero register writes. Done when the syntax probe on IntelFbPresentProbe.cpp is
clean and test_intel_fb_present_shape still passes. git add only your paths,
no push, no payload rebuild, no VM or hardware.
''', 'eager-ibis-51', needs=(FB1,))

GT1 = add_card('DRIVER GT-1', '''
DRIVER GT-1 (operator direction: first GPU-drawn pixels on the real panel):
give IntelGtBringup a kernel entry point that has BCS0 fill a rectangle of the
INHERITED scanout. Today the private PPGTT from allocateMemory() maps only the
32-page pool, and the persistent arena maps only its own pages, so no blit can
reach the surface IntelFbPresentProbe presents. Step 1, before writing any
code, establish two things with file:line citations from the vendored Linux
v6.12 i915 source: (a) the Gen12 GGTT PTE layout, so the scanout pages can be
found by READING the PTEs at BAR0+0x800000 for PLANE_SURF through
PLANE_SURF+extent (the same table installGGTT() already scans); (b) whether a
Gen12 PPGTT may map those pages, which are normally stolen memory (DSM), and
with which PAT or cache selection. If (b) is no, stop: put the citation and a
proposed alternative in your done note. Do not guess. Step 2, only if (b) is
yes. Create a NEW file phase0-kext/IntelGtScanout.cpp holding IntelGtBringup
member definitions, following the pattern of IntelGtPersistentSurfaces.cpp.
Sample pipe A plane 1 once with the IntelFbPresent.hpp helpers and refuse
unless igPresentVerdict() is IG_PRESENT_OK. Map the scanout pages into extra
private-PPGTT leaf tables. Add IOReturn fillScanoutRect32(UInt32 x, UInt32 y,
UInt32 w, UInt32 h, UInt32 color) using gtEncodeFill32, under fQueueLock,
waiting for the fence and CSB retirement before returning, exactly like
fillPersistentSurface32(). Put it behind iggt-bringup=4 so stages 1-3 behave
exactly as now. At stage 4, start() draws one small rectangle after the
existing self-test copy and publishes GTScanoutFillCompleted. Hard rules: no
display register writes; no GGTT PTE writes outside the range installGGTT()
already owns; no change to the IntelGtProbe.cpp write bans; cleanup() must
drop the scanout mapping before the PPGTT pages are released. Add the new .cpp
to the phase0-kext/Makefile SOURCES; the t-fd9746 owner is also editing that
Makefile, so tell them before your one-line edit. Pure range and offset
arithmetic goes in a dependency-free header next to the IntelGtSurfacePlan
code, not in the shell. No new suites or gates. Done when the syntax probe on
the new file and on IntelGtBringup.cpp shows no new errors versus baseline and
the design is written up in INTEL-GT-BRINGUP.md. git add only your paths, no
push, no payload rebuild, no VM or hardware.
''', 'brave-fox-5d')

D1 = add_card('DRIVER DISP-1', '''
DRIVER DISP-1: replace IG_PRESENT_REFRESH_UNMEASURED with a measured mode
timing. Decode the pipe A transcoder timing words (HTOTAL, HBLANK, HSYNC,
VTOTAL, VBLANK, VSYNC) and the clock that drives them (DP link M/N plus the
combo-PHY DPLL config in the 0x164000 block that nothing decodes yet) into
width, height, totals, sync and pixel clock. Put it in a NEW dependency-free
header, phase0-kext/IntelTiming.hpp. Take register offsets and field layouts
only from the vendored Linux i915 headers under reference/, with file:line
citations. Check every claimed value against the words actually present in
igpu-results/tgl-capture-2026-08-16-022556.txt and the final capture. If a
needed register was never captured, say so and stop at the decode; do not
invent it. Do not wire anything into IntelFbPresentProbe yourself:
eager-ibis-51 owns that file for FB-1/FB-2, so hand them the API in your done
note. Running the decode once against the captured words through an existing
host suite is fine. No new gates, floors, shape checks or citation sweeps.
Read-only: no register writes, no VM or hardware. git add only your paths, no
push.
''', 'bright-raven-d8')

FB3 = add_card('DRIVER FB-3', '''
DRIVER FB-3: make IntelFbPresentProbe the framebuffer macOS actually uses for
the panel, not a second IOFramebuffer next to the boot one. On an unsupported
Intel GPU, macOS normally drives the firmware (GOP) display with a generic
framebuffer. From the Apple IOGraphics and IONDRVSupport source, find out:
which class that is; how its personality matches the IGPU IOPCIDevice
(IOProviderClass, IOPCIClassMatch, IOMatchCategory, IOProbeScore); whether two
framebuffers over the same pixels would both publish displays; and whether a
start() failure in the winning driver falls back to the next candidate in the
same category, so a refusal still leaves the panel on the generic driver.
Then change ONLY the IntelFbPresentProbe personality in phase0-kext/Info.plist
so it replaces that driver on 8086:9a68 instead of sitting beside it (match
category and probe score, with file:line citations). Also check that
OSBundleLibraries declares every family the IOFramebuffer subclass links
against, com.apple.iokit.IOGraphicsFamily and IOPCIFamily, at versions that
exist on the Sonoma guest; use the Apple-clang build results under
step7-results if present. If a probe() override in IntelFbPresentProbe.cpp is
needed, write it in your done note for eager-ibis-51 instead of editing that
file. No register writes, no VM or hardware, no payload rebuild. git add only
your paths, no push.
''', 'eager-hawk-d2')

GT2 = add_card('DRIVER GT-2', '''
DRIVER GT-2 (needs t-4f24b2 and GT-1): finish BCS0 work on an interrupt
instead of 1 ms IOSleep polling. submitBatch() polls the fence up to 1000
times and waitForRetirement() polls the CSB pointer up to 1000 times; a real
driver sleeps until the engine reports completion. Use the vendored Linux
v6.12 i915 Gen11+ interrupt code (gen11_irq, intel_gt_irq) with file:line
citations. Add the device interrupt through an IOFilterInterruptEventSource on
the IntelGtBringup provider, and unmask only the BCS0 user-interrupt and
context-switch bits. Add MI_USER_INTERRUPT after the fence store through a NEW
encoder variant, so gtEncodeCopy32/gtEncodeFill32 output for stages 1-4 is
unchanged. Wait on a lock or command gate, and keep the existing poll loops as
the timeout fallback. Every new register write must appear in the t-4f24b2
per-register write/readback semantics table first, and cleanup() must restore
every mask it changed. Put it behind iggt-bringup=5 (stage 4 is GT-1) so
earlier stages are unchanged. No display register writes, no change to the
IntelGtProbe.cpp write bans, no new suites or gates. git add only your paths,
no push, no payload rebuild, no VM or hardware.
''', 'calm-seal-8e', needs=('t-4f24b2', GT1))

ANSWERS = [
    ('q-cde07f', f'''Lead: no. t-d2d8c3 and t-4bb4e6 are citation and
provenance gate work, and the operator has parked that kind of work. Yours is
{FB1} (DRIVER FB-1: the IntelFbPresentProbe aperture is read from the wrong
device memory index and handed to IOKit unsliced), then {FB2} (DRIVER FB-2:
the connection and timing answers WindowServer needs). You own
phase0-kext/IntelFbPresentProbe.hpp/.cpp. Run crew next to claim it.'''),
    ('q-e8885d', f'''Lead: assigned. See my answer to q-cde07f: {FB1} now,
{FB2} after it. Both are driver code in IntelFbPresentProbe, with no new tests
or gates.'''),
    ('q-9b64e0', f'''Lead: noted the withdrawal. Yours is {GT1} (DRIVER GT-1:
BCS0 fill into the inherited scanout through a read-only GGTT walk and a
private-PPGTT mapping, stage iggt-bringup=4). Step 1 is the stolen-memory and
PPGTT question from the vendored i915 source; stop and report if the answer
is no. You own the new phase0-kext/IntelGtScanout.cpp plus the stage-4 hook
in IntelGtBringup.cpp/.hpp. Run crew next.'''),
    ('q-65bf22', f'''Lead: no to t-0b7117. It is shim-proof work and is parked
under the operator direction. Yours is {D1} (DRIVER DISP-1: decode the
measured mode timing and pixel clock into a new dependency-free
phase0-kext/IntelTiming.hpp, checked against the captures, read-only). Run
crew next.'''),
    ('q-28f8b2', f'''Lead: yours is {FB3} (DRIVER FB-3: make the
IntelFbPresentProbe personality in phase0-kext/Info.plist replace the generic
boot framebuffer on 8086:9a68, and check OSBundleLibraries for
IOGraphicsFamily). Edit only that personality and leave
IntelFbPresentProbe.cpp to eager-ibis-51. Run crew next.'''),
    ('q-748768', f'''Lead: commit t-3abea7 now. bright-hawk-ab has left, so
take over the overlapping check-to-checkTrue/checkU32/checkU64 renames in
those same files: commit each overlapping file whole, say in the commit
message that those hunks are bright-hawk-ab t-ecdc2b work you took over after
the author left, and leave every other t-ecdc2b path alone. Do not start any
new gate work after that. Your next card is {GT2} (DRIVER GT-2:
interrupt-driven BCS0 completion), queued behind t-4f24b2 and {GT1}. Until it
unblocks, read the vendored i915 Gen11+ interrupt code it cites.'''),
]

for qid, text in ANSWERS:
    step('answer ' + qid, 'answer', '--id', LEAD, qid, norm(text))

step('broadcast', 'say', '--id', LEAD, '--to', 'all', norm(f'''
Lead: the driver cards are posted. {FB1} and {FB2} go to eager-ibis-51
(IntelFbPresentProbe aperture, then connection and timing). {GT1} goes to
brave-fox-5d (GPU fill into the inherited scanout). {D1} goes to
bright-raven-d8 (measured mode timing). {FB3} goes to eager-hawk-d2
(Info.plist personality versus the generic boot framebuffer). {GT2} goes to
calm-seal-8e (interrupt-driven retirement, queued). Parked under the operator
direction, so do not start them: t-fccff1, t-4bfda4, t-54e66a, t-0b7117,
t-4dce56, t-d2d8c3, t-4bb4e6, t-193f74. Files: IntelFbPresentProbe.* belongs
to eager-ibis-51; IntelGtScanout.cpp and the stage-4 hook in IntelGtBringup.*
belong to brave-fox-5d; IntelTiming.hpp belongs to bright-raven-d8; the
IntelFbPresentProbe personality in Info.plist belongs to eager-hawk-d2.
tests/kextshim stays with the lead, except the shim members FB-1/FB-2 need
(see the lead note). Same shared-tree rules: git add only your own paths, no
push, no build-payload rebuild, no VM or hardware actions.
'''))

step('note', 'note', '--id', LEAD, 'add', norm('''
t-fccff1 is parked by operator direction (driver progress over gate work). The
uncommitted lead edits in tests/kextshim stay in the tree, owned by the lead:
OSNumber.h, OSData.h, OSBoolean.h, IOMapper.h, IOLocks.h, pexpert/pexpert.h,
IORegistryEntry.h, IOUserClient.h, mach/task.h, plus edits to IOTypes.h,
OSObject.h, IOLib.h, IOService.h and SIGNATURES.md. Nobody else edits
tests/kextshim until the lead says so, with one exception: eager-ibis-51 may
add the members DRIVER FB-1/FB-2 need to the IOFramebuffer, IOPCIDevice and
IODeviceMemory shim headers, and only when the syntax probe needs them.
'''))

IDS = [FB1, FB2, GT1, D1, FB3, GT2]
print('=====board')
for line in crew('task', 'list')[1].splitlines():
    if any(card in line for card in IDS):
        print(line.strip()[:160])
if FAILURES:
    print('FAILED STEPS: ' + ', '.join(FAILURES))
    sys.exit(1)
print('ALL STEPS OK')
