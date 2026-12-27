#!/usr/bin/env python3
"""test_home_change_unstated.py : home_change.py --report stops a change between strong and pick-any that no file of the kit states (run in the repo root)"""
import contextlib, io, os, sys, tempfile, unittest
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import home_change as H
class T(unittest.TestCase):
    def run_report(self, rows, stated=(), strong=()):
        """rows: (address, head selection, new selection, leaf)"""
        sel = {}
        with tempfile.TemporaryDirectory() as d:
            open(os.path.join(d, 'rows.txt'), 'w').write('\n'.join(r[0] for r in rows) + '\n')
            if stated: open(os.path.join(d, H.FILE), 'w').write('address\tfrom\tto\trule\n' + ''.join('%s\tNODUPLICATES\tANY\treason\n' % a for a in stated))
            if strong: open(os.path.join(d, H.STRONG), 'w').write('address\treason\n' + ''.join('%s\treason\n' % a for a in strong))
            m = os.path.join(d, 'measure.tsv')
            with open(m, 'w') as f:
                for a, h, n, leaf in rows:
                    for side, v in (('h', h), ('n', n)): p = os.path.join(d, a + side); open(p, 'w').close(); sel[p] = v
                    f.write('\t'.join([a, os.path.join(d, a + 'h'), os.path.join(d, a + 'n'), leaf, leaf]) + '\n')
            old, H.selection = H.selection, lambda p, leaf: sel[p]
            try:
                o = io.StringIO()
                with contextlib.redirect_stdout(o): rc = H.report(d, m)
            finally: H.selection = old
        return rc, o.getvalue()
    F = '?GetTestQuestsToDisplay@CTCInventoryQuests@@QAEXXZ'
    def test_unstated_function_stops(self):
        for h in (0, 1):
            rc, o = self.run_report([('0061a8a0', h, 2, self.F)]); self.assertEqual(rc, 1); self.assertIn('0061a8a0 goes from strong to pick-any and has no line', o)
    def test_unstated_beside_a_stated_one_stops(self):
        a = H.MAY[0]; rc, o = self.run_report([(a, 1, 2, self.F), ('0061a8a0', 1, 2, self.F)], stated=[a]); self.assertEqual(rc, 1); self.assertNotIn(a + ' goes', o); self.assertIn('0061a8a0 goes', o)
    def test_stated_passes(self):
        a = H.MAY[0]; rc, o = self.run_report([(a, 1, 2, self.F)], stated=[a]); self.assertEqual(rc, 0, o)
    def test_unchanged_passes(self):
        for s in (0, 1, 2): self.assertEqual(self.run_report([('0061a8a0', s, s, self.F)])[0], 0)
    def test_pick_any_by_itself_passes(self):
        for leaf in ('??_GCTCShapeManager@@UAEPAXI@Z', '??_ECAFile@@UAEPAXI@Z', '??$__find@PAH@std@@YIPAHPAH@Z', '??1?$list@H@std@@QAE@XZ', '?TransferIn@?$CPersistTraits@H@@QAEXXZ', '_$E2'):
            rc, o = self.run_report([('0061a8a0', 1, 2, leaf)]); self.assertEqual(rc, 0, leaf + o); self.assertIn('NOT STATED', o)
    def test_member_with_a_template_argument_stops(self):
        rc, o = self.run_report([('0061a8a0', 1, 2, '?Get@CTCInventoryQuests@@QAEXAAV?$vector@H@std@@@Z')]); self.assertEqual(rc, 1, o)
    def test_funclet_follows_its_parent(self):
        rc, o = self.run_report([('012111a0', 1, 2, '??1CDriverList@@UAE@XZ')]); self.assertEqual(rc, 0, o)
    def test_the_other_direction_is_as_before(self):
        self.assertEqual(self.run_report([('0061a8a0', 2, 1, self.F)])[0], 1); self.assertEqual(self.run_report([('0061a8a0', 2, 1, self.F)], strong=['0061a8a0'])[0], 0)
if __name__ == '__main__': unittest.main()
