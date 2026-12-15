"""Exercise selector-based Metal diffs and optionally replay all four offline images."""

from copy import deepcopy
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import metal_feature_versions as versions


def feature(index, label, family=0):
    return dict(feature_id=index, label=label, device_query='supports' + label,
                AGX=dict(kind='family', id=family, requirement=family),
                nonAGX=dict(kind='false', requirement=0))


class ComparisonTests(unittest.TestCase):
    def test_selector_join_survives_reused_id_and_repeated_labels(self):
        old = {'first': feature(0, 'Repeated'), 'second': feature(1, 'Repeated'),
               'retired': feature(2, 'Old')}
        new = {'fresh': feature(2, 'Old'), 'first': feature(1, 'Repeated'),
               'second': feature(0, 'Repeated', 1011)}
        result = versions.compare(old, new)
        self.assertEqual(versions.label_collisions(old), {'Repeated': [0, 1]})
        self.assertEqual(result['removed'], {'retired': 2})
        self.assertEqual(result['added'], {'fresh': 2})
        self.assertEqual(result['changes']['feature_id'], {'first': dict(before=0, after=1),
                                                           'second': dict(before=1, after=0)})
        self.assertEqual(list(result['changes']['AGX']), ['second'])
        self.assertEqual(result['summary']['changed_labels'], 0)

    def test_family_zero_and_constant_false_are_distinct(self):
        old = {'same': feature(0, 'A')}
        new = deepcopy(old)
        new['same']['AGX'] = dict(kind='false', requirement=0)
        new['same']['label'] = 'Updated'
        result = versions.compare(old, new)
        self.assertEqual(result['summary']['stable_ids'], 1)
        self.assertEqual(result['summary']['changed_predicates'], {'AGX': 1, 'nonAGX': 0})
        self.assertEqual(result['changes']['label'], {'same': dict(before='A', after='Updated')})

    def test_reject_duplicate_and_missing_ids(self):
        for bad in (0, 2):
            with self.subTest(bad=bad), self.assertRaisesRegex(ValueError, 'consecutive slots'):
                versions.compare({'a': feature(0, 'A')}, {'a': feature(0, 'A'), 'b': feature(bad, 'B')})

    def test_cross_architecture_check_ignores_only_entry_addresses(self):
        row = feature(0, 'A')
        row['index'] = row.pop('feature_id')
        arm = dict(profiles={'13': 'AGX'}, predicates={'a': dict(row, entry='0x100')})
        x86 = deepcopy(arm)
        x86['predicates']['a']['entry'] = '0x200'
        self.assertEqual(versions.paired(arm, x86)['a']['entries'], {'arm64e': '0x100', 'x86_64': '0x200'})
        x86['predicates']['a']['index'] = 1
        with self.assertRaisesRegex(ValueError, 'mismatch for a'):
            versions.paired(arm, x86)


@unittest.skipUnless(os.environ.get('METAL_FEATURE_ROOT'), 'set METAL_FEATURE_ROOT to the macos-26-27 folder')
class ArchiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = versions.report(Path(os.environ['METAL_FEATURE_ROOT']))

    def test_overlay_and_boundary(self):
        for build, count in (('25G83', 231), ('26B131', 239)):
            result = self.report['builds'][build]
            self.assertEqual(len(result['features']), count)
            self.assertEqual(set(result['inputs']), {'arm64e', 'x86_64'})
            for evidence in result['inputs'].values():
                self.assertEqual(evidence['getters_checked'], count)
                self.assertEqual(evidence['first_excluded_id'], count)
                self.assertEqual(len(evidence['zero_at_first_excluded']), 3)

    def test_cross_version_moves_and_requirements(self):
        diff = self.report['comparison']
        self.assertEqual(diff['summary']['stable_ids'], 152)
        self.assertEqual(diff['summary']['moved_ids'], 79)
        self.assertEqual(diff['removed'], {})
        self.assertEqual(sorted(diff['added'].values()), [64, 185, 231, 232, 233, 234, 235, 236])
        self.assertEqual(diff['changes']['label'], {})
        self.assertEqual(diff['changes']['nonAGX'], {})
        self.assertEqual(set(diff['changes']['AGX']), {'familySupportsMemoryOrderAtomics',
                                                       'familySupportsAtomicWaitNotify'})
        for suffix, old, new, family in (('MemoryOrderAtomics', 96, 197, 1007), ('AtomicWaitNotify', 210, 238, 1011)):
            selector = 'familySupports' + suffix
            self.assertEqual(diff['changes']['feature_id'][selector], dict(before=old, after=new))
            query = diff['changes']['AGX'][selector]
            self.assertEqual((query['before']['id'], query['after']['id']), (0, family))
        self.assertEqual(diff['sampled_profile_changes'], {'13': dict(before='preserved', after='AGX')})


if __name__ == '__main__':
    unittest.main()
