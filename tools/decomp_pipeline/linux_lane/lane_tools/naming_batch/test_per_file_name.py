#!/usr/bin/env python3
"""respell_batch: no reloc_bindings line for `_$E<n>`, the name VC7.1 numbers anew in each file (first case B_PRIMHANDLE_4: `_$E1` at 0x0121F590 and 0x0121F5C0,
refused at booking because the name had two addresses).
  P1  per_file: `_$E` and a number, nothing else
  P2  assemble: two rows that take `_$E1` as their self and one call respelt to `_$E2` get no add line; an ordinary rename keeps its add line, and every old
      spelling still loses its line
  P3  the two rows keep their lines in SELF_SYMBOLS.tsv, OWNERS.tsv and RENAMED.tsv
  P4  number_adds and definer_check, the two other places that write add lines, leave the name out too
Landed rows of the tree stand in for the kit's rows; no compiler. Run: python3 test_per_file_name.py [-v]"""
import argparse, collections, json, os, shutil, sys, tempfile, unittest
from unittest import mock
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
A, B, C = '0041c680', '0041c690', '0041c6a0'; OLD = {A: '?InitA@@YAXXZ', B: '?InitB@@YAXXZ', C: '?OldName@CSprite@NUISystem@@UAEXK@Z'}; NEW = '?SetHeight@CSprite@NUISystem@@UAEXK@Z'
RENAMES = [(OLD[A], '_$E1', A, A, True), (OLD[B], '_$E1', B, B, True), ('?ExitA@@YAXXZ', '_$E2', A, '0122a010', False), (OLD[C], NEW, C, C, True)]
SELFS = {A: (OLD[A], '_$E1'), B: (OLD[B], '_$E1'), C: (OLD[C], NEW)}
class Stop(Exception): pass
class Base(dict):
    def get(self, *_): raise Stop   # the first tracker question comes after the table lines are made
def lines(p):
    with open(p) as f: return f.read().splitlines()

def run(d):
    ent = {a: dict(Source='00/41/%s' % next(f for f in os.listdir('rebuild/src/compiled/00/41') if f.endswith('_%s.cpp' % a))) for a in (A, B, C)}
    os.makedirs(d + '/_work'); got = []
    with open(d + '/_work/head_pairs.json', 'w') as f: json.dump(dict(pairs={a + '#self': s for a, s in OLD.items()}), f)
    def residual(tch, *_): got.extend(c[:3] for c in tch); return tch, []
    a = argparse.Namespace(out=d, kit=d + '/KIT.tsv', kit_id='T_PERFILE', _vac=[], _retc=[], _pkdebt=[], _hdrs=[], harmless='')
    tab = [[x, t, o] for x, _, o, t, _ in RENAMES]; wit = {(x, t): o for x, t, o in tab}
    with mock.patch.object(RB, 'residual_ok', residual), mock.patch.object(RB, 'definer_check', lambda tch, *_: tch):
        try: RB.assemble(a, ent, [], [A, B, C], list(RENAMES), [(o, x, p) for o, (x, p) in SELFS.items()], dict(SELFS), collections.defaultdict(set), tab, wit, Base(), [])
        except Stop: pass
    return got, {f[:-4]: lines(os.path.join(d, f)) for f in os.listdir(d) if f.endswith('.tsv')}

class T(unittest.TestCase):
    def setUp(self): self.d = tempfile.mkdtemp(prefix='per_file_name_test_'); self.addCleanup(shutil.rmtree, self.d, True)
    def test_P1_names(self):
        self.assertTrue(RB.per_file('_$E1') and RB.per_file('_$E27'))
        for s in ('_$E', '_$S1', '_$E1x', 'x_$E1', '??_Gx@@UAEPAXI@Z', '?f@?A0x12345678@@YAXXZ', ''): self.assertFalse(RB.per_file(s), s)
    def test_P2_table_lines(self):
        got, _ = run(self.d)
        self.assertEqual([c for c in got if c[0] == 'add'], [('add', NEW, C)])
        self.assertEqual(sorted(c[1:] for c in got if c[0] == 'delete'), sorted((x, t) for x, _, _, t, _ in RENAMES))
    def test_P3_self_lines(self):
        _, f = run(self.d)
        for a in (A, B): self.assertIn('%s\t_$E1' % a, f['OWNERS']); self.assertIn('%s\t%s' % (OLD[a], a), f['RENAMED'])
        self.assertEqual({l.split('\t')[0]: l.split('\t')[1] for l in f['SELF_SYMBOLS']}, {A: '_$E1', B: '_$E1', C: NEW})
    def test_P4_other_writers(self):
        num = {A: [(None, 4, '0122a010', '_$E2'), (None, 9, '013bb000', '?g@@3HA')]}
        self.assertEqual([c[1:3] for c in RB.number_adds(num, [A], set(), [])], [('?g@@3HA', '013bb000')])
        with open(os.path.join(HERE, 'respell_batch.py'), encoding='utf-8') as f: t = f.read()
        self.assertEqual(t.count("('add', "), 3 + t.count("== ('add', ")); self.assertEqual(t.count('and not per_file('), 3)
if __name__ == '__main__': unittest.main()
