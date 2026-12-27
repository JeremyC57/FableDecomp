#!/usr/bin/env python3
"""respell_batch: HAND.tsv lines whose old and new name are the same (a row that is edited and keeps its name; first case B_PRIMHANDLE_3, stopped in gate step 3b).
  I1  real_renames keeps the renames and drops the identity lines, also when one row has both
  I2  assemble: a kit with one real rename and one identity line writes only the real one to RENAME.tsv and RENAMED.tsv, and asks residual_ok only for it
  I3  the same kit keeps the proof of the identity row: leafeq_plan gives its self pair, and LEAFEQ.tsv, OWNERS.tsv and SELF_SYMBOLS.tsv have its line
Two landed rows of the tree stand in for the kit's rows; no compiler. Run: python3 test_identity_lines.py [-v]"""
import argparse, collections, json, os, shutil, sys, tempfile, unittest
from unittest import mock
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
KEEP, SAME = '0041c680', '?SetAngle@CSprite@NUISystem@@UAEXM@Z'
ROW, OLD, NEW = '0041c690', '?OldName@CSprite@NUISystem@@UAEXK@Z', '?SetWidth@CSprite@NUISystem@@UAEXK@Z'
RENAMES = [(OLD, NEW, ROW, ROW, True), (SAME, SAME, KEEP, KEEP, True)]; SELFS = {ROW: (OLD, NEW), KEEP: (SAME, SAME)}
class Stop(Exception): pass
def lines(p):
    with open(p) as f: return f.read().splitlines()
class Base(dict):
    def get(self, *_): raise Stop   # the first tracker question comes after every list of this test is written

def run(d):
    ent = {a: dict(Source='00/41/%s' % next(f for f in os.listdir('rebuild/src/compiled/00/41') if f.endswith('_%s.cpp' % a))) for a in (KEEP, ROW)}
    os.makedirs(d + '/_work'); asked = []
    with open(d + '/_work/head_pairs.json', 'w') as f: json.dump(dict(pairs={KEEP + '#self': SAME, ROW + '#self': OLD}), f)
    def residual(tch, ent_, files, P_, left, L, renamed=(), respelt=None): asked.extend(renamed); return tch, []
    a = argparse.Namespace(out=d, kit=d + '/KIT.tsv', kit_id='T_IDENT', _vac=[], _retc=[], _pkdebt=[], _hdrs=[], harmless='')
    leafeq = [(ROW, OLD, NEW), (KEEP, SAME, SAME)]
    with mock.patch.object(RB, 'residual_ok', residual), mock.patch.object(RB, 'definer_check', lambda tch, *_: tch):
        try: RB.assemble(a, ent, [], [KEEP, ROW], list(RENAMES), leafeq, dict(SELFS), collections.defaultdict(set), [], {}, Base(), [])
        except Stop: pass
    return {f[:-4]: lines(os.path.join(d, f)) for f in os.listdir(d) if f.endswith('.tsv')}, asked

class T(unittest.TestCase):
    def setUp(self): self.d = tempfile.mkdtemp(prefix='identity_lines_test_'); self.addCleanup(shutil.rmtree, self.d, True)
    def test_I1_lists(self):
        self.assertEqual(RB.real_renames(RENAMES, SELFS), ([RENAMES[0]], [(OLD, ROW)]))
        both = [(SAME, SAME, KEEP, KEEP, True), (OLD, NEW, KEEP, ROW, False)]   # an edited row that keeps its name and respells a call
        self.assertEqual(RB.real_renames(both, {KEEP: (SAME, SAME)}), ([both[1]], []))
        self.assertEqual(RB.real_renames([], {}), ([], []))
    def test_I2_only_the_real_rename_is_listed(self):
        f, asked = run(self.d)
        self.assertEqual([l.split('\t')[:3] for l in f['RENAME'][1:]], [[OLD, NEW, ROW]])
        self.assertEqual(f['RENAMED'][1:], ['%s\t%s' % (OLD, ROW)]); self.assertEqual(asked, [(OLD, ROW)])
    def test_I3_the_identity_row_keeps_its_proof(self):
        self.assertEqual(RB.leafeq_plan([(SAME, SAME, dict(self='y'))], SAME), ((SAME, SAME), []))
        f, _ = run(self.d)
        self.assertIn('\t'.join((KEEP, SAME, SAME)), f['LEAFEQ']); self.assertIn('%s\t%s' % (KEEP, SAME), f['OWNERS'])
        self.assertEqual([l.split('\t')[1] for l in f['SELF_SYMBOLS'] if l.startswith(KEEP)], [SAME])
if __name__ == '__main__': unittest.main()
