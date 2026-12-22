#!/usr/bin/env python3
"""respell_batch.handed_over / handover_open: a name that changes owner inside one build (first case B_SH_PLACEMENT_2: _M_erase of the map<long,
CCharString> tree goes from 0x00CD29F0 to 0x00451B4B, and 0x00CD29F0 takes the name of the map<int, CCharString> tree).
  move   the old home and its one caller respell the name in the same build: no second target, and nothing is open once every row proved
  stop   a caller at the old address does not prove, or the table line there stays: the build stops
  keep   a caller at the old address is not in the kit, or keeps the name: the address stays a second target, as before"""
import os, re, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
LONG = '?_M_erase@?$_Rb_tree@J@std@@AAEXPAX@Z'; INT = '?_M_erase@?$_Rb_tree@H@std@@AAEXPAX@Z'; OLD = '?FreeNode_00451b4b@@YGXPAX@Z'
NEW_HOME, OLD_HOME, CALLER, OTHER = '00451b4b', '00cd29f0', '00cd2ddc', '009f9a50'
def line(o, t, x, p): return dict(owner=o, target=t, X=x, P=p)
class T(unittest.TestCase):
    def setUp(self):
        self.P = {NEW_HOME + '#self': OLD, OLD_HOME + '#self': LONG, CALLER: [(LONG, OLD_HOME)]}
        self.B = {(LONG, OLD_HOME): {CALLER}}; self.wit = {(LONG, OLD_HOME): CALLER}
        self.L = [line(NEW_HOME, NEW_HOME, OLD, LONG), line(OLD_HOME, OLD_HOME, LONG, INT), line(CALLER, OLD_HOME, LONG, INT)]
        self.rows = [NEW_HOME, OLD_HOME, CALLER]
    def plan(self, hand=None): return RB.handed_over(LONG, {OLD_HOME}, self.B, self.wit, self.P, self.rows, self.L, hand or {})
    def vac(self): return [(NEW_HOME, LONG, t, need) for t, need in self.plan().items()]
    # case 1: the name moves from one address to another within one build
    def test_move(self):
        self.assertEqual(self.plan(), {OLD_HOME: {OLD_HOME, CALLER}})
        self.assertEqual(RB.handover_open(self.vac(), self.rows), [])
        self.assertEqual(RB.handover_open(self.vac(), self.rows, {(LONG, OLD_HOME)}, [('delete', LONG, OLD_HOME, CALLER, 'note')]), [])
    def test_move_by_hand_lines(self):
        self.L = self.L[:1]
        self.assertEqual(self.plan({OLD_HOME: [(LONG, INT, '-')], CALLER: [(LONG, INT, OLD_HOME)]}), {OLD_HOME: {OLD_HOME, CALLER}})
    # case 2: the build stops when one binder at the old address does not prove
    def test_stop_unproven_binder(self):
        for lost in (CALLER, OLD_HOME):
            r = RB.handover_open(self.vac(), [x for x in self.rows if x != lost])
            self.assertEqual(len(r), 1); self.assertIn(lost + ' did not prove', r[0])
    def test_stop_table_line_stays(self):
        r = RB.handover_open(self.vac(), self.rows, {(LONG, OLD_HOME)}, [('rewitness', LONG, OLD_HOME, OTHER, 'note')])
        self.assertEqual(len(r), 1); self.assertIn('its table line there stays', r[0])
    def test_taker_not_proven(self): self.assertEqual(RB.handover_open(self.vac(), [OLD_HOME]), [])   # the name does not move: nothing to stop
    def test_wired(self):   # the build stops on both readings, before the kit's table is written
        t = open(RB.__file__, encoding='utf-8').read(); b = t[t.index('\ndef build(a):'):t.index('\ndef assemble(')]; s = t[t.index('\ndef assemble('):]
        for body, call, before in ((b, 'lost = handover_open(a._vac, ok)', 'assemble(a, ent'), (s, 'lost = handover_open(a._vac, ok, tabset, tch)', "W('TABLE_CHANGES.tsv'")):
            self.assertRegex(body, re.escape(call) + r'\n    if lost: sys\.exit\('); self.assertLess(body.index(call), body.index(before))
    # everything else stays a second target
    def test_keep_binder_outside_kit(self):
        self.B[(LONG, OLD_HOME)].add(OTHER); self.assertEqual(self.plan(), {})
    def test_keep_witness_outside_kit(self):
        self.wit[(LONG, OLD_HOME)] = OTHER; self.assertEqual(self.plan(), {})
    def test_keep_old_home_keeps_its_name(self):
        del self.L[1]; self.assertEqual(self.plan(), {})
    def test_keep_row_not_edited(self):
        self.rows.remove(CALLER); self.assertEqual(self.plan(), {})
    def test_keep_no_binder_on_record(self):
        self.B, self.wit = {}, {}; del self.P[OLD_HOME + '#self']; self.assertEqual(self.plan(), {})
if __name__ == '__main__': unittest.main()
