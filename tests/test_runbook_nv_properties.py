"""NV-RUNBOOK-GATE (t-3a70ff): the kextload runbook's NV* keys vs phase0-kext.

Section 7 of OPERATOR-ACTION-3050-kextload.md lists the NV* IORegistry keys an
operator should look for after the one RTX 3050 kext load, each cited to the
phase0-kext file and lines whose setProperty() publishes it. That load happens
once, on hardware nobody here has. A key the runbook names that the binary
never publishes sends the operator looking for evidence that cannot exist; a
key the binary publishes that the runbook omits is evidence nobody reads. Both
drift silently whenever a service gains, loses or moves a setProperty().

Two directions, each with its own negative control on a throwaway tree:

  runbook -> source   Every key in a section-7 table is published by a
                      setProperty("NV...") in the file named in that table's
                      header, at least one line the row cites is such a
                      publication, and every line the row cites publishes one
                      of the row's keys, so a stale line number fails.
  source -> runbook   Every NV* key that a setProperty() in phase0-kext
                      publishes, by string literal or through a #define or
                      const naming one, is a key in a section-7 table for the
                      file that publishes it. Prose mentions do not count.

Comments are blanked before scanning, so a commented-out setProperty() is not
a publication. removeProperty(), lookups and #define'd input-property names
are not publications either.

Run:  python -m unittest discover -s tests -p test_runbook_nv_properties.py -v
"""

import bisect
import os
import re
import shutil
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

RUNBOOK = "OPERATOR-ACTION-3050-kextload.md"
KEXT_DIR = "phase0-kext"
SOURCE_EXTENSIONS = (".cpp", ".hpp", ".h", ".c", ".cc")
SKIP_DIRS = ("build",)

KEY_RE = re.compile(r"NV[A-Za-z0-9_]*")
CODE_SPAN_RE = re.compile(r"`([^`]*)`")
CELL_SPLIT_RE = re.compile(r"(?<!\\)\|")
LINE_REF_RE = re.compile(r":(\d+)(?:-(\d+))?")
SECTION_RE = re.compile(r"##\s+7\.")
SUBSECTION_RE = re.compile(r"###\s+(7\.\d+)\b")

SETPROPERTY_RE = re.compile(
    r"\bsetProperty\s*\(\s*"
    r"(?:\"([^\"\\\n]*)\""
    r"|([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*))")
DEFINE_RE = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)[ \t]+"
    r"\"(NV[^\"\\\n]*)\"[ \t]*$", re.M)
CONST_RE = re.compile(
    r"\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[\s*\])?\s*=\s*\"(NV[^\"\\\n]*)\"\s*;")


# ---------------------------------------------------------------------------
# Runbook side
# ---------------------------------------------------------------------------

def split_row(line):
    """Cells of one Markdown table row, outer pipes removed, cells stripped."""
    body = line.strip()
    if body.startswith("|"):
        body = body[1:]
    if body.endswith("|") and not body.endswith("\\|"):
        body = body[:-1]
    return [cell.strip() for cell in CELL_SPLIT_RE.split(body)]


def is_table_line(line):
    return line.lstrip().startswith("|")


def is_separator(line):
    body = line.strip()
    return "-" in body and not body.replace("|", "").replace(
        "-", "").replace(":", "").strip()


def parse_row(line, lineno, cited_file, problems):
    """One key row -> {lineno, file, keys, lines}, or None after a problem."""
    where = "%s:%d" % (RUNBOOK, lineno)
    cells = split_row(line)
    if len(cells) < 2:
        problems.append("%s: table row has fewer than two cells" % where)
        return None

    keys = CODE_SPAN_RE.findall(cells[0])
    leftover = CODE_SPAN_RE.sub("", cells[0]).replace(",", "").strip()
    if not keys or leftover or not all(KEY_RE.fullmatch(k) for k in keys):
        problems.append("%s: Key cell %r is not a comma-separated list of "
                        "`NV...` code spans, so it cannot be checked"
                        % (where, cells[0]))
        return None

    cited = set()
    for span in CODE_SPAN_RE.findall(cells[1]):
        ref = LINE_REF_RE.fullmatch(span)
        if not ref:
            continue  # a value label such as `observed`, not a line
        first = int(ref.group(1))
        last = int(ref.group(2) or first)
        if last < first:
            problems.append("%s: line range `%s` runs backwards" % (where, span))
            continue
        cited.update(range(first, last + 1))
    if not cited:
        problems.append("%s: row cites no `:line` in %s" % (where, cited_file))
        return None

    return {"lineno": lineno, "file": cited_file, "keys": keys,
            "lines": cited}


def parse_runbook(text):
    """Key rows of every table in section 7. Returns (rows, problems)."""
    lines = text.splitlines()
    problems = []

    start = None
    for index, line in enumerate(lines):
        if SECTION_RE.match(line):
            start = index
            break
    if start is None:
        return [], ["%s: no `## 7.` heading, so there is no key list to "
                    "check" % RUNBOOK]
    end = len(lines)
    for index in range(start + 1, len(lines)):
        if lines[index].startswith("## "):
            end = index
            break

    rows = []
    counts = {}
    current = "7"
    index = start + 1
    while index < end:
        line = lines[index]
        sub = SUBSECTION_RE.match(line)
        if sub:
            current = sub.group(1)
            counts.setdefault(current, 0)
            index += 1
            continue
        if not is_table_line(line):
            index += 1
            continue

        header_no = index + 1
        cells = split_row(line)
        spans = CODE_SPAN_RE.findall(cells[1]) if len(cells) > 1 else []
        if (cells[0] != "Key" or len(spans) != 1
                or not spans[0].startswith(KEXT_DIR + "/")):
            problems.append("%s:%d: table header is not `| Key | `%s/<file>` "
                            "| ... |`, so its rows cannot be checked"
                            % (RUNBOOK, header_no, KEXT_DIR))
            while index < end and is_table_line(lines[index]):
                index += 1
            continue
        cited_file = spans[0]
        index += 1
        if index < end and is_separator(lines[index]):
            index += 1
        else:
            problems.append("%s:%d: table header is not followed by a "
                            "|---| separator row" % (RUNBOOK, header_no))

        while index < end and is_table_line(lines[index]):
            row = parse_row(lines[index], index + 1, cited_file, problems)
            if row is not None:
                rows.append(row)
                counts[current] = counts.get(current, 0) + 1
            index += 1

    if not rows:
        problems.append("%s: section 7 has no key table rows" % RUNBOOK)
    for sub in sorted(counts):
        if counts[sub] == 0:
            problems.append("%s: section %s has no key table rows; a table "
                            "the parser skipped would hide its keys"
                            % (RUNBOOK, sub))
    return rows, problems


# ---------------------------------------------------------------------------
# Source side
# ---------------------------------------------------------------------------

def strip_comments(text):
    """Blank C/C++ comments, keeping newlines and string/char literals."""
    out = []
    state = None
    index, size = 0, len(text)
    while index < size:
        char = text[index]
        pair = text[index:index + 2]
        if state is None:
            if pair == "//":
                state = "line"
                out.append("  ")
                index += 2
                continue
            if pair == "/*":
                state = "block"
                out.append("  ")
                index += 2
                continue
            if char in "\"'":
                state = char
            out.append(char)
            index += 1
        elif state == "line":
            if char == "\n":
                state = None
            out.append(char if char == "\n" else " ")
            index += 1
        elif state == "block":
            if pair == "*/":
                state = None
                out.append("  ")
                index += 2
                continue
            out.append(char if char == "\n" else " ")
            index += 1
        else:
            if char == "\\" and index + 1 < size:
                out.append(pair)
                index += 2
                continue
            if char == state or char == "\n":
                state = None
            out.append(char)
            index += 1
    return "".join(out)


def scan_sources(root):
    """NV* publications in root/phase0-kext.

    Returns (pubs, problems): pubs maps 'phase0-kext/<file>' to
    {key: [line, ...]}, one line per setProperty() that publishes the key.
    """
    kext = os.path.join(root, KEXT_DIR)
    if not os.path.isdir(kext):
        return {}, ["%s/ does not exist under %s" % (KEXT_DIR, root)]

    texts = {}
    for dirpath, dirnames, filenames in os.walk(kext):
        dirnames[:] = sorted(d for d in dirnames
                             if d not in SKIP_DIRS and not d.startswith("."))
        for name in sorted(filenames):
            if not name.endswith(SOURCE_EXTENSIONS):
                continue
            path = os.path.join(dirpath, name)
            rel = os.path.relpath(path, root).replace(os.sep, "/")
            with open(path, encoding="utf-8", errors="replace") as handle:
                texts[rel] = strip_comments(handle.read())

    constants = {}
    for text in texts.values():
        for pattern in (DEFINE_RE, CONST_RE):
            for match in pattern.finditer(text):
                constants.setdefault(match.group(1), set()).add(match.group(2))

    pubs = {}
    problems = []
    for rel in sorted(texts):
        text = texts[rel]
        starts = [0] + [i + 1 for i, c in enumerate(text) if c == "\n"]
        for match in SETPROPERTY_RE.finditer(text):
            line = bisect.bisect_right(starts, match.start())
            key = match.group(1)
            if key is None:
                values = constants.get(match.group(2).split("::")[-1])
                if not values:
                    continue  # not a constant naming an NV* key
                if len(values) > 1:
                    problems.append("%s:%d: setProperty(%s, ...) could name "
                                    "any of %s" % (rel, line, match.group(2),
                                                   ", ".join(sorted(values))))
                    continue
                key = next(iter(values))
            if KEY_RE.fullmatch(key):
                pubs.setdefault(rel, {}).setdefault(key, []).append(line)
    return pubs, problems


# ---------------------------------------------------------------------------
# The gate
# ---------------------------------------------------------------------------

def fmt_lines(lines):
    return ", ".join(":%d" % line for line in sorted(set(lines)))


def check(root):
    """Compare section 7 of root/RUNBOOK with root/phase0-kext.

    Returns (problems, stats). problems holds 'file:line: message' strings and
    is empty when both directions hold. stats counts what was examined, so a
    clean result can be told apart from an empty one.
    """
    stats = {"rows": 0, "keys": 0, "publications": 0, "files": 0}
    try:
        with open(os.path.join(root, RUNBOOK), encoding="utf-8") as handle:
            text = handle.read()
    except OSError as exc:
        return ["cannot read %s: %s" % (RUNBOOK, exc)], stats

    rows, problems = parse_runbook(text)
    pubs, scan_problems = scan_sources(root)
    problems.extend(scan_problems)
    stats["rows"] = len(rows)
    stats["files"] = len(pubs)
    stats["publications"] = sum(len(lines) for keys in pubs.values()
                                for lines in keys.values())

    by_line = {}
    for rel, keys in pubs.items():
        for key, lines in keys.items():
            for line in lines:
                by_line.setdefault((rel, line), set()).add(key)

    # runbook -> source
    listed = set()
    for row in rows:
        where = "%s:%d" % (RUNBOOK, row["lineno"])
        cited_file = row["file"]
        if not os.path.isfile(os.path.join(root, *cited_file.split("/"))):
            problems.append("%s: cites %s, which does not exist"
                            % (where, cited_file))
            continue
        file_pubs = pubs.get(cited_file, {})
        for key in row["keys"]:
            listed.add((cited_file, key))
            lines = file_pubs.get(key)
            if not lines:
                problems.append("%s: `%s` is not published by any "
                                "setProperty() in %s"
                                % (where, key, cited_file))
            elif not row["lines"].intersection(lines):
                problems.append("%s: `%s` is published in %s at %s, but the "
                                "row cites none of them"
                                % (where, key, cited_file, fmt_lines(lines)))
        for line in sorted(row["lines"]):
            if not by_line.get((cited_file, line), set()).intersection(
                    row["keys"]):
                problems.append("%s: cites %s:%d, which publishes no key of "
                                "this row" % (where, cited_file, line))
    stats["keys"] = len(listed)

    # source -> runbook
    for rel in sorted(pubs):
        for key in sorted(pubs[rel]):
            if (rel, key) not in listed:
                problems.append("%s:%d: publishes `%s`, which no section-7 "
                                "table for %s lists"
                                % (rel, pubs[rel][key][0], key, rel))
    return problems, stats


# ---------------------------------------------------------------------------
# The real tree
# ---------------------------------------------------------------------------

class RunbookMatchesPhase0Kext(unittest.TestCase):
    """The gate itself, over this repository."""

    def test_section_7_and_phase0_kext_agree_in_both_directions(self):
        problems, stats = check(ROOT)
        if problems:
            self.fail("%s and %s/ disagree (%d problem(s)):\n%s"
                      % (RUNBOOK, KEXT_DIR, len(problems),
                         "\n".join(problems)))
        # A gate that examined nothing also reports no problems.
        self.assertGreater(stats["rows"], 0, stats)
        self.assertGreater(stats["keys"], 0, stats)
        self.assertGreater(stats["publications"], 0, stats)
        self.assertGreater(stats["files"], 0, stats)


# ---------------------------------------------------------------------------
# Controls on a throwaway tree
# ---------------------------------------------------------------------------
#
# Line 5 holds two publications behind a string containing /* and //. If the
# comment stripper read either as a comment, NVFakeMode (and, for /*, the
# line-6 publication) would vanish and the good fixture would be rejected.
# Lines 4 and 7 are commented-out publications and line 8 is a clear; if any
# of them counted, the good fixture would be rejected for an unlisted key.

FIXTURE_CPP = """\
bool NVFake::start(IOService *provider)
{
    setProperty("NVFakeRequested", false);
    // setProperty("NVFakeLineComment", true);
    setProperty("NVFakeState", "a/*b//c"); setProperty("NVFakeMode", 2ULL, 32);
    setProperty("NVFakeRequested", true);
    /* setProperty("NVFakeBlockComment", 1ULL, 32); */
    removeProperty("NVFakeCleared");
    return true;
}
"""

FIXTURE_HPP = """\
#define NV_FAKE_INPUT_PROPERTY "NVFakeInput"

class NVFake : public IOService
{
};
"""

FIXTURE_RUNBOOK = """\
# OPERATOR ACTION: fixture

## 6. Capture

`NVFakeProseOnly` is named here, outside section 7.

## 7. NV* registry properties

Every key below is published by a `setProperty("NV...", ...)` call.

### 7.1 NVFake (no gate)

| Key | `phase0-kext/NVFake.cpp` | What the value proves or refutes |
|---|---|---|
| `NVFakeRequested` | `:3` (No), `:6` (Yes) | Yes proves the gate parsed. |
| `NVFakeState`, `NVFakeMode` | `:5` | The state string and the mode. |

Source gap: `NVFakeCleared` is cleared at `:8` and never published.

## 8. After
"""


class FixtureTree(unittest.TestCase):
    """Builds a throwaway repository root and runs check() over it."""

    def setUp(self):
        self.root = tempfile.mkdtemp(prefix="runbookgate_")
        self.addCleanup(shutil.rmtree, self.root, True)
        os.makedirs(os.path.join(self.root, KEXT_DIR))

    def write(self, runbook=FIXTURE_RUNBOOK, cpp=FIXTURE_CPP, hpp=FIXTURE_HPP):
        self._text(RUNBOOK, runbook)
        self._text(KEXT_DIR + "/NVFake.cpp", cpp)
        self._text(KEXT_DIR + "/NVFake.hpp", hpp)

    def _text(self, rel, body):
        path = os.path.join(self.root, *rel.split("/"))
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)

    def mutate(self, original, old, new):
        changed = original.replace(old, new, 1)
        self.assertNotEqual(changed, original,
                            "the mutation did not apply -- the anchor text no "
                            "longer matches the fixture, so this test would "
                            "run against an unmutated tree")
        return changed

    def assertRejected(self, needle):
        problems, _ = check(self.root)
        joined = "\n".join(problems)
        self.assertTrue(problems, "the gate accepted the mutation")
        self.assertIn(needle, joined,
                      "rejected, but for a reason that does not mention %r, "
                      "so this control does not show the intended check "
                      "fired:\n%s" % (needle, joined))
        return problems

    def assertAccepted(self):
        problems, stats = check(self.root)
        self.assertEqual(problems, [], "the gate rejected a good tree:\n%s"
                         % "\n".join(problems))
        return stats


class GoodFixturePasses(FixtureTree):
    """The control on the controls. If this is red, nothing below means anything."""

    def test_the_unmutated_fixture_is_accepted(self):
        self.write()
        stats = self.assertAccepted()
        self.assertEqual(stats["rows"], 2, stats)
        self.assertEqual(stats["keys"], 3, stats)
        # :3, :5 twice, :6. Comments, the clear and the #define are not.
        self.assertEqual(stats["publications"], 4, stats)
        self.assertEqual(stats["files"], 1, stats)


class RunbookToSource(FixtureTree):
    """A key the runbook names must be published where it says."""

    def test_a_named_key_the_source_never_publishes_is_caught(self):
        """Negative control for this direction."""
        runbook = self.mutate(FIXTURE_RUNBOOK,
                              "| `NVFakeState`, `NVFakeMode` |",
                              "| `NVFakeState`, `NVFakeMode`, "
                              "`NVFakeNeverPublished` |")
        self.write(runbook=runbook)
        self.assertRejected("`NVFakeNeverPublished` is not published by any "
                            "setProperty() in phase0-kext/NVFake.cpp")

    def test_a_publication_the_source_drops_is_caught(self):
        cpp = self.mutate(FIXTURE_CPP,
                          ' setProperty("NVFakeMode", 2ULL, 32);', "")
        self.write(cpp=cpp)
        self.assertRejected("`NVFakeMode` is not published by any "
                            "setProperty() in phase0-kext/NVFake.cpp")

    def test_a_stale_line_number_is_caught(self):
        runbook = self.mutate(FIXTURE_RUNBOOK,
                              "`:3` (No), `:6` (Yes)",
                              "`:3` (No), `:7` (Yes)")
        self.write(runbook=runbook)
        self.assertRejected("cites phase0-kext/NVFake.cpp:7, which publishes "
                            "no key of this row")


class SourceToRunbook(FixtureTree):
    """A key phase0-kext publishes must be listed for the file publishing it."""

    def test_an_unlisted_publication_is_caught(self):
        """Negative control for this direction."""
        cpp = self.mutate(FIXTURE_CPP,
                          '    removeProperty("NVFakeCleared");\n',
                          '    setProperty("NVFakeExtra", 1ULL, 32);\n'
                          '    removeProperty("NVFakeCleared");\n')
        self.write(cpp=cpp)
        self.assertRejected("phase0-kext/NVFake.cpp:8: publishes "
                            "`NVFakeExtra`, which no section-7 table for "
                            "phase0-kext/NVFake.cpp lists")

    def test_a_publication_through_a_named_constant_is_caught(self):
        cpp = self.mutate(FIXTURE_CPP,
                          '    removeProperty("NVFakeCleared");\n',
                          '    setProperty(NV_FAKE_INPUT_PROPERTY, true);\n'
                          '    removeProperty("NVFakeCleared");\n')
        self.write(cpp=cpp)
        self.assertRejected("publishes `NVFakeInput`, which no section-7 "
                            "table for phase0-kext/NVFake.cpp lists")

    def test_a_key_named_only_in_prose_is_still_unlisted(self):
        cpp = self.mutate(FIXTURE_CPP,
                          '    removeProperty("NVFakeCleared");\n',
                          '    setProperty("NVFakeCleared", false);\n')
        self.write(cpp=cpp)
        self.assertRejected("publishes `NVFakeCleared`, which no section-7 "
                            "table for phase0-kext/NVFake.cpp lists")


if __name__ == "__main__":
    unittest.main()
