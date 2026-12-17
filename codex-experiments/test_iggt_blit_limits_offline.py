#!/usr/bin/env python3
"""Offline bounds and readback tests for iggt-blit-limits.py."""

from __future__ import annotations

import contextlib
import io
import importlib.util
import json
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

_path = Path(__file__).resolve().with_name("iggt-blit-limits.py")
_spec = importlib.util.spec_from_file_location("iggt_blit_limits", _path)
if _spec is None or _spec.loader is None:
    raise RuntimeError("could not load Stage-3 limits runner")
limits = importlib.util.module_from_spec(_spec)
sys.modules[_spec.name] = limits
_spec.loader.exec_module(limits)


class IgGtBlitLimitsOfflineTests(unittest.TestCase):
    def test_matrix_stays_within_client_abi(self) -> None:
        matrix = limits.geometry_matrix()
        self.assertGreaterEqual(len(matrix), 12)
        for geometry in matrix:
            limits.validate_geometry(geometry)
            self.assertLessEqual(geometry.byte_count, limits.MAX_BYTES)

    def test_matrix_hits_each_current_abi_edge(self) -> None:
        matrix = limits.geometry_matrix()
        self.assertTrue(any(g.width == limits.MAX_DIMENSION for g in matrix))
        self.assertTrue(any(g.height == limits.MAX_DIMENSION for g in matrix))
        self.assertTrue(any(g.pitch == limits.MAX_PITCH for g in matrix))
        self.assertTrue(any(g.byte_count == limits.MAX_BYTES for g in matrix))

    def test_transfer_ladder_straddles_4k_and_64k_edges(self) -> None:
        by_name = {geometry.name: geometry for geometry in limits.geometry_matrix()}
        self.assertEqual(by_name["below-4k"].byte_count, 4092)
        self.assertEqual(by_name["exact-4k"].byte_count, 4096)
        self.assertEqual(by_name["above-4k"].byte_count, 4100)
        self.assertEqual(by_name["below-64k-max-width-padded"].byte_count, 65532)
        self.assertEqual(by_name["max-64k"].byte_count, 65536)

    def test_payload_models_exclude_trailing_last_row_padding(self) -> None:
        for geometry in limits.geometry_matrix():
            with self.subTest(name=geometry.name):
                source = limits.make_input(geometry, 31337)
                self.assertEqual(len(source), geometry.byte_count)
                self.assertEqual(len(limits.expected_copy(geometry, source)), geometry.byte_count)
                self.assertEqual(len(limits.expected_fill(geometry, 0xFFFFFFFF)), geometry.byte_count)

    def test_performance_summary_reports_latency_and_throughput(self) -> None:
        rows = [
            {"operation": "copy", "bytes": 1024 * 1024, "elapsed_ms": 100},
            {"operation": "copy", "bytes": 1024 * 1024, "elapsed_ms": 300},
            {"operation": "fill", "bytes": 4096, "elapsed_ms": 2000},
        ]
        result = limits.performance_summary(rows)
        self.assertEqual(result["copy"]["operations"], 2)
        self.assertEqual(result["copy"]["mean_ms"], 200.0)
        self.assertEqual(result["copy"]["p50_ms"], 100.0)
        self.assertEqual(result["copy"]["p95_ms"], 300.0)
        self.assertEqual(result["copy"]["end_to_end_mib_per_second"], 5.0)
        self.assertEqual(result["fill"]["operations"], 1)

    def test_cli_exposes_longest_run_caps_without_gpu_submission(self) -> None:
        output = io.StringIO()
        with patch.object(sys, "argv", [str(_path), "--dry-run"]), contextlib.redirect_stdout(output):
            self.assertEqual(limits.main(), 0)
        report = json.loads(output.getvalue())
        self.assertFalse(report["gpu_submission"])
        self.assertEqual(report["hardware_run_limits"], {
            "duration_seconds": 420,
            "max_operations": 16384,
        })
        self.assertEqual(report["runtime_poll_every_client_operations"], 16)

    def test_long_run_caps_match_the_experimental_driver_timer(self) -> None:
        driver = _path.parent / "runtime-window-extended-src" / "phase0-kext" / "IntelGtBringup.cpp"
        source = driver.read_text(encoding="utf-8")
        self.assertIn("RuntimeWindowMs = 600000u", source)
        self.assertEqual(limits.EXPECTED_RUNTIME_WINDOW_MS, 600000)
        self.assertEqual(limits.MAX_DURATION_SECONDS, 420)
        self.assertLess(limits.MAX_DURATION_SECONDS * 1000, limits.EXPECTED_RUNTIME_WINDOW_MS)
        self.assertEqual(limits.MAX_OPERATIONS, 16384)

    def test_runtime_checks_are_batched_but_begin_at_operation_zero(self) -> None:
        self.assertTrue(limits.runtime_poll_due(0))
        self.assertFalse(limits.runtime_poll_due(1))
        self.assertFalse(limits.runtime_poll_due(15))
        self.assertTrue(limits.runtime_poll_due(16))
        self.assertTrue(limits.runtime_poll_due(32))

    def test_runtime_state_gate_requires_stage3_and_open_window(self) -> None:
        self.assertTrue(limits.runtime_state_is_open({"stage": "3", "runtime_state": "open"}))
        self.assertFalse(limits.runtime_state_is_open({"stage": "1", "runtime_state": "open"}))
        self.assertFalse(limits.runtime_state_is_open({"stage": "3", "runtime_state": "expired-released"}))
        self.assertTrue(limits.runtime_state_is_expired({"stage": "3", "runtime_state": "expired-released"}))
        self.assertFalse(limits.runtime_state_is_expired({"stage": "1", "runtime_state": "expired-released"}))

    def test_runtime_continuation_stops_only_for_confirmed_expiry(self) -> None:
        with patch.object(limits, "runtime_snapshot", return_value={"stage": "3", "runtime_state": "open"}):
            self.assertTrue(limits.runtime_can_continue())
        with patch.object(limits, "runtime_snapshot", return_value={"stage": "3", "runtime_state": "expired-released"}):
            self.assertFalse(limits.runtime_can_continue())
        with patch.object(limits, "runtime_snapshot", return_value={"stage": None, "runtime_state": None}):
            with self.assertRaises(RuntimeError):
                limits.runtime_can_continue()

    def test_cli_rejects_caps_beyond_the_stage3_window(self) -> None:
        invalid_arguments = (
            ["--dry-run", "--duration-seconds", "421"],
            ["--dry-run", "--max-operations", "16385"],
        )
        for arguments in invalid_arguments:
            with self.subTest(arguments=arguments):
                errors = io.StringIO()
                with patch.object(sys, "argv", [str(_path), *arguments]), contextlib.redirect_stderr(errors):
                    with self.assertRaises(SystemExit) as raised:
                        limits.main()
                self.assertEqual(raised.exception.code, 2)
                self.assertIn("error:", errors.getvalue())

    def test_pattern_is_deterministic_and_poisoned_padding_is_present(self) -> None:
        geometry = limits.geometry_matrix()[2]
        first = limits.make_input(geometry, 77)
        second = limits.make_input(geometry, 77)
        self.assertEqual(first, second)
        self.assertEqual(len(first), geometry.byte_count)
        row_gap = first[geometry.width * 4:geometry.pitch]
        self.assertEqual(row_gap, b"\xA5" * (geometry.pitch - geometry.width * 4))
        last_row = (geometry.height - 1) * geometry.pitch
        self.assertEqual(len(first) - last_row, geometry.width * 4)

    def test_copy_readback_requires_zeroed_row_gaps(self) -> None:
        geometry = limits.geometry_matrix()[2]
        source = limits.make_input(geometry, 91)
        expected = limits.expected_copy(geometry, source)
        self.assertEqual(len(expected), geometry.byte_count)
        for y in range(geometry.height - 1):
            row = y * geometry.pitch
            self.assertEqual(expected[row + geometry.width * 4:row + geometry.pitch],
                             b"\x00" * (geometry.pitch - geometry.width * 4))
            self.assertEqual(expected[row:row + geometry.width * 4],
                             source[row:row + geometry.width * 4])

    def test_fill_readback_is_exact_with_zeroed_padding(self) -> None:
        geometry = limits.geometry_matrix()[2]
        color = 0xA1B2C3D4
        expected = limits.expected_fill(geometry, color)
        self.assertEqual(len(expected), geometry.byte_count)
        self.assertEqual(expected[:geometry.width * 4], color.to_bytes(4, "little") * geometry.width)
        self.assertEqual(expected[geometry.width * 4:geometry.pitch], b"\x00" * (geometry.pitch - geometry.width * 4))
        for y in range(geometry.height - 1):
            row = y * geometry.pitch
            self.assertEqual(expected[row + geometry.width * 4:row + geometry.pitch],
                             b"\x00" * (geometry.pitch - geometry.width * 4))
        for edge_color in limits.FILL_COLORS:
            with self.subTest(color=edge_color):
                edge_expected = limits.expected_fill(geometry, edge_color)
                self.assertEqual(edge_expected[:4], edge_color.to_bytes(4, "little"))
                self.assertEqual(len(edge_expected), geometry.byte_count)

    def test_rejects_geometry_outside_bounds(self) -> None:
        invalid = (
            limits.Geometry("zero-width", 0, 1, 4),
            limits.Geometry("too-wide", 1025, 1, 4100),
            limits.Geometry("short-pitch", 2, 1, 4),
            limits.Geometry("unaligned-pitch", 1, 1, 5),
            limits.Geometry("payload-64k-plus-4", 1, 17, 4096),
            limits.Geometry("too-many-bytes", 1024, 17, 4096),
        )
        for geometry in invalid:
            with self.subTest(name=geometry.name):
                with self.assertRaises(ValueError):
                    limits.validate_geometry(geometry)


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(IgGtBlitLimitsOfflineTests)
    result = unittest.TextTestRunner(stream=sys.stdout, verbosity=2).run(suite)
    raise SystemExit(0 if result.wasSuccessful() else 1)
