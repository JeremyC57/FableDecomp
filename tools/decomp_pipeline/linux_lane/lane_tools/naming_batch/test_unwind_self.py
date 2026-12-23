#!/usr/bin/env python3
"""test_unwind_self.py: an EH funclet row follows the self respell of its parent row (respell_batch.unwind_self, self_multi_ok), and the build stops when a row
would keep a name that its unit no longer defines (stop_stale). First case: NE3_ITEM_TABLE_1, 0x012129F0 in the unit of 0x00C202F0 (2026-12-23), which gate
step 5 stopped at `pk leaf line`."""
import os, shutil, subprocess, sys, tempfile, unittest
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import respell_batch as R
CHECK = os.path.join(HERE, '..', 'coordinator', 'kit', 'self_multi_check.py')
PAR, FUN, THIN, TFUN, OTHER, DEEP = '00c202f0', '012129f0', '00c20400', '01212a00', '00c20500', '01212a10'
OLD, NEW = '??1CVtable_012b3420_Derived_00c202f0@@UAE@XZ', '??1CNamedItem@@UAE@XZ'
EH = '// EH unwind funclet @ 0x%s of f (parent @ 0x%s): text\n#include "../src/compiled/%s"\n'

class Unwind(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.mkdtemp(); self.back = os.getcwd(); os.chdir(self.d); self.ent = {}
        for a, t in ((PAR, '// Leaf: x\nint f;\n'), (OTHER, 'int g;\n'), (FUN, EH % (FUN, PAR, 'p_%s.cpp' % PAR)), (THIN, '// Leaf: y\n#include "../src/compiled/p_%s.cpp"\n' % PAR),
                     (TFUN, EH % (TFUN, THIN, 'p_%s.cpp' % PAR)), (DEEP, EH % (DEEP, THIN, 'p_%s.cpp' % THIN))):
            os.makedirs('rebuild/src/compiled', exist_ok=True); open('rebuild/src/compiled/p_%s.cpp' % a, 'w').write(t); self.ent[a] = dict(Source='p_%s.cpp' % a)
    def tearDown(self): os.chdir(self.back); shutil.rmtree(self.d, True)
    def go(self, o=FUN, x=OLD, selfs=None, hs=(OLD,), ns=(NEW,), mp=()):
        return R.unwind_self(o, x, {PAR: (OLD, NEW)} if selfs is None else selfs, self.ent, set(hs), set(ns), list(mp))
    def stops(self, rows, leaf, selfs):
        with self.assertRaises(SystemExit) as e: R.stop_stale(rows, leaf, selfs, self.ent)
        return str(e.exception)

    def test_the_row_takes_the_respell_of_its_parent(self):
        self.assertEqual(self.go(), [(OLD, NEW, dict(owner=FUN, target='', X=OLD, P=NEW, self='y', unit=PAR))])
    def test_other_lines_of_the_row_stay(self):
        c = ('??1A@@UAE@XZ', '??1B@@UAE@XZ', dict(owner=FUN, target='00c1fea0')); self.assertEqual([m[:2] for m in self.go(mp=[c])], [c[:2], (OLD, NEW)])
    def test_a_line_for_the_same_pair_becomes_the_self_line_once(self):
        m = self.go(mp=[(OLD, NEW, dict(owner=FUN, target='00c202f0', self='n', fs='y'))]); self.assertEqual(len(m), 1); self.assertEqual((m[0][2]['self'], m[0][2]['target'], 'fs' in m[0][2]), ('y', '', False))
    def test_a_funclet_of_a_thin_row_follows_that_row_not_the_unit_row(self):
        s = {PAR: (OLD, NEW), THIN: ('?a@@YAXXZ', '?b@@YAXXZ')}
        for o in (TFUN, DEEP): self.assertEqual([m[:2] for m in self.go(o, '?a@@YAXXZ', s, ('?a@@YAXXZ',), ('?b@@YAXXZ',))], [('?a@@YAXXZ', '?b@@YAXXZ')])
    def test_anonymous_namespace_hashes_are_no_difference(self):
        self.assertEqual(self.go(x='?f@?A0x11111111@@YAXXZ', selfs={PAR: ('?f@?A0x22222222@@YAXXZ', NEW)}, hs=('?f@?A0x11111111@@YAXXZ',))[0][1], NEW)
    def test_no_line_without_a_reason(self):
        self.assertEqual(self.go(selfs={}), []); self.assertEqual(self.go(selfs={PAR: (OLD, OLD)}), []); self.assertEqual(self.go(x=''), []); self.assertEqual(self.go(x=None), [])
        self.assertEqual(self.go(selfs={OTHER: (OLD, NEW)}), [])   # the same old name in another unit
        self.assertEqual(self.go(selfs={FUN: (OLD, NEW)}), [])     # its own line only
        self.assertEqual(self.go(ns=()), []); self.assertEqual(self.go(hs=()), [])   # the objects do not hold the names

    def test_the_build_stops_when_a_row_keeps_the_old_name(self):
        m = self.stops([PAR, FUN], {PAR: NEW, FUN: OLD}, {PAR: (OLD, NEW)}); self.assertIn('%s has %s, 0x00C202F0 is now %s' % (FUN, OLD, NEW), m)
    def test_a_thin_row_that_keeps_it_stops_too(self): self.stops([PAR, THIN], {PAR: NEW, THIN: OLD}, {PAR: (OLD, NEW)})
    def test_names_of_their_own_pass(self):
        R.stop_stale([PAR, FUN, THIN, OTHER], {PAR: NEW, FUN: NEW, THIN: '?own@@YAXXZ', OTHER: OLD}, {PAR: (OLD, NEW)}, self.ent); R.stop_stale([PAR, FUN], {PAR: OLD, FUN: OLD}, {PAR: (OLD, OLD)}, self.ent)
    def test_a_row_with_a_self_line_of_its_own_for_the_name_passes(self):
        E1, E4 = '_$E1', '_$E4'; ss = {THIN: E1, OTHER: E1}; open('rebuild/src/compiled/p_%s.cpp' % OTHER, 'w').write('#include "../src/compiled/p_%s.cpp"\n' % PAR); rows = [THIN, OTHER]
        L = [dict(owner=THIN, X=E1, P=E1, self='y'), dict(owner=OTHER, X=E1, P=E4, self='y')]; own, d = R.planned(rows, L, {}, {}, ss, self.ent, set())
        self.assertEqual((own, d), ({THIN: E1, OTHER: E4}, {THIN: (E1, E1), OTHER: (E1, E4)})); R.stop_stale(rows, own, d, self.ent)
        own, d = R.planned(rows, L[1:], {}, {}, ss, self.ent, set()); self.stops(rows, own, d)   # without its line it stops as before
        self.stops(rows, {THIN: E1, OTHER: E4}, {THIN: (E1, '_$E7'), OTHER: (E1, E4)})   # a self line for another name does not excuse the old one
    def test_planned_names(self):
        L = [dict(owner=PAR, X=OLD, P=NEW, self='y'), dict(owner=OTHER, X='-', P='?z@@YAXXZ', self='y')]; ss = {PAR: OLD, FUN: OLD, OTHER: '?o@@YAXXZ', THIN: '?t@@YAXXZ'}; rows = [PAR, FUN, THIN, OTHER]
        own, d = R.planned(rows, L, {THIN: [('?t@@YAXXZ', '?u@@YAXXZ', THIN)]}, {THIN + '#self': '?t@@YAXXZ'}, ss, self.ent, {FUN})
        self.assertEqual((own, d), ({PAR: NEW, FUN: NEW, THIN: '?u@@YAXXZ', OTHER: '?o@@YAXXZ'}, {PAR: (OLD, NEW), THIN: ('?t@@YAXXZ', '?u@@YAXXZ')})); R.stop_stale(rows, own, d, self.ent)
        own, d = R.planned(rows, L, {}, {}, ss, self.ent, set()); self.stops(rows, own, d)   # negative control: without the rule for unwind rows
    def test_an_unwind_row_without_a_self_line_stops_before_the_proofs(self):
        open('rebuild/src/compiled/p_%s.cpp' % FUN, 'a').write('// Leaf: %s\n' % OLD); own, d = R.planned([PAR, FUN], [dict(owner=PAR, X=OLD, P=NEW, self='y')], {}, {}, {PAR: OLD}, self.ent, {FUN}); self.stops([PAR, FUN], own, d)

    def table(self, p, rows): open(p, 'w').write('address\tsymbol\tgrade\tnote\n' + ''.join('%s\t%s\tMATCH\t-\n' % r for r in rows))
    def gate(self, lines):
        self.table('h', [(PAR, OLD), (FUN, OLD)]); self.table('n', [(PAR, NEW), (FUN, NEW)]); self.table('ds', [])
        open('ok', 'w').write('symbol\taddress\treason\n' + ''.join('\t'.join(l) + '\n' for l in lines)); return subprocess.run([sys.executable, CHECK, 'h', 'n', 'ds', 'ok'], capture_output=True, text=True).returncode
    def test_the_gate_takes_the_two_lines(self):
        l = R.self_multi_ok({PAR: (OLD, NEW), FUN: (OLD, NEW)}, {FUN}, self.ent); self.assertEqual([x[:2] for x in l], [(NEW, FUN), (NEW, PAR)]); self.assertIn('Parent 0x00C202F0', l[0][2])
        self.assertEqual(self.gate(l), 0); self.assertEqual(self.gate([]), 1); self.assertEqual(self.gate(l[:1]), 1); self.assertEqual(self.gate(l[1:]), 1)
    def test_the_authors_lines_stay_and_are_not_repeated(self):
        h = [(NEW, FUN, 'mine'), ('?q@@YAXXZ', OTHER, 'mine')]; self.assertEqual([x[:2] for x in R.self_multi_ok({PAR: (OLD, NEW), FUN: (OLD, NEW)}, {FUN}, self.ent, h)], [h[0][:2], h[1][:2], (NEW, PAR)])
    def test_no_lines_for_ordinary_rows(self):
        self.assertEqual(R.self_multi_ok({PAR: (OLD, NEW), OTHER: ('?a@@YAXXZ', '?b@@YAXXZ')}, set(), self.ent), []); self.assertEqual(R.self_multi_ok({FUN: (OLD, NEW), OTHER: ('?a@@YAXXZ', NEW)}, {FUN}, self.ent), [])   # the name at an unrelated address is not excused

    def test_the_builder_asks(self):
        t = open(os.path.join(HERE, 'respell_batch.py'), encoding='utf-8').read(); b = t[t.index('\ndef build(a):'):]; a = t[t.index('\ndef assemble('):t.index('\ndef build(a):')] if t.index('\ndef assemble(') < t.index('\ndef build(a):') else t[t.index('\ndef assemble('):]
        self.assertLess(b.index('stop_stale(rows, pl_[0], pl_[1], ent)'), b.index('\n    for o in rows:')); self.assertLess(b.index('mp = unwind_self('), b.index("if not mp and not pairless(o, eqd, num, model)")); self.assertLess(a.index('stop_stale(ok, leaf_, selfs, ent)'), a.index("W('OWNERS.tsv'"))
        self.assertLess(b.index("sorted(set(rows) | (eqd & set(ent)), key=lambda x: (x in fun_"), b.index('mp = unwind_self('))   # unwind rows come after their parents
        self.assertIn("'Unwind@' + o if o in fun else p", a); self.assertIn("if ln.get('maponly') or ln.get('unit'): continue", b)
if __name__ == '__main__': unittest.main(warnings='ignore')
