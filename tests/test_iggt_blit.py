"""Execute the actual iggt-blit client against a test-only IOKit transport.

These are host client/ABI checks, not evidence of GPU execution. The native
source is compiled unchanged; only the IOKit/Mach headers and transport are
replaced at link time. CXX may select a GCC/Clang-compatible compiler. Without
one, unittest discovery explicitly skips this suite.

Run: python -m unittest discover -s tests -p test_iggt_blit.py -v
"""
import collections
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
from types import SimpleNamespace
import unittest

ROOT = Path(__file__).resolve().parents[1]
FIXTURE = ROOT / "tests/fixtures/iggt_blit"
CAPACITY = 65536


class IgGtBlitClientTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = (os.environ.get("CXX") or shutil.which("g++") or
                    shutil.which("clang++") or shutil.which("c++"))
        if not compiler:
            raise unittest.SkipTest("iggt-blit host tests need a GCC/Clang C++ compiler (CXX)")
        cls.temporary = tempfile.TemporaryDirectory(prefix="iggt-blit-host-", dir=ROOT / "tests")
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.work = Path(cls.temporary.name)
        cls.executable = cls.work / ("iggt-blit.exe" if os.name == "nt" else "iggt-blit")
        cls.environment = dict(os.environ)
        # Also make MinGW runtime DLLs discoverable when CXX is an absolute path.
        resolved = Path(shutil.which(compiler) or compiler).resolve()
        cls.environment["PATH"] = str(resolved.parent) + os.pathsep + os.environ.get("PATH", "")
        command = [compiler, "-std=c++11", "-O2", "-Wall", "-Wextra", "-Werror",
                   "-I", str(FIXTURE), "-I", str(ROOT / "phase0-kext"),
                   str(ROOT / "tools/iggt-blit.cpp"), str(FIXTURE / "transport.cpp"),
                   "-o", str(cls.executable)]
        result = subprocess.run(command, cwd=cls.work, env=cls.environment,
                                capture_output=True, text=True, timeout=120)
        if result.returncode:
            raise AssertionError("actual client build failed:\n" + result.stdout + result.stderr)

    def setUp(self):
        directory = tempfile.TemporaryDirectory(prefix="case-", dir=self.work)
        self.addCleanup(directory.cleanup)
        self.directory = Path(directory.name)

    def run_client(self, args=("--self-test",), *, fault=None, at=1, offset=None, capture=False):
        with tempfile.TemporaryDirectory(prefix="run-", dir=self.directory) as directory:
            directory = Path(directory)
            trace = directory / "trace.jsonl"
            wire = directory / "requests.bin"
            env = {key: value for key, value in self.environment.items()
                   if not key.startswith("IGGT_BLIT_FAKE_")}
            env["IGGT_BLIT_FAKE_TRACE"] = str(trace)
            env["IGGT_BLIT_FAKE_AT"] = str(at)
            if fault:
                env["IGGT_BLIT_FAKE_FAULT"] = fault
            if offset is not None:
                env["IGGT_BLIT_FAKE_OFFSET"] = str(offset)
            if capture:
                env["IGGT_BLIT_FAKE_CAPTURE"] = str(wire)
            process = subprocess.run([str(self.executable), *map(str, args)],
                                     cwd=self.directory, env=env, capture_output=True,
                                     text=True, timeout=15)
            events = [json.loads(line) for line in trace.read_text().splitlines()] if trace.exists() else []
            captured = []
            data = wire.read_bytes() if wire.exists() else b""
            while data:
                selector, size = struct.unpack_from("<II", data)
                self.assertGreaterEqual(len(data), 8 + size)
                captured.append((selector, data[8:8 + size]))
                data = data[8 + size:]
            return SimpleNamespace(process=process, events=events, captured=captured,
                                   calls=[event for event in events if event["event"] == "call"])

    def assert_success(self, result):
        self.assertEqual(result.process.returncode, 0, result.process.stdout + result.process.stderr)
        self.assertIn("SELF-TEST PASS cases=8/8 operations=48/48", result.process.stdout)
        self.assertNotIn("SELF-TEST FAIL", result.process.stderr)

    def assert_failed_at(self, result, at):
        self.assertEqual(result.process.returncode, 1, result.process.stdout + result.process.stderr)
        self.assertIn("SELF-TEST FAIL", result.process.stderr)
        self.assertNotIn("SELF-TEST PASS cases=", result.process.stdout)
        self.assertIn(f"operations={at - 1}/48", result.process.stderr)
        self.assertEqual(len(result.calls), at, "must stop at the first failed reply")
        events = [event["event"] for event in result.events]
        self.assertEqual(events.count("open"), 1)
        self.assertEqual(events.count("close"), 1)
        self.assertEqual(events[-1], "close")

    def first_geometry_calls(self):
        result = self.run_client()
        self.assert_success(result)
        first = {}
        for call in result.calls:
            key = tuple(call[field] for field in ("width", "height", "pitch", "selector"))
            first.setdefault(key, call)
        return list(first.values())

    def test_success_exercises_bounded_geometry_and_one_connection(self):
        result = self.run_client()
        self.assert_success(result)
        events = [event["event"] for event in result.events]
        self.assertEqual(events[:4], ["match", "lookup", "open", "release"])
        for event in ("match", "lookup", "open", "release", "close"):
            self.assertEqual(events.count(event), 1, event)
        self.assertEqual(result.events[0]["name"], "IntelGtBringup")
        self.assertEqual(events[-1], "close")
        self.assertIn("no hardware execution", result.process.stderr)
        self.assertEqual(len(result.calls), 48)
        self.assertGreater(len(result.calls), 29)
        self.assertLessEqual(len(result.calls), 128)
        self.assertEqual([call["n"] for call in result.calls], list(range(1, 49)))
        self.assertEqual([call["selector"] for call in result.calls], [0, 1] * 24)
        geometries = collections.Counter()
        for call in result.calls:
            w, h, pitch = (call[field] for field in ("width", "height", "pitch"))
            self.assertTrue(1 <= w <= 1024 and 1 <= h <= 1024)
            self.assertTrue(w * 4 <= pitch <= 4096 and pitch % 4 == 0)
            self.assertEqual(call["bytes"], (h - 1) * pitch + w * 4)
            self.assertLessEqual(call["bytes"], CAPACITY)
            self.assertEqual(call["input_size"], CAPACITY + 16 if call["selector"] == 0 else 20)
            self.assertEqual(call["output_capacity"], CAPACITY)
            geometries[w, h, pitch] += 1
        self.assertEqual(len(geometries), 8)
        self.assertEqual(set(geometries.values()), {6})
        self.assertTrue(any(w * 4 == p and h > 1 and p * h < 4096 for w, h, p in geometries))
        self.assertTrue(any(w * 4 < p and (h - 1) * p > 4096 for w, h, p in geometries))
        self.assertTrue(any(call["bytes"] == CAPACITY for call in result.calls))
        self.assertTrue(any(w * 4 < p == 4096 for w, h, p in geometries))
        self.assertEqual(max(w for w, h, p in geometries), 1024)
        self.assertEqual(max(h for w, h, p in geometries), 1024)
        self.assertEqual(result.process.stdout.count("SELF-TEST PASS case="), 8)

    def test_wire_patterns_are_reproducible_nontrivial_and_change_between_iterations(self):
        first = self.run_client(capture=True)
        second = self.run_client(capture=True)
        self.assert_success(first)
        self.assert_success(second)
        self.assertEqual(first.captured, second.captured)
        copies = [payload for selector, payload in first.captured if selector == 0]
        fills = [payload for selector, payload in first.captured if selector == 1]
        self.assertEqual(len(copies), 24)
        self.assertEqual([struct.unpack_from("<I", payload, 16)[0] for payload in fills],
                         [0x01234567, 0x89ABCDEF, 0xFEDCBA98] * 8)
        # Fixed byte-order/coordinate anchors for pattern v1, not a second copy
        # of the production hash algorithm as an expected-value generator.
        self.assertEqual([payload[16:20].hex() for payload in copies[:3]],
                         ["c2e6ea87", "ff19e885", "c816efc0"])
        tight = copies[3][16:]
        for offset, golden in ((0, "3f05f770"), (4, "b741b7c5"),
                               (52, "5cd191b8"), (360, "2e9ebea6")):
            self.assertEqual(tight[offset:offset + 4].hex(), golden)
        seen = collections.defaultdict(set)
        for payload in copies:
            w, h, pitch, used = struct.unpack_from("<4I", payload)
            pixels = payload[16:]
            rows = [pixels[y * pitch:y * pitch + w * 4] for y in range(h)]
            self.assertEqual(len(set(rows)), h, "COPY must distinguish every row")
            for row in rows:
                self.assertEqual(len({row[x:x + 4] for x in range(0, len(row), 4)}), w)
            for y in range(h):
                self.assertEqual(pixels[y * pitch + w * 4:(y + 1) * pitch], b"\xa5" * (pitch - w * 4))
            self.assertEqual(pixels[used:], b"\xa5" * (CAPACITY - used))
            seen[w, h, pitch].add(payload)
        self.assertEqual({len(patterns) for patterns in seen.values()}, {3})

    def test_missing_backend_fails_without_submitting_or_falling_back(self):
        result = self.run_client(fault="missing")
        self.assertEqual(result.process.returncode, 1)
        self.assertIn("IntelGtBringup is not registered; no CPU fallback", result.process.stderr)
        self.assertIn("SELF-TEST FAIL cases=0/8 operations=0/48", result.process.stderr)
        self.assertEqual([event["event"] for event in result.events], ["match", "lookup"])

    def test_failed_open_releases_the_service_and_does_not_submit(self):
        result = self.run_client(fault="open-failed")
        self.assertEqual(result.process.returncode, 1)
        self.assertIn("IOServiceOpen: 0x5", result.process.stderr)
        self.assertIn("operations=0/48", result.process.stderr)
        self.assertEqual([event["event"] for event in result.events], ["match", "lookup", "open", "release"])

    def test_copy_and_fill_transport_errors_fail(self):
        for at in (1, 2):
            with self.subTest(at=at):
                result = self.run_client(fault="call-failed", at=at)
                self.assert_failed_at(result, at)
                self.assertIn("transport=0x5", result.process.stderr)

    def test_copy_and_fill_reject_short_and_oversized_replies(self):
        for at in (1, 2):
            for fault, size in (("short-reply", 65535), ("long-reply", 65537)):
                with self.subTest(at=at, fault=fault):
                    result = self.run_client(fault=fault, at=at)
                    self.assert_failed_at(result, at)
                    self.assertIn(f"response-bytes={size} expected=65536", result.process.stderr)

    def test_every_geometry_and_both_selectors_reject_first_and_last_pixel_corruption(self):
        for call in self.first_geometry_calls():
            for offset in (0, call["bytes"] - 1):
                with self.subTest(at=call["n"], offset=offset):
                    result = self.run_client(fault="corrupt", at=call["n"], offset=offset)
                    self.assert_failed_at(result, call["n"])
                    self.assertIn(f"pixel offset={offset}", result.process.stderr)

    def test_every_row_of_multi_band_copy_and_fill_is_compared(self):
        calls = [call for call in self.first_geometry_calls()
                 if call["height"] == 97 and call["pitch"] > call["width"] * 4]
        self.assertEqual(len(calls), 2)
        for call in calls:
            for row in range(call["height"]):
                offset = row * call["pitch"] + ((row * 17) % call["width"]) * 4 + row % 4
                with self.subTest(at=call["n"], row=row):
                    result = self.run_client(fault="corrupt", at=call["n"], offset=offset)
                    self.assert_failed_at(result, call["n"])
                    self.assertIn(f"pixel offset={offset} row={row}", result.process.stderr)

    def test_row_padding_including_band_boundaries_and_last_row_must_be_zero(self):
        padded = [call for call in self.first_geometry_calls() if call["pitch"] > call["width"] * 4]
        self.assertEqual(len(padded), 6)
        for call in padded:
            rows = (range(call["height"]) if call["height"] == 9 else
                    (0, 20, 21, 41, 42, 95, 96) if call["height"] == 97 else (0, 7, 15))
            for row in rows:
                for column in (call["width"] * 4, call["pitch"] - 1):
                    offset = row * call["pitch"] + column
                    with self.subTest(at=call["n"], offset=offset):
                        result = self.run_client(fault="corrupt", at=call["n"], offset=offset)
                        self.assert_failed_at(result, call["n"])
                        self.assertIn(f"padding offset={offset}", result.process.stderr)

    def test_unused_response_tail_must_be_zero_for_both_selectors(self):
        for call in self.first_geometry_calls():
            if call["bytes"] == CAPACITY:
                continue
            for offset in (call["bytes"], CAPACITY - 1):
                with self.subTest(at=call["n"], offset=offset):
                    result = self.run_client(fault="corrupt", at=call["n"], offset=offset)
                    self.assert_failed_at(result, call["n"])
                    self.assertIn(f"padding offset={offset}", result.process.stderr)

    def test_copying_source_padding_cannot_pass(self):
        for at in (1, 13):
            with self.subTest(at=at):
                result = self.run_client(fault="copy-padding", at=at)
                self.assert_failed_at(result, at)
                self.assertIn("padding", result.process.stderr)
                self.assertIn("expected=0x00 got=0xa5", result.process.stderr)

    def test_untouched_and_pixel_only_replies_cannot_reuse_initialized_output(self):
        for at in (1, 2, 33, 34):
            for fault in ("untouched", "leave-padding"):
                with self.subTest(at=at, fault=fault):
                    result = self.run_client(fault=fault, at=at)
                    self.assert_failed_at(result, at)
                    self.assertIn("got=0xcc", result.process.stderr)

    def test_stale_copy_and_fill_replies_after_many_requests_fail(self):
        # 33/34 repeat the geometry of 31/32 but use new patterns/colors, after
        # enough calls to exceed a 4 KiB command ring even with one band each.
        for at in (33, 34):
            with self.subTest(at=at):
                result = self.run_client(fault="stale", at=at)
                self.assert_failed_at(result, at)
                self.assertIn("case=pitch-4096 iteration=2", result.process.stderr)
                self.assertIn("pixel", result.process.stderr)

    def test_late_transport_failure_stops_the_sequence(self):
        result = self.run_client(fault="call-failed", at=47)
        self.assert_failed_at(result, 47)
        self.assertIn("case=tall-1024 iteration=3 op=COPY", result.process.stderr)

    def test_failed_close_does_not_report_success(self):
        result = self.run_client(fault="close-failed")
        self.assertEqual(result.process.returncode, 1)
        self.assertEqual(len(result.calls), 48)
        self.assertIn("SELF-TEST FAIL IOServiceClose: 0x5", result.process.stderr)
        self.assertIn("SELF-TEST FAIL cases=8/8 operations=48/48", result.process.stderr)
        self.assertNotIn("SELF-TEST PASS cases=", result.process.stdout)

    def test_self_test_has_no_unbounded_iteration_argument(self):
        result = self.run_client(("--self-test", "999999999"))
        self.assertEqual(result.process.returncode, 2)
        self.assertIn("iggt-blit --self-test", result.process.stderr)
        self.assertEqual(result.events, [])

    def test_existing_copy_writes_pixels_and_zero_gaps_with_pitch_up_to_4096(self):
        source = self.directory / "input.bgra"
        output = self.directory / "output.bgra"
        for w, h, pitch in ((13, 7, 52), (17, 4, 4096), (1024, 16, 4096)):
            with self.subTest(width=w, height=h, pitch=pitch):
                used = (h - 1) * pitch + w * 4
                data = bytes((index * 37 + index // 13 + 71) % 256 for index in range(used))
                source.write_bytes(data)
                result = self.run_client((source, output, w, h, pitch))
                self.assertEqual(result.process.returncode, 0, result.process.stderr)
                expected = bytearray(used)
                for row in range(h):
                    expected[row * pitch:row * pitch + w * 4] = data[row * pitch:row * pitch + w * 4]
                self.assertEqual(output.read_bytes(), expected)
                self.assertEqual(len(result.calls), 1)

    def test_existing_fill_accepts_4096_pitch_and_the_full_64k_surface(self):
        output = self.directory / "output.bgra"
        for w, h, pitch in ((17, 4, 4096), (1024, 16, 4096)):
            with self.subTest(width=w, height=h):
                result = self.run_client(("--fill", output, w, h, pitch, "0x89abcdef"))
                self.assertEqual(result.process.returncode, 0, result.process.stderr)
                expected = bytearray((h - 1) * pitch + w * 4)
                for row in range(h):
                    expected[row * pitch:row * pitch + w * 4] = bytes.fromhex("efcdab89") * w
                self.assertEqual(output.read_bytes(), expected)
                self.assertEqual(len(result.calls), 1)

    def test_copy_and_fill_keep_dimension_pitch_and_byte_limits(self):
        source = self.directory / "input.bgra"
        output = self.directory / "output.bgra"
        source.write_bytes(b"\x5a" * CAPACITY)
        invalid = ((0, 1, 4), (1, 0, 4), (1025, 1, 4096), (1, 1025, 4),
                   (1, 1, 0), (1, 1, 4100), (1, 2, 6), (17, 1, 64),
                   (1024, 17, 4096), (1, 1, "4294967296"))
        for w, h, pitch in invalid:
            for fill in (False, True):
                with self.subTest(width=w, height=h, pitch=pitch, fill=fill):
                    args = (("--fill", output, w, h, pitch, "0x89abcdef") if fill else
                            (source, output, w, h, pitch))
                    result = self.run_client(args)
                    self.assertEqual(result.process.returncode, 2, result.process.stderr)
                    self.assertEqual(result.events, [])
                    self.assertFalse(output.exists())

    def test_existing_modes_do_not_write_output_after_transport_or_length_failure(self):
        source = self.directory / "input.bgra"
        output = self.directory / "output.bgra"
        source.write_bytes(b"\x5a" * 4)
        for fill in (False, True):
            for fault in ("missing", "open-failed", "call-failed", "short-reply", "long-reply"):
                with self.subTest(fill=fill, fault=fault):
                    output.write_bytes(b"keep existing output")
                    args = (("--fill", output, 1, 1, 4096, "0x89abcdef") if fill else
                            (source, output, 1, 1, 4096))
                    result = self.run_client(args, fault=fault)
                    self.assertEqual(result.process.returncode, 1, result.process.stderr)
                    self.assertEqual(output.read_bytes(), b"keep existing output")

    def test_short_copy_input_still_fails_before_open(self):
        source = self.directory / "input.bgra"
        output = self.directory / "output.bgra"
        source.write_bytes(b"\x01\x02\x03")
        result = self.run_client((source, output, 1, 1, 4096))
        self.assertEqual(result.process.returncode, 1)
        self.assertIn("Input surface is too short", result.process.stderr)
        self.assertEqual(result.events, [])
        self.assertFalse(output.exists())

    def scanout_mode_args(self):
        source = self.directory / "upload input.bgra"
        source.write_bytes(bytes.fromhex("123456ff"))
        return (("--scanout-copy", source, 5, 7, 1, 1, 4096),
                ("--scanout-demo", 5, 7))

    def assert_scanout_success(self, result):
        self.assertEqual(result.process.returncode, 0, result.process.stdout + result.process.stderr)
        self.assertEqual(len(result.calls), 1)
        call = result.calls[0]
        self.assertEqual(call["selector"], 7)
        self.assertEqual(call["input_size"], 65564)
        self.assertEqual(call["output_capacity"], 8)
        self.assertEqual(call["reserved"], 0)
        self.assertEqual([event["event"] for event in result.events],
                         ["match", "lookup", "open", "release", "call", "close"])
        self.assertIn(f"GPU scanout upload completed: {call['width']}x{call['height']} "
                      f"at ({call['x']},{call['y']}), pitch={call['pitch']} bytes={call['bytes']}",
                      result.process.stdout)
        self.assertIn("displayed pixels not independently verified", result.process.stdout)

    def assert_scanout_failure(self, result):
        self.assertEqual(result.process.returncode, 1, result.process.stdout + result.process.stderr)
        self.assertEqual(result.process.stdout, "", "no success before response and close checks")
        self.assertEqual(len(result.calls), 1)
        self.assertEqual(result.calls[0]["selector"], 7)
        self.assertEqual([event["event"] for event in result.events],
                         ["match", "lookup", "open", "release", "call", "close"])
        self.assertIn("Earlier upload bands may already have updated the rectangle", result.process.stderr)

    def test_scanout_copy_sends_exact_input_extent_zero_reserved_and_zero_tail(self):
        source = self.directory / "upload input.bgra"
        for w, h, pitch in ((1, 1, 4096), (3, 2, 12), (17, 9, 96),
                            (37, 97, 192), (1024, 16, 4096), (1, 1024, 4)):
            with self.subTest(width=w, height=h, pitch=pitch):
                used = (h - 1) * pitch + w * 4
                pixels = bytes((index * 19 + index // 7 + 53) % 256 for index in range(used))
                original = pixels + b"unused input trailer"
                source.write_bytes(original)
                result = self.run_client(("--scanout-copy", source, 27, 41, w, h, pitch), capture=True)
                self.assert_scanout_success(result)
                self.assertEqual(len(result.captured), 1)
                selector, request = result.captured[0]
                self.assertEqual(selector, 7)
                self.assertEqual(len(request), 65564)
                self.assertEqual(struct.unpack_from("<7I", request), (27, 41, w, h, pitch, used, 0))
                self.assertEqual(request[28:28 + used], pixels)
                self.assertEqual(request[28 + used:], b"\0" * (CAPACITY - used))
                self.assertEqual(source.read_bytes(), original)
                self.assertEqual(list(self.directory.iterdir()), [source], "upload creates no output file")

    def test_scanout_modes_reject_bad_unsigned_coordinates_before_open(self):
        invalid = ("", "-1", " -1", "+1", " 1", "1 ", "0x10", "1.5", "1junk",
                   "4294967296", "18446744073709551616", "-4294967295")
        for args in self.scanout_mode_args():
            indices = (2, 3) if args[0] == "--scanout-copy" else (1, 2)
            for index in indices:
                for value in invalid:
                    with self.subTest(mode=args[0], index=index, value=value):
                        bad = list(args)
                        bad[index] = value
                        result = self.run_client(bad)
                        self.assertEqual(result.process.returncode, 2, result.process.stderr)
                        self.assertIn("unsigned decimal integers", result.process.stderr)
                        self.assertEqual(result.process.stdout, "")
                        self.assertEqual(result.events, [])

    def test_scanout_modes_reject_coordinate_extent_overflow_before_input_or_backend(self):
        missing = self.directory / "does not exist.bgra"
        maximum = 0xFFFFFFFF
        cases = (("--scanout-copy", missing, maximum, 0, 1, 1, 4),
                 ("--scanout-copy", missing, 0, maximum, 1, 1, 4),
                 ("--scanout-copy", missing, maximum - 1023, 0, 1024, 1, 4096),
                 ("--scanout-copy", missing, 0, maximum - 1023, 1, 1024, 4),
                 ("--scanout-demo", maximum - 127, 0),
                 ("--scanout-demo", 0, maximum - 127))
        for args in cases:
            with self.subTest(args=args):
                result = self.run_client(args)
                self.assertEqual(result.process.returncode, 2, result.process.stderr)
                self.assertIn("coordinate overflow", result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual(result.events, [])

    def test_scanout_modes_accept_zero_and_nonoverflowing_32bit_coordinate_boundaries(self):
        # This checks wire validation only. Real plane bounds are the backend's
        # decision; the fake has no display and does not pretend to check them.
        for args in self.scanout_mode_args():
            index, extent = (2, 1) if args[0] == "--scanout-copy" else (1, 128)
            for coordinate in (0, 0xFFFFFFFF - extent):
                with self.subTest(mode=args[0], coordinate=coordinate):
                    valid = list(args)
                    valid[index:index + 2] = [coordinate, coordinate]
                    result = self.run_client(valid)
                    self.assert_scanout_success(result)
                    self.assertEqual((result.calls[0]["x"], result.calls[0]["y"]), (coordinate, coordinate))

    def test_scanout_copy_rejects_dimensions_pitch_alignment_and_extent_limits(self):
        source = self.directory / "input.bgra"
        source.write_bytes(b"\x5a" * CAPACITY)
        invalid = ((0, 1, 4), (1, 0, 4), (1025, 1, 4096), (1, 1025, 4),
                   (1, 1, 0), (1, 1, 4100), (1, 1, 3), (1, 2, 6), (17, 1, 64),
                   (1024, 17, 4096), (1, 17, 4096), (-1, 1, 4), (1, -1, 4),
                   (1, 1, -4), ("-4294967295", 1, 4), ("0x10", 1, 64),
                   (1, 1, "4294967296"), (1, 1, "4junk"))
        for w, h, pitch in invalid:
            with self.subTest(width=w, height=h, pitch=pitch):
                result = self.run_client(("--scanout-copy", source, 0, 0, w, h, pitch))
                self.assertEqual(result.process.returncode, 2, result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual(result.events, [])

    def test_scanout_copy_short_file_fails_before_open_even_with_missing_backend(self):
        source = self.directory / "short.bgra"
        for w, h, pitch in ((1, 1, 4096), (3, 2, 16), (1024, 16, 4096)):
            used = (h - 1) * pitch + w * 4
            for size in (0, used - 1):
                with self.subTest(width=w, height=h, size=size):
                    source.write_bytes(b"\x5a" * size)
                    result = self.run_client(("--scanout-copy", source, 0, 0, w, h, pitch), fault="missing")
                    self.assertEqual(result.process.returncode, 1)
                    self.assertIn(f"Input surface is too short: read {size}, need {used} bytes", result.process.stderr)
                    self.assertEqual(result.process.stdout, "")
                    self.assertEqual(result.events, [])

    def test_scanout_copy_missing_or_unreadable_input_fails_before_open(self):
        directory = self.directory / "directory.bgra"
        directory.mkdir()
        for source in (self.directory / "missing.bgra", directory):
            with self.subTest(source=source):
                result = self.run_client(("--scanout-copy", source, 0, 0, 1, 1, 4))
                self.assertEqual(result.process.returncode, 1)
                self.assertIn("scanout input", result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual(result.events, [])

    def test_scanout_demo_is_a_deterministic_bounded_bgra_color_checker(self):
        results = [self.run_client(("--scanout-demo", x, y), capture=True)
                   for x, y in ((11, 17), (11, 17), (23, 29))]
        for result in results:
            self.assert_scanout_success(result)
            self.assertEqual(len(result.captured), 1)
            request = result.captured[0][1]
            call = result.calls[0]
            self.assertEqual(struct.unpack_from("<7I", request),
                             (call["x"], call["y"], 128, 128, 512, CAPACITY, 0))
        self.assertEqual(results[0].captured, results[1].captured)
        image = results[0].captured[0][1][28:]
        self.assertEqual(image, results[2].captured[0][1][28:], "position must not change the image")
        self.assertEqual(len(image), CAPACITY)
        self.assertEqual(hashlib.sha256(image).hexdigest(),
                         "01c2ea58ce35263ecc1dc071949f5db01170cdc7daa25dbda36f899f17122f33")
        self.assertEqual(set(image[3::4]), {255})
        samples = {(0, 0): "ffffffff", (127, 127): "ffffffff", (0, 64): "ffffffff",
                   (1, 1): "4040ffff", (16, 1): "202020ff", (32, 1): "4040ffff",
                   (64, 1): "40ff40ff", (80, 1): "202020ff", (1, 64): "ff4040ff",
                   (16, 64): "202020ff", (64, 64): "40ffffff", (126, 126): "40ffffff"}
        for (x, y), golden in samples.items():
            self.assertEqual(image[y * 512 + x * 4:y * 512 + x * 4 + 4].hex(), golden)
        self.assertEqual(list(self.directory.iterdir()), [], "demo needs no files")

    def test_scanout_demo_and_file_mode_send_identical_upload_requests(self):
        demo = self.run_client(("--scanout-demo", 13, 19), capture=True)
        self.assert_scanout_success(demo)
        source = self.directory / "demo.bgra"
        source.write_bytes(demo.captured[0][1][28:])
        copied = self.run_client(("--scanout-copy", source, 13, 19, 128, 128, 512), capture=True)
        self.assert_scanout_success(copied)
        self.assertEqual(copied.captured, demo.captured)

    def test_scanout_modes_fail_clearly_without_a_backend(self):
        for args in self.scanout_mode_args():
            with self.subTest(mode=args[0]):
                result = self.run_client(args, fault="missing")
                self.assertEqual(result.process.returncode, 1)
                self.assertIn("IntelGtBringup is not registered; no CPU fallback", result.process.stderr)
                self.assertIn("iggt-bringup=4", result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual([event["event"] for event in result.events], ["match", "lookup"])

    def test_scanout_modes_fail_open_without_submitting_and_release_service(self):
        for args in self.scanout_mode_args():
            with self.subTest(mode=args[0]):
                result = self.run_client(args, fault="open-failed")
                self.assertEqual(result.process.returncode, 1)
                self.assertIn("IOServiceOpen: 0x5", result.process.stderr)
                self.assertIn("iggt-bringup=4", result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual([event["event"] for event in result.events], ["match", "lookup", "open", "release"])

    def test_scanout_modes_report_transport_and_incompatible_plane_errors(self):
        for args in self.scanout_mode_args():
            for fault in ("call-failed", "not-ready", "bad-argument"):
                with self.subTest(mode=args[0], fault=fault):
                    result = self.run_client(args, fault=fault)
                    self.assert_scanout_failure(result)
                    self.assertIn("scanout upload failed:", result.process.stderr)
                    if fault == "not-ready":
                        self.assertIn("iggt-bringup=4", result.process.stderr)
                        self.assertIn("current linear BGRX8888 plane/mapping", result.process.stderr)
                    if fault == "bad-argument":
                        self.assertIn("incompatible plane/input", result.process.stderr)
                        self.assertIn("linear BGRX8888 plane", result.process.stderr)

    def test_scanout_modes_require_exact_response_size(self):
        for args in self.scanout_mode_args():
            for fault, size in (("short-reply", 7), ("long-reply", 9)):
                with self.subTest(mode=args[0], fault=fault):
                    result = self.run_client(args, fault=fault)
                    self.assert_scanout_failure(result)
                    self.assertIn(f"response-bytes={size} expected=8", result.process.stderr)

    def test_scanout_modes_require_completed_one_and_reserved_zero_in_a_full_reply(self):
        faults = (("zero-completed", "completed=0"), ("bad-completed", "completed=2"),
                  ("bad-reserved", "reserved=0x1"), ("completion-only", "reserved=0xffffffff"),
                  ("untouched", "completed=0"))
        for args in self.scanout_mode_args():
            for fault, diagnostic in faults:
                with self.subTest(mode=args[0], fault=fault):
                    result = self.run_client(args, fault=fault)
                    self.assert_scanout_failure(result)
                    self.assertIn(diagnostic, result.process.stderr)

    def test_scanout_modes_fail_close_without_printing_early_success(self):
        for args in self.scanout_mode_args():
            with self.subTest(mode=args[0]):
                result = self.run_client(args, fault="close-failed")
                self.assert_scanout_failure(result)
                self.assertIn("scanout upload IOServiceClose failed: 0x5", result.process.stderr)

    def test_scanout_modes_reject_wrong_arity_instead_of_falling_back_to_file_copy(self):
        cases = (("--scanout-copy",), ("--scanout-copy", "input.bgra", 1, 1, 4),
                 ("--scanout-copy", "input.bgra", 1, 1, 4, 4),
                 ("--scanout-copy", "input.bgra", 1, 1, 4, 4, 16, "extra"),
                 ("--scanout-demo",), ("--scanout-demo", 1),
                 ("--scanout-demo", 1, 2, 3), ("--scanout-demo", 1, 1, 4, 4))
        for args in cases:
            with self.subTest(args=args):
                result = self.run_client(args)
                self.assertEqual(result.process.returncode, 2)
                self.assertIn("iggt-blit --scanout-copy input.bgra x y width height pitch", result.process.stderr)
                self.assertIn("iggt-blit --scanout-demo x y", result.process.stderr)
                self.assertEqual(result.process.stdout, "")
                self.assertEqual(result.events, [])

    def test_scoped_surface_session_uses_one_connection_and_closes_live_source(self):
        result = self.run_client(("--surface-session",), capture=True)
        self.assertEqual(result.process.returncode, 0, result.process.stderr)
        self.assertIn("SURFACE SESSION PASS", result.process.stdout)
        self.assertIn("pixels not read back", result.process.stdout)
        self.assertEqual([call["selector"] for call in result.calls], [2, 2, 4, 5, 3])
        opened = [event for event in result.events if event["event"] == "open"]
        closed = [event for event in result.events if event["event"] == "close"]
        self.assertEqual(len(opened), 1)
        self.assertEqual(opened[0]["type"], 1)
        self.assertEqual(len(closed), 1)
        self.assertEqual(closed[0]["remaining"], 1)
        requests = [payload for _, payload in result.captured]
        self.assertEqual(struct.unpack("<4I", requests[0]), (16, 16, 64, 0))
        self.assertEqual(requests[0], requests[1])
        source, color, reserved = struct.unpack("<QII", requests[2])
        copy_source, destination = struct.unpack("<QQ", requests[3])
        self.assertNotEqual(source, destination)
        self.assertEqual(source, copy_source)
        self.assertEqual((color, reserved), (0xff3179c5, 0))
        self.assertEqual(struct.unpack("<Q", requests[4]), (destination,))

    def test_scoped_session_stops_on_each_call_error_and_closes(self):
        for call in range(1, 6):
            with self.subTest(call=call):
                result = self.run_client(("--surface-session",), fault="call-failed", at=call)
                self.assertEqual(result.process.returncode, 1)
                self.assertEqual(len(result.calls), call)
                self.assertEqual(result.events[-1]["event"], "close")
                self.assertNotIn("SURFACE SESSION PASS", result.process.stdout)
                self.assertIn("SURFACE SESSION FAIL", result.process.stderr)

    def test_scoped_session_checks_all_reply_sizes_and_untouched_outputs(self):
        for call in range(1, 6):
            for fault in ("short-reply", "long-reply", "untouched"):
                with self.subTest(call=call, fault=fault):
                    result = self.run_client(("--surface-session",), fault=fault, at=call)
                    self.assertEqual(result.process.returncode, 1)
                    self.assertEqual(len(result.calls), call)
                    self.assertEqual(result.events[-1]["event"], "close")

    def test_scoped_session_checks_handles_and_completion_fields(self):
        cases = [(1, "zero-handle"), (2, "zero-handle"), (2, "duplicate-handle")]
        cases += [(call, fault) for call in (3, 4, 5)
                  for fault in ("zero-completed", "bad-completed", "bad-reserved", "completion-only")]
        for call, fault in cases:
            with self.subTest(call=call, fault=fault):
                result = self.run_client(("--surface-session",), fault=fault, at=call)
                self.assertEqual(result.process.returncode, 1)
                self.assertEqual(len(result.calls), call)
                self.assertEqual(result.events[-1]["event"], "close")

    def test_scoped_session_close_error_prevents_success(self):
        result = self.run_client(("--surface-session",), fault="close-failed")
        self.assertEqual(result.process.returncode, 1)
        self.assertEqual(len(result.calls), 5)
        self.assertIn("close=0x5", result.process.stderr)
        self.assertNotIn("SURFACE SESSION PASS", result.process.stdout)

    def test_scoped_session_does_not_retry_as_legacy_when_unavailable(self):
        for fault in ("missing", "open-failed"):
            result = self.run_client(("--surface-session",), fault=fault)
            self.assertEqual(result.process.returncode, 1)
            self.assertEqual(result.calls, [])
            opened = [event for event in result.events if event["event"] == "open"]
            self.assertLessEqual(len(opened), 1)
            if opened:
                self.assertEqual(opened[0]["type"], 1)

    def test_legacy_surface_commands_keep_connection_type_zero(self):
        commands = [("--surface-alloc", 16, 16, 64), ("--surface-fill", 257, "0xff123456"),
                    ("--surface-copy", 257, 258), ("--surface-free", 257)]
        for args in commands:
            with self.subTest(args=args):
                result = self.run_client(args)
                self.assertEqual(result.process.returncode, 0, result.process.stderr)
                opened = [event for event in result.events if event["event"] == "open"]
                self.assertEqual([event["type"] for event in opened], [0])
                self.assertEqual(len(result.calls), 1)
                if args[0] == "--surface-alloc":
                    self.assertEqual(result.events[-1]["remaining"], 1)

    def test_scoped_session_rejects_extra_arguments_without_opening(self):
        result = self.run_client(("--surface-session", "extra"))
        self.assertEqual(result.process.returncode, 2)
        self.assertEqual(result.events, [])


if __name__ == "__main__":
    unittest.main()
