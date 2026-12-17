"""Controls for MTLCompiler survey selection and cross-build comparisons."""

import io
import os
from pathlib import Path
import struct
import sys
import unittest
from uuid import UUID

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import mtlcompiler_symbols as m


ROOT = Path(os.environ.get('METAL_SURVEY_ROOT', r'D:\metalre-scratch\macos-26-27'))
UID = '3540A03A-7B02-3AD1-B588-E8126291D67B'


def image(extra=b''):
    name = m.COMPILER.encode() + b'\0'
    name += bytes(-len(name) % 8)
    commands = [struct.pack('<6I', 13, 24 + len(name), 24, 0, 0, 0) + name,
                struct.pack('<II16s', 27, 24, UUID(UID).bytes),
                struct.pack('<II16s4Q4I', 25, 152, b'__TEXT', 4096, 4096, 0, 4096, 5, 5, 1, 0) +
                struct.pack('<16s16sQQ32x', b'__text', b'__TEXT', 4608, 32)]
    if extra:
        commands.append(extra)
    size = sum(map(len, commands))
    return struct.pack('<8I', 0xfeedfacf, 0x100000c, 2, 6, len(commands), size, 0, 0) + b''.join(commands)


class CompilerSymbolsTests(unittest.TestCase):
    def test_uuid_only_in_load_commands_and_no_body_read(self):
        raw = image()
        data = io.BytesIO(raw + bytes(1024))
        result = m.macho_header(data)
        self.assertEqual(data.tell(), len(raw))
        self.assertEqual((result['uuid'], result['image'], result['text']), (UID, m.COMPILER, [4608, 32]))
        with self.assertRaisesRegex(ValueError, 'duplicate LC_UUID'):
            m.macho_header(io.BytesIO(image(struct.pack('<II16s', 27, 24, bytes(16)))))
        with self.assertRaisesRegex(ValueError, 'command size'):
            m.macho_header(io.BytesIO(image(struct.pack('<II', 1, 40))))

    def test_wrong_version_uuid_or_text_range_is_rejected(self):
        header = m.macho_header(io.BytesIO(image()))
        objc = dict(image=m.COMPILER, uuid=UID, base=4096, classes=[], categories=[], protocols=[])
        for change in [dict(uuid='160D719D-270D-34B7-A5AD-25D027B73C72'), dict(base=8192),
                       dict(image=m.COMPILER.replace('32024', '32023')), dict(classes=[{}])]:
            with self.subTest(change=change), self.assertRaises(ValueError):
                m.survey_identity(m.COMPILER, header, None, {**objc, **change})
        with self.assertRaisesRegex(ValueError, 'inventory'):
            m.survey_identity(m.COMPILER, header, dict(header, text=[4608, 64]), objc)

    def test_overloads_cold_fragments_nested_types_and_aliases(self):
        prefix = '__ZN17MTLCompilerObject'
        method = prefix + '20readVisibleFunctionsEv'
        overload = prefix + '20readVisibleFunctionsEj'
        cold = method + '.cold.1'
        nested = prefix + '20FragmentVaryingsInfoD1Ev'
        pairs = {(method, 10), (overload, 10), (cold, 20), (nested, 30), (prefix + 'D1Ev', 40),
                 ('__ZL7examplev', 40), ('__ZTV17MTLCompilerObject', 60), ('____ZN17MTLCompilerObject', 30)}
        rows = m.compiler_rows(pairs, {10, 20, 30, 40})
        self.assertEqual({n for n, row in rows.items() if 'object_methods' in row['scopes']}, {method, overload})
        self.assertEqual(rows[overload]['method'], 'readVisibleFunctions')
        self.assertIn('object_cold', rows[cold]['scopes'])
        self.assertNotIn('cpp_functions', rows['__ZTV17MTLCompilerObject']['scopes'])
        self.assertNotIn('cpp_external_form', rows['__ZL7examplev']['scopes'])
        with self.assertRaisesRegex(ValueError, 'orphan cold'):
            m.compiler_rows(pairs - {(method, 10)}, {10, 20, 30, 40})

    def test_sign_and_owner_are_part_of_the_method_identity(self):
        objc = dict(stats=dict(classes=1, methods=3, categories=0, protocols=1), categories=[],
                    classes=[dict(name='A', address=9, superclass='Root', instance_start=0, instance_size=8,
                                  methods=[['run', 'v16@0:8', 10]], class_methods=[['run', 'v16@0:8', 11]])],
                    protocols=[dict(name='A', required_instance=[['run', 'v16@0:8', 12]], required_class=[],
                                    optional_instance=[], optional_class=[])])
        pairs = {('_OBJC_CLASS_$_A', 9), ('-[A run]', 10), ('+[A run]', 11)}
        _, methods, declarations = m.objc_rows(objc, pairs, {10, 11})
        self.assertEqual(set(methods), {'-[A run]', '+[A run]'})
        self.assertEqual(set(declarations), {'A required_instance run'})
        with self.assertRaisesRegex(ValueError, 'unmatched'):
            m.objc_rows(objc, pairs, {10})
        with self.assertRaisesRegex(ValueError, 'unmatched'):
            m.objc_rows(objc, pairs - {('-[A run]', 10)}, {10, 11})

    def test_relocation_and_encoding_change_are_distinct(self):
        base = dict(encoding='B16@0:8', imp=16)
        a = {'-[A test]': base, '-[A yes]': base, '-[A old]': base}
        b = {'-[A test]': dict(base, imp=32), '-[A yes]': dict(base, encoding='c16@0:8'), '+[A old]': base}
        delta = m.compare(dict(a=a, b=b), 'a', 'b', details=True)
        self.assertEqual(delta['shared'], 2)
        self.assertEqual(delta['names'], dict(stable=['-[A test]'], encoding_changed=['-[A yes]'],
                                              added=['+[A old]'], removed=['-[A old]']))


@unittest.skipUnless((ROOT / 'userspace-comparison-rosetta.json').is_file(), 'requires the local macOS surveys')
class ArchivedCompilerTests(unittest.TestCase):
    def test_uuid_matched_real_images(self):
        report, tables = m.analyze(ROOT)
        self.assertEqual(sum(info[image]['header'] is not None for info in report['builds'].values()
                             for image in ('compiler', 'metal')), 8)
        self.assertEqual(report['builds']['26B131-arm64e']['compiler']['uuid'], UID)
        self.assertEqual(report['builds']['25G83-rosetta']['compiler']['uuid'], '64053DE2-6B05-3012-B7EC-FE5782ABB9DF')
        self.assertEqual(report['corroboration']['tahoe_x86_named_start_offsets'], dict(identical=True, shared=2342))
        expected = {'debugInjectRequestHash': (0x221e7ec80, 0x7ffb0f748aa0),
                    'handleOpaqueRequestWithAIRNT': (0x221e7edcc, 0x7ffb0f748bb6)}
        for index, arch in enumerate(('arm64e', 'rosetta')):
            delta = report['comparisons'][arch]
            obj = delta['groups']['object_methods']
            self.assertEqual((obj['stable'], obj['added'], obj['removed']), (66, 2, 0))
            left, right = (tables['symbols'][b] for b in m.PAIRS[arch])
            added = {right[k]['method']: right[k]['addresses'] for k in right.keys() - left.keys()
                     if 'object_methods' in right[k]['scopes']}
            self.assertEqual(added, {name: [addrs[index]] for name, addrs in expected.items()})
            methods = delta['groups']['compiler_methods']
            self.assertEqual((methods['stable'], methods['added'], methods['removed']), (178, 5, 2))
            self.assertEqual(delta['groups']['methods']['encoding_changed'], 13)
            self.assertEqual(tables['methods'][delta['right']]['-[MTLCompiler compileBuiltinRequest:completionHandler:]']['imp'],
                             (0x1940cc80c, 0x7ff81779af07)[index])
        self.assertEqual(report['comparisons']['tahoe_x86']['groups']['cpp_functions']['stable'], 2257)


if __name__ == '__main__':
    unittest.main()
