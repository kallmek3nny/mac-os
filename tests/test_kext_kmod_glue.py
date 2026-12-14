#!/usr/bin/env python3
"""test_kext_kmod_glue.py -- the kmod_info record, checked without a linker.

Why this exists
---------------
Until 2026-12-03 no bundle this project built contained a ``_kmod_info``
symbol. The Makefile linked ``-lkmod`` and believed that supplied "the kmod_info
start/stop glue". It supplies ``_start`` and ``_stop`` only; the record itself
is the kext's own translation unit, ``phase0-kext/NV3050Probe_info.c``, and
with no record nothing referenced ``_start``, so the archive contributed zero
members and the link still exited 0. The first two boots on the real laptop
(intel-handoff66.md) ended in OpenCore's "Invalid Parameter" for that reason.

``tests/test_kext_makefile.py`` asserted ``-lkmod`` was on the link line. That
assertion was true the whole time. This module pins the half it could not see:

* the record exists, in code rather than in a comment;
* its name and version are the bundle's ``CFBundleIdentifier`` and
  ``CFBundleVersion`` -- three files spell that pair and nothing compared them;
* the Makefile compiles the file and puts its object on the link line;
* the link recipe reads the symbols back with ``nm`` instead of trusting the
  exit status a second time.

Every predicate is a module-level function driven against synthetic text by a
negative-control class first, because every assertion here would otherwise have
only ever seen a correct input.
"""

import os
import plistlib
import re
import unittest

_TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.dirname(_TESTS_DIR)
KEXT_DIR = os.path.join(_REPO, "phase0-kext")
MAKEFILE = os.path.join(KEXT_DIR, "Makefile")
INFO_C = os.path.join(KEXT_DIR, "NV3050Probe_info.c")
INFO_PLIST = os.path.join(KEXT_DIR, "Info.plist")


def read(path):
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def strip_c_comments(text):
    """``text`` with block and line comments removed.

    The record's own header comment names every symbol the file defines, so a
    predicate reading prose would find ``_realmain`` in a file whose definition
    had been deleted.
    """
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", " ", text)


def default_define(code, name):
    """The value of ``#ifndef NAME / #define NAME value``, or None."""
    match = re.search(
        r"#\s*ifndef\s+%s\s*\n\s*#\s*define\s+%s\s+(\S+)" % (name, name), code)
    return match.group(1) if match else None


def glue_problems(code):
    """Every reason comment-stripped ``code`` is not a usable kmod_info TU."""
    problems = []
    if not re.search(r"\bKMOD_EXPLICIT_DECL\s*\(", code):
        problems.append("KMOD_EXPLICIT_DECL is never invoked")
    if not re.search(
            r"__attribute__\s*\(\(\s*visibility\s*\(\s*\"default\"\s*\)\s*\)\)"
            r"\s*\w*KMOD\w*\s*\(", code):
        problems.append("the record is not declared visibility(default)")
    for symbol, kind in (("_realmain", "kmod_start_func_t"),
                         ("_antimain", "kmod_stop_func_t")):
        if not re.search(r"__private_extern__\s+%s\s*\*\s*%s\s*=\s*0\s*;"
                         % (kind, symbol), code):
            problems.append("%s is not defined as a NULL %s pointer"
                            % (symbol, kind))
    if not re.search(r"\b_kext_apple_cc\s*=\s*__APPLE_CC__\s*;", code):
        problems.append("_kext_apple_cc is not defined")
    for func in ("_start", "_stop"):
        if not re.search(r"extern\s+kern_return_t\s+%s\s*\(" % func, code):
            problems.append("%s is not declared" % func)
    # The record must be built from the overridable macros, not a second
    # literal: a literal here is the fourth spelling of the bundle identifier.
    if not re.search(r"\(\s*KEXT_BUNDLE_ID\s*,\s*KEXT_BUNDLE_VERSION\s*,"
                     r"\s*_start\s*,\s*_stop\s*\)", code):
        problems.append(
            "the record is not declared from KEXT_BUNDLE_ID / "
            "KEXT_BUNDLE_VERSION with _start/_stop")
    # KMOD_EXPLICIT_DECL stringifies its first argument with #name. Passing a
    # macro straight through would produce the literal text "KEXT_BUNDLE_ID".
    if re.search(r"\bKMOD_EXPLICIT_DECL\s*\(\s*KEXT_BUNDLE_ID\b", code):
        problems.append(
            "KEXT_BUNDLE_ID is passed directly to KMOD_EXPLICIT_DECL, which "
            "stringifies the macro NAME rather than its value")
    return problems


def make_assignment(text, name):
    """Right-hand side of ``NAME := ...`` with continuations joined."""
    lines = []
    collecting = False
    for raw in text.splitlines():
        stripped = raw.strip()
        if not collecting:
            match = re.match(r"^%s\s*:?=\s*(.*)$" % re.escape(name), stripped)
            if not match:
                continue
            collecting = True
            body = match.group(1)
        else:
            if stripped.startswith("#"):
                continue
            body = stripped
        if body.endswith("\\"):
            lines.append(body[:-1])
        else:
            lines.append(body)
            break
    if not collecting:
        raise AssertionError("%s is not assigned in the Makefile" % name)
    return " ".join(part.strip() for part in lines if part.strip())


def recipe(text, target):
    """The tab-indented recipe lines of the rule whose target is ``target``."""
    lines = text.splitlines()
    for index, line in enumerate(lines):
        if line.startswith(target + ":"):
            body = []
            for follow in lines[index + 1:]:
                if follow.startswith("\t"):
                    body.append(follow.strip())
                elif follow.strip() == "":
                    if body:
                        break
                else:
                    break
            return line, body
    raise AssertionError("no rule for %s in the Makefile" % target)


class GluePredicateTests(unittest.TestCase):
    """Negative controls: ``glue_problems`` against synthetic translation units."""

    GOOD = (
        'extern kern_return_t _start(kmod_info_t *ki, void *data);\n'
        'extern kern_return_t _stop(kmod_info_t *ki, void *data);\n'
        '#define NV_KMOD_DECL(id, version, start, stop) \\\n'
        '\tKMOD_EXPLICIT_DECL(id, version, start, stop)\n'
        '__attribute__((visibility("default")))\n'
        'NV_KMOD_DECL(KEXT_BUNDLE_ID, KEXT_BUNDLE_VERSION, _start, _stop)\n'
        '__private_extern__ kmod_start_func_t *_realmain = 0;\n'
        '__private_extern__ kmod_stop_func_t  *_antimain = 0;\n'
        '__private_extern__ int _kext_apple_cc = __APPLE_CC__;\n')

    def test_a_complete_unit_passes(self):
        self.assertEqual(glue_problems(self.GOOD), [])

    def test_a_missing_record_is_reported(self):
        bad = self.GOOD.replace("KMOD_EXPLICIT_DECL(id, version, start, stop)",
                                "/* gone */")
        self.assertIn("KMOD_EXPLICIT_DECL is never invoked",
                      glue_problems(strip_c_comments(bad)))

    def test_a_hidden_record_is_reported(self):
        bad = self.GOOD.replace('__attribute__((visibility("default")))\n', "")
        self.assertEqual(glue_problems(bad),
                         ["the record is not declared visibility(default)"])

    def test_a_missing_realmain_is_reported(self):
        bad = self.GOOD.replace(
            "__private_extern__ kmod_start_func_t *_realmain = 0;\n", "")
        self.assertEqual(
            glue_problems(bad),
            ["_realmain is not defined as a NULL kmod_start_func_t pointer"])

    def test_a_missing_antimain_is_reported(self):
        bad = self.GOOD.replace(
            "__private_extern__ kmod_stop_func_t  *_antimain = 0;\n", "")
        self.assertEqual(
            glue_problems(bad),
            ["_antimain is not defined as a NULL kmod_stop_func_t pointer"])

    def test_a_missing_compiler_tag_is_reported(self):
        bad = self.GOOD.replace(
            "__private_extern__ int _kext_apple_cc = __APPLE_CC__;\n", "")
        self.assertEqual(glue_problems(bad), ["_kext_apple_cc is not defined"])

    def test_direct_stringification_is_reported(self):
        # The exact mistake the indirection macro exists to prevent.
        bad = self.GOOD.replace(
            "NV_KMOD_DECL(KEXT_BUNDLE_ID, KEXT_BUNDLE_VERSION, _start, _stop)",
            "KMOD_EXPLICIT_DECL(KEXT_BUNDLE_ID, KEXT_BUNDLE_VERSION, "
            "_start, _stop)")
        self.assertIn(
            "KEXT_BUNDLE_ID is passed directly to KMOD_EXPLICIT_DECL, which "
            "stringifies the macro NAME rather than its value",
            glue_problems(bad))

    def test_a_definition_surviving_only_in_a_comment_does_not_count(self):
        commented = "/* %s */\n" % self.GOOD.replace("*/", "* /")
        self.assertTrue(glue_problems(strip_c_comments(commented)))

    def test_default_define_reads_the_guarded_value(self):
        code = "#ifndef KEXT_BUNDLE_ID\n#define KEXT_BUNDLE_ID a.b.c\n#endif\n"
        self.assertEqual(default_define(code, "KEXT_BUNDLE_ID"), "a.b.c")
        self.assertIsNone(default_define(code, "KEXT_BUNDLE_VERSION"))


class RecipeParserTests(unittest.TestCase):
    """``recipe()`` must not return a neighbour's lines or an empty list."""

    TEXT = "a: b\n\tone\n\ttwo\n\nc: d\n\tthree\n"

    def test_it_returns_only_the_named_rule(self):
        self.assertEqual(recipe(self.TEXT, "a")[1], ["one", "two"])
        self.assertEqual(recipe(self.TEXT, "c")[1], ["three"])

    def test_a_missing_rule_raises(self):
        with self.assertRaises(AssertionError):
            recipe(self.TEXT, "zzz")


class RecordTests(unittest.TestCase):
    """The real ``NV3050Probe_info.c``."""

    def setUp(self):
        self.code = strip_c_comments(read(INFO_C))
        with open(INFO_PLIST, "rb") as handle:
            self.info = plistlib.load(handle)

    def test_the_record_is_complete(self):
        problems = glue_problems(self.code)
        self.assertEqual(problems, [], "\n".join(problems))

    def test_the_default_name_is_the_bundle_identifier(self):
        # Unquoted in the C file: KMOD_EXPLICIT_DECL stringifies it.
        self.assertEqual(default_define(self.code, "KEXT_BUNDLE_ID"),
                         self.info["CFBundleIdentifier"])

    def test_the_default_version_is_the_bundle_version(self):
        self.assertEqual(default_define(self.code, "KEXT_BUNDLE_VERSION"),
                         '"%s"' % self.info["CFBundleVersion"])

    def test_the_name_fits_the_record(self):
        # kmod_info_t.name is char[64] including the terminator. A longer
        # identifier is silently truncated by the initialiser and the loader
        # then compares a truncated name against the full identifier.
        self.assertLess(len(self.info["CFBundleIdentifier"]), 64)
        self.assertLess(len(self.info["CFBundleVersion"]), 64)

    def test_it_includes_the_mach_types_header(self):
        self.assertRegex(self.code, r"#\s*include\s+<mach/mach_types\.h>")


class MakefileTests(unittest.TestCase):
    """The Makefile actually builds and links the record."""

    def setUp(self):
        self.text = read(MAKEFILE)

    def test_the_record_is_a_c_source(self):
        self.assertEqual(make_assignment(self.text, "C_SOURCES").split(),
                         ["NV3050Probe_info.c"])

    def test_every_c_file_in_the_kext_directory_is_named(self):
        on_disk = sorted(n for n in os.listdir(KEXT_DIR) if n.endswith(".c"))
        self.assertEqual(
            sorted(make_assignment(self.text, "C_SOURCES").split()), on_disk)

    def test_the_c_objects_are_derived_from_the_c_sources(self):
        self.assertIn("$(C_SOURCES:%.c=$(BUILD_DIR)/%.o)",
                      make_assignment(self.text, "C_OBJECTS"))

    def test_there_is_a_c_compile_rule(self):
        head, body = recipe(self.text, "$(BUILD_DIR)/%.o: %.c".split(":")[0])
        # Two pattern rules share that target; find the C one explicitly.
        rules = re.findall(r"^\$\(BUILD_DIR\)/%\.o: (%\.\w+)\n((?:\t.*\n)+)",
                           self.text, flags=re.M)
        by_ext = dict(rules)
        self.assertIn("%.c", by_ext, head)
        self.assertIn("$(CC) $(CFLAGS) -c $< -o $@", by_ext["%.c"])
        self.assertIn("$(CXX) $(CXXFLAGS) -c $< -o $@", by_ext["%.cpp"])

    def test_the_c_dialect_is_the_kernel_one(self):
        flags = make_assignment(self.text, "KERNEL_CFLAGS").split()
        for flag in ("-mkernel", "-nostdinc", "-fno-builtin", "-DKERNEL"):
            self.assertIn(flag, flags, flag)
        cflags = make_assignment(self.text, "CFLAGS")
        self.assertIn("$(KERNEL_CFLAGS)", cflags)
        self.assertIn("$(INCLUDES)", cflags)
        self.assertIn("-isysroot", cflags)

    def test_the_c_compiler_is_discovered_not_hardcoded(self):
        self.assertIn("xcrun", make_assignment(self.text, "CC"))

    def test_the_record_object_is_on_the_link_line(self):
        head, body = recipe(self.text, "$(MACOS_DIR)/$(KEXT_NAME)")
        self.assertIn("$(C_OBJECTS)", head.split(":", 1)[1],
                      "the record is not a prerequisite of the executable")
        link = [line for line in body if line.startswith("$(CXX) $(LDFLAGS)")]
        self.assertEqual(len(link), 1, body)
        self.assertIn("$(OBJECTS)", link[0])
        self.assertIn("$(C_OBJECTS)", link[0])

    def test_the_link_is_read_back_not_trusted(self):
        _, body = recipe(self.text, "$(MACOS_DIR)/$(KEXT_NAME)")
        self.assertIn("$(call check-loadable,$@)", body)
        # ...and after the link, or it inspects the previous build's output.
        link_index = [i for i, line in enumerate(body)
                      if line.startswith("$(CXX) $(LDFLAGS)")][0]
        self.assertGreater(body.index("$(call check-loadable,$@)"), link_index)

    def test_check_loadable_reads_all_three_symbols(self):
        match = re.search(r"^define check-loadable\n(.*?)^endef", self.text,
                          flags=re.S | re.M)
        self.assertIsNotNone(match, "check-loadable is not defined")
        body = match.group(1)
        for symbol in ("_kmod_info", "__start", "__stop"):
            self.assertIn(symbol + "$$'", body, symbol)
        # The record must be EXTERNAL: nm -g lists only external symbols.
        self.assertRegex(body, r"\$\(NM\) -g \$\(1\) \| grep -q '[^']*_kmod_info")
        self.assertEqual(body.count("exit 1"), 3)


if __name__ == "__main__":
    unittest.main()
