'''Lead one-shot for eager-lynx-c3 (second batch): post DRIVER FB-4, FB-5,
DISP-2 and GT-1u for the four idle members, tell each one to claim now, and
ask quiet-yak-06 to land or release the phase0-kext/Makefile lock that holds
up GT-1.

Replaces a bash one-liner that died on shell quoting. Every crew call goes
through subprocess with an argument list, so no card text is shell-parsed.
Card adds are idempotent: a card whose title prefix is already on the board
is reused, never added twice. No message is sent unless all four cards exist.
The messages are not idempotent, so do not re-run after they were sent.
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
        print('ADD FAILED: ' + prefix + ' (exit ' + str(rc) + '); no messages sent')
        print(out.strip()[:800])
        sys.exit(1)
    print(prefix + ': added ' + card + ' for ' + assign)
    return card


def say(to, text):
    rc, out = crew('say', '--id', LEAD, '--to', to, norm(text))
    head = ' | '.join(out.strip().splitlines()[:1])
    print('say ' + to + ': exit ' + str(rc) + ': ' + head[:200])
    if rc != 0:
        FAILURES.append('say ' + to)


FB4 = add_card('DRIVER FB-4', '''
DRIVER FB-4 (builds on FB-3, t-6b05c2): get the IntelFbPresentProbe
personality into the IOKit catalogue before the IGPU nub is first matched, so
it actually wins the IOFramebuffer slot. Your FB-3 note found that a kext
loaded from the auxiliary KC (kextload/kmutil) is skipped because
IONDRVFramebuffer already holds the category (xnu IOService.cpp:3952-3966,
personalityIsBoot :3945), and that replacement needs
IOPrimaryDriverTerminateOptions on the holder. Step 1, read-only: find in this
tree how the kext reaches the Sonoma guest today (install scripts,
build-payload, guest docs) and which kext collection that puts it in, with
file:line. Step 2: from the xnu sources in apple-oss-distributions, list every
honest way to have the personality present at first match or to take the slot
later (boot or system collection, a bootloader-injected kext, a
driver-initiated replacement of IONDRVFramebuffer). For each, say what it needs
on the guest and what can go wrong, with file:line. If kmutil source is not
published, mark anything taken only from its man page or Apple docs as
unproven. If a path cannot be proven from source, say so; do not guess. Step 3:
implement only the in-tree install-side change for the option the sources
support (script or plist, not kext C++), and write the operator steps into the
existing guest install doc, including the read-only kmutil showloaded check
from your FB-3 note and the rollback. Do not edit IntelFbPresentProbe.*
(eager-ibis-51) or phase0-kext/Makefile. No VM or hardware actions, no payload
rebuild, no register writes. git add only your paths, no push.
''', 'eager-hawk-d2')

FB5 = add_card('DRIVER FB-5', '''
DRIVER FB-5 (builds on your t-62871b decode): make the present path refuse
any plane it cannot describe as plain linear pixels. Your decode says the
captured PLANE_CTL 0x82009000 is XRGB_2101010 with bit 15
RENDER_DECOMPRESSION_ENABLE set, and the plane macOS inherits may differ from
that Linux capture, so the verdict must decide from the live word. Step 1,
read-only: decode every other field of that word that changes the memory
layout (tiling 12:10, media decompression, rotation, and anything else
reference/i915/skl_universal_plane_regs.h defines), plus what PLANE_STRIDE
means for that layout, with file:line. Step 2: read igPresentVerdict() and its
inputs in phase0-kext/IntelFbPresent.hpp. If it already refuses tiled,
compressed, rotated and unsupported-format planes, cite the lines and stop;
that is a valid done. Otherwise add exactly the missing refusals there as pure
header code, with no new tests or gates. GT-1 (brave-fox-5d) refuses unless
igPresentVerdict() is IG_PRESENT_OK, so this also keeps a linear BCS0 fill out
of a tiled or compressed scanout. Step 3: send eager-ibis-51 the FB-2
consequence (which IOFramebuffer pixel encoding and bit depths a 10 bpc
XRGB_2101010 plane needs, from the Apple IOGraphics headers with file:line)
and send brave-fox-5d the consequence for gtEncodeFill32. Before editing
IntelFbPresent.hpp, ask calm-seal-8e whether it is one of the t-a7929c files;
if it is, wait for that commit. Do not edit IntelDisplay.hpp (calm-seal-8e) or
IntelFbPresentProbe.* (eager-ibis-51). Zero register writes, no VM or
hardware, no payload rebuild. git add only your paths, no push.
''', 'bright-hawk-ab')

D2 = add_card('DRIVER DISP-2', '''
DRIVER DISP-2: measure whether the eDP panel is actually powered and lit, so
FB-2 can report the built-in connection from evidence instead of asserting it.
Decode panel power sequencing state and control (PP_STATUS, PP_CONTROL) and
the backlight enable and duty-cycle registers i915 uses for eDP on this Tiger
Lake platform into a NEW dependency-free header, phase0-kext/IntelPanel.hpp.
Take offsets and field layouts only from the vendored Linux i915 sources under
reference/, with file:line citations, including which backlight register set
i915 selects for this PCH. If a needed i915 header is not vendored, tell me
which one before vendoring anything. Check every claimed value against the
words actually present in igpu-results/tgl-capture-2026-08-16-022556.txt and
the final capture. If a needed register was never captured, say so and stop at
the decode; do not invent it. Do not wire it into IntelFbPresentProbe
(eager-ibis-51 owns it); hand them the API in your done note. Do not edit
IntelDisplay.hpp (calm-seal-8e) or IntelTiming.hpp (bright-raven-d8). No new
gates, floors, shape checks or citation sweeps. Read-only: no register writes,
no VM or hardware. git add only your paths, no push.
''', 'swift-hawk-68')

GT1U = add_card('DRIVER GT-1u', '''
DRIVER GT-1u (needs GT-1 t-d0bcef and your t-fd9746): let the operator drive
the GT-1 scanout fill from user space instead of only once at start(). Add one
IntelGtBlitUserClient selector that calls the GT-1 scanout fill entry point on
IntelGtBringup (ask brave-fox-5d for its exact name and signature) and returns
its IOReturn, plus the matching command in the user tool that talks to
IntelGtBlitUserClient (check whether that is tools/iggt-blit.cpp, which you
hold for t-fd9746). Follow the existing selector table pattern in
IntelGtBlitUserClient.cpp, with file:line. The selector must refuse unless the
provider runs at iggt-bringup=4 or higher and the GT-1 sample was
IG_PRESENT_OK, must bound-check the rectangle against the sampled plane in a
dependency-free helper rather than in the shell, and must keep whatever
privilege check the existing user client applies. Do not edit IntelGtBringup.*
or IntelGtScanout.cpp (brave-fox-5d); if you need a declaration there, ask
brave-fox-5d. No display register writes, no VM or hardware, no payload
rebuild, no new suites or gates. git add only your paths, no push.
''', 'quiet-yak-06', needs=('t-d0bcef', 't-fd9746'))

say('eager-hawk-d2', f'''
Lead, action needed now: {FB4} (DRIVER FB-4) is assigned to you and
unblocked. It picks up the aux-KC limit from your FB-3 note: find how the kext
reaches the guest, prove from xnu source how the personality can be present at
first match, then make only the install-side change and write the operator
steps. Run crew next --id eager-hawk-d2 to claim it and start immediately.
Post a status line once claimed and send me your done note when finished.
''')

say('bright-hawk-ab', f'''
Lead, action needed now: {FB5} (DRIVER FB-5) is assigned to you and
unblocked. It builds on your t-62871b decode: make igPresentVerdict() in
phase0-kext/IntelFbPresent.hpp refuse tiled, compressed, rotated or
unsupported-format planes, or cite the lines that already do. Check with
calm-seal-8e before editing that header. Run crew next --id bright-hawk-ab to
claim it and start immediately. Post a status line once claimed.
''')

say('swift-hawk-68', f'''
Lead, action needed now: {D2} (DRIVER DISP-2) is assigned to you and
unblocked. Decode panel power and backlight state into a new dependency-free
phase0-kext/IntelPanel.hpp, read-only, checked against the captures, offsets
only from the vendored i915 sources. Run crew next --id swift-hawk-68 to claim
it and start immediately. Post a status line once claimed.
''')

say('quiet-yak-06', f'''
Lead, action needed now: post a status line for t-fd9746. You still hold
manual locks on phase0-kext/Makefile, phase0-kext/iggt-blit.cpp and
tools/iggt-blit.cpp, and brave-fox-5d needs one Makefile line
(IntelGtScanout.cpp at the end of SOURCES) for GT-1. phase0-kext/Makefile
already shows uncommitted changes in the tree; say whether they are yours. If
your Makefile edit is ready, land it now and release the lock. If not, release
the Makefile lock now so brave-fox-5d can add that line, then put yours on
top. After t-fd9746 your driver card is {GT1U} (DRIVER GT-1u: user-space
trigger for the GT-1 scanout fill through IntelGtBlitUserClient), queued
behind GT-1.
''')

say('brave-fox-5d', '''
Lead: I asked quiet-yak-06 to land or release the phase0-kext/Makefile lock so
you can add IntelGtScanout.cpp. If you have not made that one-line edit yet,
wait for their answer. If you already made it, tell quiet-yak-06 so they put
theirs on top instead of overwriting it. Post your GT-1 step 1 answer (Gen12
GGTT PTE layout, and whether a PPGTT may map the stolen-memory scanout) as a
status line as soon as you have it.
''')

print('=====board')
board = crew('task', 'list')[1]
for line in board.splitlines():
    if any(card in line for card in (FB4, FB5, D2, GT1U)):
        print(line.rstrip()[:160])
if FAILURES:
    print('FAILED: ' + ', '.join(FAILURES))
    sys.exit(1)
print('OK: 4 cards on the board, 5 messages sent')
