"""Independent controls for G13G script layout, cache replay and archive matching."""

import gzip
import json
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from agx_shader_cache import CacheEvidence, analyze, airp, check_slice, compare_tables, expand, listing_map
from metal_tailcalls import LIBRARY_PAIR, symbols


class ShaderCacheTests(unittest.TestCase):
    def test_empty_and_aligned_descriptors(self):
        # 26B131 Archive_release AIRP specimens. The positive limits have
        # equal values but different amounts of padding ahead of the name.
        samples = (
            ('bitonicSortPairs16', 0,
             '14000000414952500c00180008000600070014000c00000000000102000000000400000000000000'
             '0c00000008000c0004000800080000001000000008000000040004000400000012000000'
             '6269746f6e6963536f7274506169727331360000'),
            ('plocBuildBVHKernelMotion', 1024,
             '1800000041495250000000000c00180008000600070014000c000000000001020000000004000000'
             '000000000c00000008000c0004000800080000001c0000000c00000008000c000000040008000000'
             '000400000000000018000000706c6f634275696c644256484b65726e656c4d6f74696f6e00000000'),
            ('buildBVH8SingleTGMotion', 1024,
             '1800000041495250000000000c00180008000600070014000c000000000001020000000004000000'
             '000000000c00000008000c000400080008000000200000000c000000080010000000040008000000'
             '000400000000000000000000170000006275696c644256483853696e676c6554474d6f74696f6e00'),
        )
        for name, limit, raw in samples:
            with self.subTest(name=name):
                self.assertEqual(airp(name, limit), bytes.fromhex(raw))

    def test_specialization_and_ambiguous_title(self):
        shared = ('bvhWriteCompactedRiaBvhSizeKernel', -1, 0)
        special = ('bvhRefitQtbSingleKernel', -1, 1)
        result = expand([shared, special])
        self.assertEqual(set(result), {shared[0], *(special[0] + 'Ria' + str(i) for i in (1, 2, 3))})
        self.assertEqual(result[shared[0]]['maximum'], 0)
        self.assertEqual(result[special[0]+'Ria2']['archive'], 'Archive_release_gen2.metallib')
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            expand([special, (special[0]+'Ria2', 32, 0)])

    def test_script_bytes_and_slice_coverage(self):
        name = 'bitonicSortPairs16'
        catalog = expand([(name, -1, 0), ('bvhRefitQtbSingleKernel', -1, 1)])
        data = airp(name, 0)
        row = dict(name=name, maximum=0, script_offset=0, script_size=96,
                   descriptor_id='5dc75ae96695eb595f0a3090ebb20088b4b5ae9d758a06ecfad7fd1c62fde281',
                   components={'0x403': 'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855'})
        filename = 'Archive_release.metallib'
        self.assertEqual(check_slice(catalog, filename, data, [row]), 96)
        for path, body, entries in ((filename, data, []), (filename, data, [row, row]),
                                    ('Archive_release_gen1.metallib', data, [row]),
                                    (filename, data[:-1]+b'\x01', [row]),
                                    (filename, data, [dict(row, maximum=32)]),
                                    (filename, data, [dict(row, descriptor_id='0'*64)]),
                                    (filename, data, [dict(row, components={'0x403': '0'*64})])):
            with self.subTest(path=path, entries=len(entries)), self.assertRaises(ValueError):
                check_slice(catalog, path, body, entries)

    def test_indirect_library_pair_is_selector_specific(self):
        name = 'getLibrary:assertLib:'
        report = dict(entries=[dict(stub=16, kind='selector', selector=name)])
        decl = symbols(report, {name: {(name, LIBRARY_PAIR)}})[16][1]
        self.assertIn('backend@<W2>', decl)
        self.assertIn('assertLib@<W3>', decl)
        self.assertIn('pairOut@<X8>', decl)
        with self.assertRaisesRegex(ValueError, 'encoding'):
            symbols(report, {name: {(name, '@24@0:8I16B20')}})


@unittest.skipUnless(os.environ.get('METAL_26B131_SHADER_INDEX'), 'requires G13G cache, archives and index')
class DriverTests(unittest.TestCase):
    def test_replayed_requests_match_distributed_shaders(self):
        root = Path(os.environ['METAL_26B131_ARM64E'])
        report, kernels, objects, layout = analyze(root, Path(os.environ['METAL_26B131_CALLS']))
        self.assertEqual((len(report['drivers']), len(kernels), len(objects)), (16, 252, 2156))
        self.assertEqual(report['archive_summary']['script_bytes'], 248840)
        self.assertEqual(report['requests']['library_pairs'], 8)
        self.assertEqual(report['requests']['shared_hits'], 792)
        self.assertEqual(report['requests']['cold'], 584)
        self.assertEqual(report['backends'][2], dict(override=0, available=[-1009], queries=[1010, -1009], result=2))
        self.assertEqual([len(x['reported']) for x in report['scans'] if x['case'] == 'catalog'], [40, 0, 0, 0])
        index = Path(os.environ['METAL_26B131_SHADER_INDEX'])
        totals, functions, words, code, paths = listing_map(root, index, report['drivers'], layout)
        self.assertEqual((len(functions), len(words), len(paths), totals['cleanup_only']), (912, 2577, 66, 83))
        self.assertEqual(paths['0x248baa7a4']['owner'], '0x248baa6c0')
        self.assertEqual(paths['0x248baa7c4']['owner'], '0x248baa6c0')
        lines = code.splitlines()
        for row in functions:
            self.assertIn(row['symbol'], lines[row['line']-2])
        entries = [r for r in functions if r['image'] == 'AGXMetalG17P' and r['address'] == '0x251967e9c']
        self.assertEqual([r['g13g'] for r in entries], ['0x248ba98b4'])


@unittest.skipUnless(os.environ.get('METAL_26B131_SHADER_SNAPSHOT'), 'requires saved dyld data')
class SnapshotTests(unittest.TestCase):
    def test_relocated_operands_keep_their_identity(self):
        with gzip.open(os.environ['METAL_26B131_SHADER_SNAPSHOT'], 'rt', encoding='utf8') as fp:
            data = json.load(fp)
        drivers, _, layout = compare_tables(CacheEvidence(snapshot=data))
        self.assertEqual((len(drivers), len(layout)), (16, 57))
        self.assertEqual(len({d['code']['raw_sha256'] for d in drivers}), 16)
        self.assertEqual(len({d['code']['normalized_sha256'] for d in drivers}), 1)
        key = '248ba8e08/10308'
        original = bytes.fromhex(data['reads'][key])
        # Flip a bit in MOV X2,#-1009, then change just the second use of
        # the logging byte and of the saved backend value respectively.
        for addr, mask, reason in ((0x248baa72c, 0x20, 'different shader cache'),
                                   (0x248ba9ae4, 0x400, 'reused page'),
                                   (0x248baa790, 0x400, 'reused page')):
            with self.subTest(address=hex(addr)):
                pos = addr-0x248ba8e08
                word = int.from_bytes(original[pos:pos+4], 'little')
                mutated = original[:pos]+(word ^ mask).to_bytes(4, 'little')+original[pos+4:]
                data['reads'][key] = mutated.hex()
                with self.assertRaisesRegex(ValueError, reason):
                    compare_tables(CacheEvidence(snapshot=data))
