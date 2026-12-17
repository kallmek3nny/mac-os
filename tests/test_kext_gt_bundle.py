#!/usr/bin/env python3
"""test_kext_gt_bundle.py -- the Intel-GT-only bundle (``make gt-kext``).

Why this exists
---------------
OpenCore can only inject a kext whose ``OSBundleLibraries`` are all in the boot
kernel collection. ``com.apple.iokit.IOGraphicsFamily`` is not (measured on the
laptop, intel-handoff66.md), and the full bundle depends on it for one
translation unit, the ``IOFramebuffer`` subclass. The first attempt to boot the
Intel bring-up was therefore refused before the kext's own code mattered, and
the workaround was an ad-hoc relink of six object files in a private scratch
directory -- a bundle no file in this tree described.

``IntelGtAccel.kext`` is that bundle made first-class: a Makefile target, its
own ``IntelGtAccel-Info.plist``, and the shared kmod_info record compiled under
its own identity. None of it can be built on the host, so this module pins the
properties a wrong edit would break silently:

* the six sources are a subset of the full bundle's (one compile, two links);
* no GT source reaches an IOGraphicsFamily header, directly or through a
  quoted include -- the property that makes the bundle injectable at all;
* the six sources are CLOSED: every class they define members of, they also
  register, so the link cannot need a seventh object;
* the plist names no library the boot collection lacks, no ``IOClass`` the six
  sources do not register, and the identity the Makefile compiles into the
  kmod_info record;
* each personality is byte-for-byte the full bundle's, apart from its owner.

The closure and include predicates are module-level functions with negative
controls, because a predicate that has only seen a correct tree is
indistinguishable from one that returns an empty list unconditionally.
"""

import os
import plistlib
import re
import unittest

_TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.dirname(_TESTS_DIR)
KEXT_DIR = os.path.join(_REPO, "phase0-kext")
MAKEFILE = os.path.join(KEXT_DIR, "Makefile")
FULL_PLIST = os.path.join(KEXT_DIR, "Info.plist")
GT_PLIST = os.path.join(KEXT_DIR, "IntelGtAccel-Info.plist")

# Libraries OpenCore cannot link an injected kext against. Kept identical in
# meaning to tools/check-kext-macho.py's NOT_IN_BOOT_KC; the test below reads
# that table rather than trusting this comment.
GRAPHICS_INCLUDE = re.compile(r'#\s*include\s*[<"]IOKit/(graphics|ndrvsupport)/')
QUOTED_INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
REGISTERS = re.compile(r"\bOSDefineMetaClassAndStructors\s*\(\s*(\w+)")
MEMBER_DEFINITION = re.compile(
    r"^(?:[A-Za-z_][\w \t<>*&,]*?[ \t*&])?(\w+)::~?\w+\s*\(", re.M)


def read(path):
    with open(path, "r", encoding="utf-8", errors="replace") as handle:
        return handle.read()


def make_variables(text):
    """Every ``NAME := value`` in the Makefile, continuations joined."""
    variables = {}
    lines = text.splitlines()
    index = 0
    while index < len(lines):
        match = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)\s*:?=\s*(.*)$", lines[index])
        if not match:
            index += 1
            continue
        name, body = match.group(1), match.group(2)
        parts = []
        while True:
            if body.endswith("\\"):
                parts.append(body[:-1].strip())
                index += 1
                body = lines[index].strip() if index < len(lines) else ""
                while body.startswith("#"):
                    index += 1
                    body = lines[index].strip() if index < len(lines) else ""
            else:
                parts.append(body.strip())
                break
        variables.setdefault(name, " ".join(p for p in parts if p))
        index += 1
    return variables


def expand(value, variables, limit=8):
    """Expand ``$(NAME)`` references, a bounded number of rounds."""
    for _ in range(limit):
        replaced = re.sub(
            r"\$\((\w+)\)",
            lambda m: variables.get(m.group(1), m.group(0)), value)
        if replaced == value:
            break
        value = replaced
    return value


def include_closure(names, texts):
    """``names`` plus every quoted include reachable from them in ``texts``."""
    seen = set()
    pending = list(names)
    while pending:
        name = pending.pop()
        if name in seen or name not in texts:
            continue
        seen.add(name)
        pending.extend(QUOTED_INCLUDE.findall(texts[name]))
    return seen


def graphics_includers(names, texts):
    """Files in the include closure of ``names`` that pull in IOGraphicsFamily."""
    return sorted(name for name in include_closure(names, texts)
                  if GRAPHICS_INCLUDE.search(texts[name]))


def unresolved_includes(names, texts):
    """Quoted includes reachable from ``names`` that name no file in ``texts``."""
    missing = set()
    for name in include_closure(names, texts):
        for target in QUOTED_INCLUDE.findall(texts[name]):
            if target not in texts:
                missing.add("%s includes %s" % (name, target))
    return sorted(missing)


def closure_problems(texts):
    """Classes a source set defines members of but does not register."""
    registered = set()
    for text in texts.values():
        registered.update(REGISTERS.findall(text))
    problems = []
    for name in sorted(texts):
        for owner in sorted(set(MEMBER_DEFINITION.findall(texts[name]))):
            if owner not in registered:
                problems.append("%s defines members of %s, which the set does "
                                "not register" % (name, owner))
    return problems


def kext_texts():
    return {name: read(os.path.join(KEXT_DIR, name))
            for name in os.listdir(KEXT_DIR)
            if name.endswith((".cpp", ".hpp", ".h", ".c"))}


class PredicateTests(unittest.TestCase):
    """Negative controls for the pure predicates."""

    def test_a_direct_graphics_include_is_found(self):
        texts = {"a.cpp": "#include <IOKit/graphics/IOFramebuffer.h>\n"}
        self.assertEqual(graphics_includers(["a.cpp"], texts), ["a.cpp"])

    def test_a_transitive_graphics_include_is_found(self):
        texts = {"a.cpp": '#include "b.hpp"\n',
                 "b.hpp": '#include "c.hpp"\n',
                 "c.hpp": "#include <IOKit/graphics/IOGraphicsTypes.h>\n"}
        self.assertEqual(graphics_includers(["a.cpp"], texts), ["c.hpp"])

    def test_an_unrelated_file_with_graphics_is_not_blamed(self):
        texts = {"a.cpp": '#include "b.hpp"\n', "b.hpp": "",
                 "fb.cpp": "#include <IOKit/graphics/IOFramebuffer.h>\n"}
        self.assertEqual(graphics_includers(["a.cpp"], texts), [])

    def test_a_pci_include_is_not_a_graphics_include(self):
        texts = {"a.cpp": "#include <IOKit/pci/IOPCIDevice.h>\n"}
        self.assertEqual(graphics_includers(["a.cpp"], texts), [])

    def test_a_dangling_quoted_include_is_reported(self):
        texts = {"a.cpp": '#include "gone.hpp"\n'}
        self.assertEqual(unresolved_includes(["a.cpp"], texts),
                         ["a.cpp includes gone.hpp"])

    def test_a_closed_set_has_no_closure_problems(self):
        texts = {"a.cpp": "OSDefineMetaClassAndStructors(A, IOService);\n"
                          "bool A::start(IOService *p) { return true; }\n",
                 "a2.cpp": "void A::helper() {}\n"}
        self.assertEqual(closure_problems(texts), [])

    def test_a_member_of_an_unregistered_class_is_reported(self):
        texts = {"a.cpp": "OSDefineMetaClassAndStructors(A, IOService);\n",
                 "b.cpp": "void B::helper() {}\n"}
        self.assertEqual(
            closure_problems(texts),
            ["b.cpp defines members of B, which the set does not register"])

    def test_make_variables_joins_continuations_and_expands(self):
        variables = make_variables("A := x\nB := $(A).y \\\n\tz\nC = $(B)\n")
        self.assertEqual(variables["B"], "$(A).y z")
        self.assertEqual(expand(variables["C"], variables), "x.y z")


class SourceSetTests(unittest.TestCase):
    def setUp(self):
        self.variables = make_variables(read(MAKEFILE))
        self.gt = self.variables["GT_SOURCES"].split()
        self.full = self.variables["SOURCES"].split()
        self.texts = kext_texts()

    def test_there_are_gt_sources(self):
        self.assertGreaterEqual(len(self.gt), 2)
        self.assertEqual(len(self.gt), len(set(self.gt)))

    def test_every_gt_source_is_also_in_the_full_bundle(self):
        # One compile, two links. A GT-only file would be a translation unit
        # the full bundle silently lacks.
        self.assertEqual([n for n in self.gt if n not in self.full], [])

    def test_every_gt_source_exists(self):
        for name in self.gt:
            self.assertIn(name, self.texts, name)

    def test_no_gt_source_reaches_iographicsfamily(self):
        self.assertEqual(graphics_includers(self.gt, self.texts), [])

    def test_the_full_bundle_does_reach_iographicsfamily(self):
        # The far side: if this went empty the predicate above would be
        # passing because the pattern matches nothing in this tree at all.
        # The include itself sits in the shell's header, so the closure names
        # IntelFbPresentProbe.hpp; what matters is that the full set reaches
        # it and that it is reached ONLY through the framebuffer shell.
        found = graphics_includers(self.full, self.texts)
        self.assertTrue(found)
        without_fb = [n for n in self.full if n != "IntelFbPresentProbe.cpp"]
        self.assertEqual(graphics_includers(without_fb, self.texts), [],
                         "a second translation unit reaches IOGraphicsFamily")

    def test_every_quoted_include_resolves(self):
        self.assertEqual(unresolved_includes(self.gt, self.texts), [])

    def test_the_gt_sources_are_a_closed_set(self):
        problems = closure_problems({n: self.texts[n] for n in self.gt})
        self.assertEqual(problems, [], "\n".join(problems))

    def test_removing_a_gt_source_opens_the_set(self):
        # Non-vacuity on the live tree: the closure predicate must notice when
        # the registering file is taken away.
        owner = [n for n in self.gt if REGISTERS.search(self.texts[n])]
        self.assertTrue(owner)
        remaining = {n: self.texts[n] for n in self.gt if n != "IntelGtBringup.cpp"}
        self.assertTrue(closure_problems(remaining))


class PlistTests(unittest.TestCase):
    def setUp(self):
        self.variables = make_variables(read(MAKEFILE))
        with open(GT_PLIST, "rb") as handle:
            self.gt = plistlib.load(handle)
        with open(FULL_PLIST, "rb") as handle:
            self.full = plistlib.load(handle)
        self.texts = kext_texts()
        self.gt_sources = self.variables["GT_SOURCES"].split()

    def test_identity_matches_the_makefile(self):
        self.assertEqual(self.gt["CFBundleIdentifier"],
                         expand(self.variables["GT_BUNDLE_ID"], self.variables))
        self.assertEqual(self.gt["CFBundleVersion"],
                         self.variables["GT_VERSION"])
        self.assertEqual(self.gt["CFBundleExecutable"],
                         self.variables["GT_KEXT_NAME"])
        self.assertEqual(self.gt["CFBundlePackageType"], "KEXT")

    def test_the_two_bundles_have_distinct_identifiers(self):
        self.assertNotEqual(self.gt["CFBundleIdentifier"],
                            self.full["CFBundleIdentifier"])

    def test_no_library_outside_the_boot_collection(self):
        import importlib.util
        spec = importlib.util.spec_from_file_location(
            "check_kext_macho", os.path.join(_REPO, "tools", "check-kext-macho.py"))
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        self.assertTrue(module.NOT_IN_BOOT_KC)
        for bundle in self.gt["OSBundleLibraries"]:
            self.assertNotIn(bundle, module.NOT_IN_BOOT_KC, bundle)
        # The far side: the full bundle is the one that trips it.
        self.assertTrue(set(self.full["OSBundleLibraries"])
                        & set(module.NOT_IN_BOOT_KC))

    def test_libraries_are_the_full_bundles_minus_graphics(self):
        expected = dict(self.full["OSBundleLibraries"])
        expected.pop("com.apple.iokit.IOGraphicsFamily")
        self.assertEqual(self.gt["OSBundleLibraries"], expected)

    def test_every_ioclass_is_registered_by_a_gt_source(self):
        registered = set()
        for name in self.gt_sources:
            registered.update(REGISTERS.findall(self.texts[name]))
        personalities = self.gt["IOKitPersonalities"]
        self.assertTrue(personalities)
        for key, personality in personalities.items():
            self.assertIn(personality["IOClass"], registered, key)

    def test_each_personality_is_owned_by_this_bundle(self):
        for key, personality in self.gt["IOKitPersonalities"].items():
            self.assertEqual(personality["CFBundleIdentifier"],
                             self.gt["CFBundleIdentifier"], key)

    def test_each_personality_matches_the_full_bundles(self):
        for key, personality in self.gt["IOKitPersonalities"].items():
            self.assertIn(key, self.full["IOKitPersonalities"], key)
            theirs = dict(self.full["IOKitPersonalities"][key])
            mine = dict(personality)
            theirs.pop("CFBundleIdentifier")
            mine.pop("CFBundleIdentifier")
            self.assertEqual(mine, theirs, key)

    def test_the_plist_has_no_carriage_returns(self):
        # IOCFUnserialize rejects CRLF XML (Makefile, Info.plist rule). The
        # full plist is normalised by plutil at build time; keep this one LF so
        # a hand-copied bundle is also valid.
        with open(GT_PLIST, "rb") as handle:
            self.assertNotIn(b"\r", handle.read())


class MakefileTests(unittest.TestCase):
    def setUp(self):
        self.text = read(MAKEFILE)
        self.variables = make_variables(self.text)

    def rule(self, target):
        lines = self.text.splitlines()
        for index, line in enumerate(lines):
            if line.startswith(target + ":"):
                body = []
                for follow in lines[index + 1:]:
                    if follow.startswith("\t"):
                        body.append(follow.strip())
                    else:
                        break
                return line, body
        self.fail("no rule for %s" % target)

    def test_gt_objects_are_the_shared_objects(self):
        self.assertEqual(self.variables["GT_OBJECTS"],
                         "$(GT_SOURCES:%.cpp=$(BUILD_DIR)/%.o)")

    def test_the_record_is_recompiled_under_the_gt_identity(self):
        head, body = self.rule("$(GT_INFO_OBJECT)")
        self.assertIn("NV3050Probe_info.c", head)
        joined = " ".join(line.rstrip("\\").strip() for line in body)
        self.assertIn("-DKEXT_BUNDLE_ID=$(GT_BUNDLE_ID)", joined)
        self.assertIn("'-DKEXT_BUNDLE_VERSION=\"$(GT_VERSION)\"'", joined)
        self.assertIn("$(CC) $(CFLAGS)", joined)

    def test_the_gt_record_object_cannot_collide_with_the_full_one(self):
        gt_object = expand(self.variables["GT_INFO_OBJECT"], self.variables)
        full_objects = expand(self.variables["C_OBJECTS"], self.variables)
        self.assertNotIn(gt_object, full_objects.split())
        self.assertNotEqual(os.path.dirname(gt_object),
                            expand("$(BUILD_DIR)", self.variables))

    def test_the_gt_link_uses_only_gt_objects_and_is_read_back(self):
        head, body = self.rule("$(GT_MACOS_DIR)/$(GT_KEXT_NAME)")
        link = [line for line in body if line.startswith("$(CXX) $(LDFLAGS)")]
        self.assertEqual(len(link), 1, body)
        self.assertIn("$(GT_OBJECTS) $(GT_INFO_OBJECT)", link[0])
        self.assertNotIn("$(OBJECTS)", link[0].replace("$(GT_OBJECTS)", ""))
        self.assertNotIn("$(C_OBJECTS)", link[0])
        self.assertIn("$(call check-loadable,$@)", body)

    def test_the_gt_plist_is_the_gt_source_plist(self):
        head, body = self.rule("$(GT_CONTENTS)/Info.plist")
        self.assertIn("IntelGtAccel-Info.plist", head)
        self.assertTrue(any("plutil -convert xml1" in line for line in body))

    def test_gt_kext_is_a_phony_target_that_builds_the_bundle(self):
        self.assertRegex(self.text, r"(?m)^\.PHONY: gt-kext$")
        self.assertRegex(self.text,
                         r"(?m)^gt-kext: \$\(BUILD_DIR\)/\$\(GT_KEXT_BUNDLE\)$")

    def test_the_default_target_is_still_the_full_bundle(self):
        first = re.search(r"(?m)^([a-z][\w-]*):", self.text)
        self.assertEqual(first.group(1), "all")


if __name__ == "__main__":
    unittest.main()
