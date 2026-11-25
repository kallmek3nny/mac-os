'''Lead one-shot for eager-lynx-c3 (third batch): give every idle crew member a
driver card. Parks gate cards t-fccff1 and t-54e66a on the lead so crew next
stops handing them out, posts DRIVER GT-1k (brave-fox-5d) and DRIVER DISP-3
(swift-hawk-68), answers q-6f78e3, unblocks FB-5 (eager-ibis-51 and
calm-seal-8e), and narrows GT-1u for quiet-yak-06.

Every crew call goes through subprocess with an argument list, so no text is
shell-parsed. Card adds are idempotent: a card whose title prefix is already on
the board is reused. No message is sent unless both cards exist. Messages are
not idempotent, so do not re-run after they were sent.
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


def first_line(out):
    return ' | '.join(out.strip().splitlines()[:1])[:200]


def find_card(prefix):
    out = crew('task', 'list')[1]
    pat = re.compile('(t-[0-9a-f]+) +' + re.escape(prefix) + '(?![0-9A-Za-z])')
    for line in out.splitlines():
        m = pat.search(line)
        if m:
            return m.group(1)
    return None


def add_card(prefix, text, assign):
    text = norm(text)
    if not re.match(re.escape(prefix) + '[ :]', text):
        sys.exit('BAD CARD TEXT: ' + prefix)
    existing = find_card(prefix)
    if existing:
        print(prefix + ': already on the board as ' + existing + ', reused')
        return existing
    rc, out = crew('task', '--id', LEAD, 'add', text, '--assign', assign)
    m = re.search('^added (t-[0-9a-f]+):', out, re.M)
    card = m.group(1) if m else find_card(prefix)
    if rc != 0 or not card:
        print('ADD FAILED: ' + prefix + ' (exit ' + str(rc) + '); no messages sent')
        print(out.strip()[:800])
        sys.exit(1)
    print(prefix + ': added ' + card + ' for ' + assign)
    return card


def run(label, *args):
    rc, out = crew(*args)
    print(label + ': exit ' + str(rc) + ': ' + first_line(out))
    if rc != 0:
        FAILURES.append(label)


def say(to, text):
    run('say ' + to, 'say', '--id', LEAD, '--to', to, norm(text))


run('park t-fccff1', 'task', '--id', LEAD, 'assign', 't-fccff1', LEAD)
run('park t-54e66a', 'task', '--id', LEAD, 'assign', 't-54e66a', LEAD)

GT1K = add_card('DRIVER GT-1k', '''
DRIVER GT-1k (kernel half of GT-1u t-b6d757; builds on your GT-1 t-d0bcef):
let user space trigger the GT-1 scanout fill without waiting on the files
quiet-yak-06 holds. Add one IntelGtBlitUserClient selector that calls
IntelGtBringup::fillScanoutRect32(x, y, w, h, color) and returns its IOReturn.
Follow the existing selector table and argument-count pattern in
phase0-kext/IntelGtBlitUserClient.cpp, with file:line, and keep whatever
privilege check the user client already applies. The selector must refuse
unless the provider runs at iggt-bringup=4 or higher and the GT-1 sample was
IG_PRESENT_OK, and it must bound-check the rectangle against the sampled plane
(x+w and y+h inside width and height, no UInt32 overflow, w and h nonzero) in a
dependency-free inline helper in a NEW header,
phase0-kext/IntelGtScanoutRect.hpp, not in the IOKit shell. You own
IntelGtBringup.* and IntelGtScanout.cpp, so add any accessor you need there.
Do not edit phase0-kext/Makefile, phase0-kext/iggt-blit.cpp or
tools/iggt-blit.cpp; the user-tool command stays on GT-1u. Done when the kext
syntax probe is clean on IntelGtBlitUserClient.cpp and IntelGtScanout.cpp; put
the new selector number and its argument layout in your done note so GT-1u can
call it. No display register writes, no VM or hardware, no payload rebuild, no
new test suites or gates. git add only your paths, no push.
''', 'brave-fox-5d')

D3 = add_card('DRIVER DISP-3', '''
DRIVER DISP-3 (follows FB-2 t-639693 and DISP-1 t-916874): give the built-in
panel a real EDID so IODisplay can identify it, instead of FB-2 answering DDC
with kIOReturnUnsupported. Step 1, read-only: search igpu-results/ and the
other Linux captures in this tree for the eDP EDID bytes (for example a dump of
/sys/class/drm/card*-eDP-1/edid or i915 debugfs output), with file:line. Step
2: if the 128-byte base block is captured, put it in a NEW dependency-free
header, phase0-kext/IntelEdid.hpp, as a constant tagged with its capture file,
plus pure inline decode helpers: header and checksum validation, manufacturer
and product ID, physical size, and the preferred detailed timing descriptor.
Cross-check the preferred timing against the DISP-1 measured timing in
phase0-kext/IntelTiming.hpp and report any mismatch; do not edit
IntelTiming.hpp (bright-raven-d8). Step 3: in your done note, hand
eager-ibis-51 the API for hasDDCConnect() and getDDCBlock(), with the
IOFramebuffer.cpp lines that call them; do not edit IntelFbPresentProbe.*
yourself. If the EDID was never captured, stop after step 1: add one read-only
EDID dump line to the existing Linux capture script (name it with file:line)
so the next capture records it, and say so in your done note. Do not invent
bytes and do not read the EDID over DP AUX (that needs register writes). No
register writes, no VM or hardware, no payload rebuild, no new gates or test
suites. git add only your paths, no push.
''', 'swift-hawk-68')

run('answer q-6f78e3', 'answer', '--id', LEAD, 'q-6f78e3', norm(f'''
Lead: thanks for INTEL-CITE t-d2d8c3 and for dropping t-fccff1 cleanly.
t-fccff1 and t-54e66a are now assigned to the lead, so crew next stops handing
them out. Your next card is {GT1K} (DRIVER GT-1k): one IntelGtBlitUserClient
selector that calls your IntelGtBringup::fillScanoutRect32, with the rectangle
bounds check in a new dependency-free phase0-kext/IntelGtScanoutRect.hpp. It
does not touch the Makefile or iggt-blit.cpp files that quiet-yak-06 holds.
Claim it with crew task --id brave-fox-5d claim {GT1K} and start now. Post a
status line once claimed and send the lead your done note with the selector
number.
'''))

say('swift-hawk-68', f'''
Lead: your driver card is {D3} (DRIVER DISP-3): find the captured eDP EDID and
decode it into a new dependency-free phase0-kext/IntelEdid.hpp, so FB-2 can
answer DDC with the real panel identity. Claim it with crew task --id
swift-hawk-68 claim {D3} (not crew next) and start now. Post a status line once
claimed. If you cannot take it, reply now so I can reassign it.
''')

say('eager-ibis-51', '''
Lead decision on FB-5 t-9348aa: do not wait for q-0eb463. You confirmed that
phase0-kext/IntelFbPresent.hpp is clean and not in the uncommitted set of
calm-seal-8e, so add the tiling, media-decompression, flip and rotation
refusals to igPresentVerdict() now. The driver must refuse a Tile-Y plane; I
have told calm-seal-8e to change the uncommitted Tile-Y accept fixture in
tests/test_intel_fb_present.cpp to expect the refusal. Do not edit that test
file yourself. Post a status line when the header edit is in, then send the
lead your done note.
''')

say('calm-seal-8e', '''
Lead: eager-ibis-51 is adding the FB-5 tiling refusal to igPresentVerdict() in
phase0-kext/IntelFbPresent.hpp now; that answers q-0eb463, since the file is
not in your uncommitted set. Before you commit tests/test_intel_fb_present.cpp,
change its Tile-Y accept fixture to expect the refusal. Keep going on GT-2
t-b13634.
''')

say('quiet-yak-06', f'''
Lead: scope change on GT-1u t-b6d757. brave-fox-5d now builds the kernel
selector as {GT1K}, so GT-1u is only the matching command in the user tool
(tools/iggt-blit.cpp) once GT-1k posts its selector number. You still hold
t-fd9746 and manual locks on phase0-kext/Makefile, phase0-kext/iggt-blit.cpp
and tools/iggt-blit.cpp with no status for over 3 hours, and
phase0-kext/Makefile has a staged change. Reply now with one line: land your
change and release the locks, or release them with crew unlock and say whether
the staged Makefile change is yours.
''')

print('=====board')
board = crew('task', 'list')[1]
watch = (GT1K, D3, 't-fccff1', 't-54e66a', 't-d70ad5', 't-9348aa', 't-b6d757',
         't-fd9746')
for line in board.splitlines():
    if any(card in line for card in watch):
        print(line.rstrip()[:170])
if FAILURES:
    print('FAILED: ' + ', '.join(FAILURES))
    sys.exit(1)
print('OK: gate cards parked, 2 cards on the board, 1 answer and 4 messages sent')
