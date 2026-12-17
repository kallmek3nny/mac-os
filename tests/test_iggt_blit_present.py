"""Execute iggt-blit's present-path commands against the test-only transport.

``--scanout-scroll`` and ``--backbuffer-demo`` (selectors 8-11) are driven the
same way ``test_iggt_blit.py`` drives the older modes: the native client source
is compiled unchanged against ``tests/fixtures/iggt_blit`` and run as a process.
The fixture models the ABI contract (a fake scanout plane and a fake shadow back
buffer in CPU memory) and dumps the final plane; this module rebuilds the
expected picture independently, in Python, and compares bytes.

These are host client/ABI checks. They are not evidence of GPU execution, and
they say nothing about what Tiger Lake does with an overlapping blit.

Run: python -m unittest discover -s tests -p test_iggt_blit_present.py -v
"""
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
FIXTURE = ROOT / "tests/fixtures/iggt_blit"

SCROLL, OPEN, FLUSH, CLOSE = 8, 9, 10, 11


def initial_plane(width, height, pitch):
    del width
    return bytearray((i * 7 + 3) & 0xFF for i in range(height * pitch))


def background(x, y, width, height):
    red = x * 255 // (width - 1) if width > 1 else 0
    green = y * 255 // (height - 1) if height > 1 else 0
    return 0xFF000000 | (red << 16) | (green << 8) | 0x40


def bounce(step, span):
    if not span:
        return 0
    phase = step % (2 * span)
    return phase if phase <= span else 2 * span - phase


def put(image, pitch, x, y, value):
    struct.pack_into("<I", image, y * pitch + x * 4, value & 0xFFFFFFFF)


def demo_model(width, height, pitch, frames):
    """(expected plane bytes, expected flush rectangles) for the demo."""
    back = bytearray((height * pitch + 4095) // 4096 * 4096)
    plane = initial_plane(width, height, pitch)
    flushes = []

    def flush(x, y, w, h):
        for row in range(y, y + h):
            start = row * pitch + x * 4
            plane[start:start + w * 4] = back[start:start + w * 4]
        flushes.append((x, y, w, h))

    for y in range(height):
        for x in range(width):
            put(back, pitch, x, y, background(x, y, width, height))
    flush(0, 0, width, height)
    box = max(min(width, height) // 4, 1)
    span_x, span_y = width - box, height - box
    old = None
    for frame in range(frames):
        box_x, box_y = bounce(frame * 7, span_x), bounce(frame * 5, span_y)
        if old is not None:
            for y in range(old[1], old[1] + box):
                for x in range(old[0], old[0] + box):
                    put(back, pitch, x, y, background(x, y, width, height))
        color = (0xFF000000 | (((frame * 37) & 0xFF) << 16) | 0x00FF00 |
                 ((255 - frame * 11) & 0xFF))
        for y in range(box_y, box_y + box):
            for x in range(box_x, box_x + box):
                edge = x in (box_x, box_x + box - 1) or y in (box_y, box_y + box - 1)
                put(back, pitch, x, y, 0xFFFFFFFF if edge else color)
        if old is not None and old != (box_x, box_y):
            flush(old[0], old[1], box, box)
        flush(box_x, box_y, box, box)
        old = (box_x, box_y)
    return bytes(plane), flushes


def scroll_model(width, height, pitch, sx, sy, dx, dy, w, h):
    plane = initial_plane(width, height, pitch)
    rows = [bytes(plane[(sy + r) * pitch + sx * 4:(sy + r) * pitch + (sx + w) * 4])
            for r in range(h)]
    for r in range(h):
        start = (dy + r) * pitch + dx * 4
        plane[start:start + w * 4] = rows[r]
    return bytes(plane)


class PresentClientTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = (os.environ.get("CXX") or shutil.which("g++") or
                    shutil.which("clang++") or shutil.which("c++"))
        if not compiler:
            raise unittest.SkipTest("iggt-blit host tests need a GCC/Clang C++ compiler (CXX)")
        cls.temporary = tempfile.TemporaryDirectory(prefix="iggt-present-host-")
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.work = Path(cls.temporary.name)
        cls.executable = cls.work / ("iggt-blit.exe" if os.name == "nt" else "iggt-blit")
        cls.environment = dict(os.environ)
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

    def run_client(self, args, *, plane=None, fault=None, at=1):
        directory = Path(tempfile.mkdtemp(prefix="run-", dir=self.work))
        trace, dump = directory / "trace.jsonl", directory / "scanout.bin"
        environment = dict(self.environment)
        environment["IGGT_BLIT_FAKE_TRACE"] = str(trace)
        environment["IGGT_BLIT_FAKE_SCANOUT_DUMP"] = str(dump)
        environment.pop("IGGT_BLIT_FAKE_FAULT", None)
        if plane:
            environment["IGGT_BLIT_FAKE_PLANE"] = "%dx%dx%d" % plane
        if fault:
            environment["IGGT_BLIT_FAKE_FAULT"] = fault
            environment["IGGT_BLIT_FAKE_AT"] = str(at)
        process = subprocess.run([str(self.executable), *map(str, args)], cwd=directory,
                                 env=environment, capture_output=True, text=True, timeout=120)
        events = []
        if trace.exists():
            events = [json.loads(line) for line in trace.read_text().splitlines() if line]
        scanout = dump.read_bytes() if dump.exists() else None
        return process, events, scanout

    @staticmethod
    def selectors(events):
        return [e["selector"] for e in events if e["event"] == "call"]

    @staticmethod
    def names(events):
        return [e["event"] for e in events]

    # -- back-buffer demo ----------------------------------------------------

    def check_demo(self, plane, frames):
        process, events, scanout = self.run_client(["--backbuffer-demo", frames], plane=plane)
        self.assertEqual(process.returncode, 0, process.stderr)
        expected, flushes = demo_model(*plane, frames)
        self.assertEqual(scanout, expected, "final plane differs from the independent model")
        traced = [(e["x"], e["y"], e["width"], e["height"])
                  for e in events if e["event"] == "flush"]
        self.assertEqual(traced, flushes)
        calls = self.selectors(events)
        self.assertEqual(calls, [OPEN] + [FLUSH] * len(flushes) + [CLOSE])
        names = self.names(events)
        # One connection; map after open, unmap before the buffer is closed.
        self.assertEqual(names.count("open"), 1)
        self.assertEqual(names.count("map"), 1)
        self.assertEqual(names.count("unmap"), 1)
        self.assertLess(names.index("map"), names.index("flush"))
        self.assertLess(names.index("unmap"), names.index("backbuffer-close"))
        state = [e for e in events if e["event"] == "present-state"][-1]
        self.assertEqual((state["back_open"], state["back_mapped"]), (0, 0))
        self.assertIn("%d frame(s), %d GPU flush(es)" % (frames, len(flushes)), process.stdout)
        self.assertIn("not independently verified", process.stdout)
        return flushes

    def test_demo_on_a_padded_pitch_plane_matches_the_model(self):
        flushes = self.check_demo((64, 48, 272), 9)
        self.assertEqual(flushes[0], (0, 0, 64, 48))
        # The first frame has nothing to erase; every later one flushes the
        # vacated rectangle and the new one.
        self.assertEqual(len(flushes), 1 + 1 + 2 * 8)

    def test_demo_never_writes_row_padding(self):
        process, _, scanout = self.run_client(["--backbuffer-demo", 3], plane=(64, 48, 272))
        self.assertEqual(process.returncode, 0, process.stderr)
        untouched = initial_plane(64, 48, 272)
        for row in range(48):
            start = row * 272 + 64 * 4
            self.assertEqual(scanout[start:(row + 1) * 272],
                             bytes(untouched[start:(row + 1) * 272]), "row %d padding" % row)

    def test_demo_on_a_one_pixel_plane_flushes_once_per_frame(self):
        flushes = self.check_demo((1, 1, 4), 4)
        self.assertEqual(flushes, [(0, 0, 1, 1)] * 5)

    def test_demo_on_a_tall_narrow_plane(self):
        self.check_demo((8, 200, 32), 40)

    def test_demo_on_a_wide_plane_with_many_frames_bounces_off_both_edges(self):
        flushes = self.check_demo((200, 40, 800), 120)
        xs = [f[0] for f in flushes[1:]]
        # The box is 10 wide and moves 7 pixels a frame over a 190-pixel span:
        # it reaches within one step of the right edge, never past it, and
        # comes back to the left edge.
        self.assertEqual(min(xs), 0)
        self.assertLessEqual(max(xs), 200 - 10)
        self.assertGreater(max(xs), 200 - 10 - 7)
        peak = xs.index(max(xs))
        self.assertTrue(any(x < max(xs) - 7 for x in xs[peak:]),
                        "the box never turned back from the right edge")

    def test_demo_rejects_bad_frame_counts_before_opening(self):
        for frames in ("0", "10001", "-1", "abc", "3x", ""):
            process, events, _ = self.run_client(["--backbuffer-demo", frames])
            self.assertEqual(process.returncode, 2, frames)
            self.assertEqual(events, [], frames)

    def test_demo_without_a_backend_fails_clearly(self):
        process, events, _ = self.run_client(["--backbuffer-demo", 2], fault="missing")
        self.assertEqual(process.returncode, 1)
        self.assertIn("requires IntelGtBringup at iggt-bringup=4", process.stderr)
        self.assertNotIn("open", self.names(events))

    def test_open_refusal_closes_the_connection_and_submits_nothing(self):
        process, events, _ = self.run_client(["--backbuffer-demo", 2], fault="not-ready", at=1)
        self.assertEqual(process.returncode, 1)
        self.assertIn("back-buffer open refused", process.stderr)
        self.assertEqual(self.selectors(events), [OPEN])
        self.assertNotIn("map", self.names(events))
        self.assertIn("close", self.names(events))
        self.assertNotIn("completed", process.stdout)

    def test_an_unusable_geometry_is_refused_before_mapping_and_still_closed(self):
        process, events, _ = self.run_client(["--backbuffer-demo", 2], fault="bad-geometry", at=1)
        self.assertEqual(process.returncode, 1)
        self.assertIn("unusable geometry", process.stderr)
        self.assertNotIn("map", self.names(events))
        self.assertEqual(self.selectors(events), [OPEN, CLOSE])

    def test_a_failed_or_short_mapping_draws_nothing_and_closes_the_buffer(self):
        for fault in ("map-failed", "map-short"):
            process, events, scanout = self.run_client(["--backbuffer-demo", 2], fault=fault)
            self.assertEqual(process.returncode, 1, fault)
            self.assertIn("back-buffer map failed", process.stderr)
            self.assertNotIn(FLUSH, self.selectors(events), fault)
            self.assertEqual(self.selectors(events)[-1], CLOSE, fault)
            # A short mapping exists and must be unmapped; a failed one does not.
            self.assertEqual(self.names(events).count("unmap"),
                             1 if fault == "map-short" else 0, fault)
            self.assertEqual(scanout, bytes(initial_plane(64, 48, 272)), fault)

    def test_a_flush_failure_stops_the_demo_and_still_unmaps_and_closes(self):
        for fault in ("call-failed", "untouched", "zero-completed", "bad-reserved",
                      "short-reply", "long-reply", "bad-argument"):
            # Call 1 is OPEN; call 4 is the third flush.
            process, events, _ = self.run_client(["--backbuffer-demo", 6], fault=fault, at=4)
            self.assertEqual(process.returncode, 1, fault)
            self.assertIn("back-buffer flush", process.stderr, fault)
            calls = self.selectors(events)
            self.assertEqual(calls, [OPEN, FLUSH, FLUSH, FLUSH, CLOSE], fault)
            self.assertIn("unmap", self.names(events), fault)
            self.assertNotIn("completed:", process.stdout, fault)
            self.assertNotIn("GPU back-buffer demo completed", process.stdout, fault)

    def test_a_failed_unmap_or_close_prevents_a_success_report(self):
        process, _, _ = self.run_client(["--backbuffer-demo", 1], fault="unmap-failed")
        self.assertEqual(process.returncode, 1)
        self.assertIn("unmap failed", process.stderr)
        # Calls: OPEN, FLUSH (full), FLUSH (box), CLOSE.
        process, _, _ = self.run_client(["--backbuffer-demo", 1], fault="zero-completed", at=4)
        self.assertEqual(process.returncode, 1)
        self.assertIn("back-buffer close failed", process.stderr)
        process, _, _ = self.run_client(["--backbuffer-demo", 1], fault="close-failed")
        self.assertEqual(process.returncode, 1)
        self.assertNotIn("GPU back-buffer demo completed", process.stdout)

    # -- scroll ---------------------------------------------------------------

    def check_scroll(self, rect, overlapping, plane=(64, 48, 272)):
        process, events, scanout = self.run_client(["--scanout-scroll", *rect], plane=plane)
        self.assertEqual(process.returncode, 0, process.stderr)
        self.assertEqual(scanout, scroll_model(*plane, *rect))
        self.assertEqual(self.selectors(events), [SCROLL])
        self.assertEqual("OVERLAPPING" in process.stdout, overlapping, process.stdout)
        self.assertIn("GPU scanout scroll completed", process.stdout)

    def test_scroll_up_down_left_right_and_disjoint(self):
        self.check_scroll((0, 4, 0, 0, 64, 44), True)
        self.check_scroll((0, 0, 0, 4, 64, 44), True)
        self.check_scroll((4, 0, 0, 0, 60, 48), True)
        self.check_scroll((0, 0, 4, 0, 60, 48), True)
        self.check_scroll((0, 0, 32, 24, 32, 24), False)
        self.check_scroll((0, 0, 63, 47, 1, 1), False)

    def test_scroll_sends_the_exact_request_with_zero_reserved_fields(self):
        directory = Path(tempfile.mkdtemp(prefix="wire-", dir=self.work))
        wire = directory / "requests.bin"
        environment = dict(self.environment)
        environment["IGGT_BLIT_FAKE_CAPTURE"] = str(wire)
        process = subprocess.run([str(self.executable), "--scanout-scroll",
                                  "1", "2", "3", "4", "5", "6"], cwd=directory,
                                 env=environment, capture_output=True, text=True, timeout=60)
        self.assertEqual(process.returncode, 0, process.stderr)
        data = wire.read_bytes()
        self.assertEqual(struct.unpack_from("<II", data), (SCROLL, 32))
        self.assertEqual(struct.unpack_from("<8I", data, 8), (1, 2, 3, 4, 5, 6, 0, 0))
        self.assertEqual(len(data), 8 + 32)

    def test_scroll_rejects_bad_numbers_before_opening(self):
        good = ["0", "0", "1", "1", "8", "8"]
        for index in range(6):
            for bad in ("-1", "abc", "", "4294967296", "1.5", " 1"):
                args = list(good)
                args[index] = bad
                process, events, _ = self.run_client(["--scanout-scroll", *args])
                self.assertEqual(process.returncode, 2, (index, bad))
                self.assertEqual(events, [], (index, bad))
        for index in (4, 5):
            args = list(good)
            args[index] = "0"
            process, events, _ = self.run_client(["--scanout-scroll", *args])
            self.assertEqual(process.returncode, 2)
            self.assertEqual(events, [])

    def test_scroll_rejects_extent_overflow_before_opening(self):
        for args in (("4294967295", "0", "0", "0", "2", "1"),
                     ("0", "4294967295", "0", "0", "1", "2"),
                     ("0", "0", "4294967295", "0", "2", "1"),
                     ("0", "0", "0", "4294967295", "1", "2")):
            process, events, _ = self.run_client(["--scanout-scroll", *args])
            self.assertEqual(process.returncode, 2, args)
            self.assertIn("coordinate overflow", process.stderr)
            self.assertEqual(events, [], args)

    def test_scroll_outside_the_plane_is_the_kernels_refusal_and_is_reported(self):
        process, events, scanout = self.run_client(["--scanout-scroll", 0, 0, 60, 0, 8, 8])
        self.assertEqual(process.returncode, 1)
        self.assertIn("not inside the sampled plane", process.stderr)
        self.assertEqual(self.selectors(events), [SCROLL])
        self.assertEqual(scanout, bytes(initial_plane(64, 48, 272)))

    def test_scroll_reports_transport_and_reply_faults(self):
        for fault in ("call-failed", "untouched", "zero-completed", "short-reply",
                      "long-reply", "not-ready"):
            process, _, _ = self.run_client(["--scanout-scroll", 0, 0, 8, 8, 8, 8], fault=fault)
            self.assertEqual(process.returncode, 1, fault)
            self.assertNotIn("GPU scanout scroll completed", process.stdout, fault)
        process, _, _ = self.run_client(["--scanout-scroll", 0, 0, 8, 8, 8, 8], fault="close-failed")
        self.assertEqual(process.returncode, 1)
        self.assertNotIn("GPU scanout scroll completed", process.stdout)

    def test_wrong_arity_is_usage_and_never_a_file_copy(self):
        for args in (["--scanout-scroll"], ["--scanout-scroll", "1", "2", "3", "4"],
                     ["--scanout-scroll", "1", "2", "3", "4", "5"],
                     ["--scanout-scroll", "1", "2", "3", "4", "5", "6", "7"],
                     ["--backbuffer-demo"], ["--backbuffer-demo", "1", "2"],
                     ["--backbuffer-demo", "1", "2", "3", "4"]):
            process, events, _ = self.run_client(args)
            self.assertEqual(process.returncode, 2, args)
            self.assertIn("Usage:", process.stderr, args)
            self.assertEqual(events, [], args)

    def test_usage_lists_both_commands(self):
        process, _, _ = self.run_client([])
        self.assertEqual(process.returncode, 2)
        self.assertIn("--scanout-scroll src_x src_y dst_x dst_y width height", process.stderr)
        self.assertIn("--backbuffer-demo frames", process.stderr)


if __name__ == "__main__":
    unittest.main()
