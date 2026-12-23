#!/usr/bin/env python3
"""respell_batch: one reloc_bindings line for an anonymous-namespace name, whatever its ?A0x hash (first case B_CALLERNAMES_2: 0x006F2C00 and 0x006F2DE0 keep
their names, the table holds them with the hash of another file, and apply_table.py refused the add lines as duplicates).
  A1  the new name stands in the table with another hash: no add line
  A2  two rows of the kit bind one new name, each with its own hash: one add line
  A3  a row whose name changes in the hash only: neither a delete nor an add line
  A4  a name that is new for its address keeps its add line, and every other old spelling loses its line
Landed rows of the tree stand in for the kit's rows; no compiler. Run: python3 test_anon_name.py [-v]"""
import collections, shutil, sys, tempfile, unittest, argparse, json, os
from unittest import mock
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode = True
import test_per_file_name as T0   # noqa: E402  (sets the working directory)
RB, A, B, C = T0.RB, T0.A, T0.B, T0.C
n = lambda name, h: '?%s@?A0x%s@@YAXXZ' % (name, h)
TAB = [[n('Known', '11111111'), A, B], ['?OldKnown@@YAXXZ', A, C], ['?OldTwo@@YAXXZ', B, A], [n('Same', '22222222'), C, A], ['?OldTwoB@@YAXXZ', B, C]]
REN = [('?OldKnown@@YAXXZ', n('Known', '33333333'), C, A, False), ('?OldTwo@@YAXXZ', n('Two', '44444444'), A, B, False), ('?OldTwoB@@YAXXZ', n('Two', '55555555'), C, B, False),
       (n('Same', '22222222'), n('Same', '66666666'), A, C, False)]

def table(d):
    ent = {a: dict(Source='00/41/%s' % next(f for f in os.listdir('rebuild/src/compiled/00/41') if f.endswith('_%s.cpp' % a))) for a in (A, B, C)}
    os.makedirs(d + '/_work'); got = []
    with open(d + '/_work/head_pairs.json', 'w') as f: json.dump(dict(pairs={a + '#self': s for a, s in T0.OLD.items()}), f)
    def residual(tch, *_): got.extend(tuple(c[:3]) for c in tch); return tch, []
    a = argparse.Namespace(out=d, kit=d + '/KIT.tsv', kit_id='T_ANON', _vac=[], _retc=[], _pkdebt=[], _hdrs=[], harmless='')
    with mock.patch.object(RB, 'residual_ok', residual), mock.patch.object(RB, 'definer_check', lambda tch, *_: tch):
        try: RB.assemble(a, ent, [], [A, B, C], list(REN), [], {}, collections.defaultdict(set), TAB, {(x, t): w for x, t, w in TAB}, T0.Base(), [])
        except T0.Stop: pass
    return got

class T(unittest.TestCase):
    def setUp(self): d = tempfile.mkdtemp(prefix='anon_name_test_'); self.addCleanup(shutil.rmtree, d, True); self.got = table(d)
    def test_A1_known_name(self): self.assertFalse([c for c in self.got if c[0] == 'add' and c[2] == A])
    def test_A2_one_line_per_name(self): self.assertEqual([c for c in self.got if c[0] == 'add' and c[2] == B], [('add', n('Two', '44444444'), B)])
    def test_A3_hash_only(self): self.assertFalse([c for c in self.got if c[2] == C])
    def test_A4_the_rest(self): self.assertEqual(sorted(c[1] for c in self.got if c[0] == 'delete'), ['?OldKnown@@YAXXZ', '?OldTwo@@YAXXZ', '?OldTwoB@@YAXXZ'])
if __name__ == '__main__': unittest.main()
