import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from naming_status import anonymous_aliases, resolve_leaf


class AnonymousAliasTests(unittest.TestCase):
    def test_preference_and_identity(self):
        measured = '?Filter@?A0x01234567@@YA_NI@Z'
        donor = measured.replace('01234567', 'abc12345')
        other_signature = donor.replace('YA_NI', 'YA_NJ')
        other_name = donor.replace('Filter', 'FilterAll')
        names = [measured, donor, other_signature, other_name]
        self.assertEqual(anonymous_aliases(names, {donor}, measured, measured), {measured: donor})
        self.assertEqual(anonymous_aliases(names, set(), donor, measured), {measured: donor})
        self.assertEqual(anonymous_aliases(names, set(), '', donor), {measured: donor})
        self.assertEqual(anonymous_aliases(names, set()), {donor: measured})

    def test_truncated_hash_is_only_a_prefix(self):
        prefix = '??$transform@VCThing@@VFilter@?A0x'
        complete = prefix + 'deadbeef@@@std@@YAXXZ'
        self.assertEqual(resolve_leaf(prefix, {}), ('', 'prefix_unmatched'))
        self.assertEqual(resolve_leaf(prefix, {complete: set()}), (complete, 'prefix'))

    def test_another_address_is_independent(self):
        symbol = '?Filter@?A0x1234abcd@@YA_NI@Z'
        other_address = symbol.replace('1234abcd', 'bbbbbbbb')
        self.assertEqual(anonymous_aliases([symbol], {other_address}), {})
        self.assertEqual(anonymous_aliases([symbol, symbol.replace('1234abcd', '123')], set()), {})

    def test_curated_pdb_hash_at_same_address(self):
        donor = '??RFilter@?A0x1234abcd@@QBE_NABVCPoint@@@Z'
        measured = donor.replace('1234abcd', '9876abcd')
        self.assertEqual(anonymous_aliases([measured], {donor}, donor), {measured: donor})
        self.assertEqual(anonymous_aliases([measured], {donor}), {})
        self.assertEqual(anonymous_aliases([measured], set(), donor), {})
        for distinct in (donor.replace('Filter@', 'Filter@Game@'),
                         donor.replace('QBE', 'QAE'), donor.replace('ABV', 'ABU'),
                         donor.replace('Point', 'Point2D')):
            self.assertEqual(anonymous_aliases([measured], {distinct}, distinct), {})
