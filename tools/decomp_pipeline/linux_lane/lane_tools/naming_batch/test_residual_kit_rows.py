#!/usr/bin/env python3
"""respell_batch.residual_ok: rows of the kit whose own file is not staged (first case C_STATICS_2, 0x013D2834).
Made-up rows and names in a temporary folder; no compiler, no Fable.exe, no census cache. llvm-undname is replaced.
Run: python3 test_residual_kit_rows.py [-v]      RESPELL=<file> tests another copy of respell_batch.py"""
import contextlib, importlib.util, io, os, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.dont_write_bytecode = True
FILE = os.path.abspath(os.environ.get('RESPELL') or os.path.join(HERE, 'respell_batch.py'))
T0 = os.environ.get('TOOLS') or os.path.dirname(FILE)              # the folder with census_pairs.py and the other modules it imports
sys.path[:0] = [T0, os.path.join(os.path.dirname(T0), 'coordinator', 'kit')]; os.chdir(os.path.abspath(os.path.join(T0, *['..'] * 5)))
spec = importlib.util.spec_from_file_location('respell_batch', FILE); RB = importlib.util.module_from_spec(spec); spec.loader.exec_module(RB)
X, T, W = '?Items@CBox@@2V?$list@H@std@@A', '01300000', '00401000'
SRC = {'00401000': 'a/x_00401000.cpp', '00402000': 'a/y_00402000.cpp', '00403000': 'a/z_00403000.cpp'}; ENT = {a: {'Source': s} for a, s in SRC.items()}
DEL = ('delete', X, T, W, 'note')
class Case(unittest.TestCase):
    def run_(self, texts, staged, pairs, respelt, tch=(DEL,), renamed=(), tests=()):
        d = tempfile.mkdtemp(); here = os.getcwd()
        for a, t in texts.items():
            p = os.path.join(d, 'rebuild/src/compiled', SRC[a]); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t)
        os.makedirs(os.path.join(d, 'rebuild/tests/a')); [open(os.path.join(d, 'rebuild/tests/a', n), 'w').write('CBox::Items') for n in tests]
        P = {}; [P.update({a: v, a + '#self': 'S'}) for a, v in pairs.items()]; left = []; out = io.StringIO(); real = RB.sh
        RB.sh = lambda cmd, **k: type('R', (), dict(stdout='public: static class std::list<int> CBox::Items\n'))() if cmd[0] == 'llvm-undname' else real(cmd, **k)
        kw = dict(respelt=respelt) if 'respelt' in RB.residual_ok.__code__.co_varnames else {}
        try:
            os.chdir(d)
            with contextlib.redirect_stdout(out): keep, rok = RB.residual_ok(list(tch), ENT, [('rebuild/src/compiled/' + SRC[a],) for a in staged], P, left, [dict(X=X, target=T)], renamed, **kw)
        finally: os.chdir(here); RB.sh = real
        return keep, rok, left, out.getvalue()
    def test_kit_row_without_a_staged_file(self):
        keep, rok, left, out = self.run_({W: 'CBox::Items', '00402000': 'CBox::Items'}, [W], {W: [(X, T)], '00402000': [(X, T)]}, {(X, T): {W, '00402000'}})
        self.assertEqual(keep, [DEL]); self.assertEqual(left, []); self.assertEqual(out, ''); self.assertEqual(len(rok), 1); self.assertIn('00402000', rok[0][1]); self.assertIn('0 other landed rows and 0 tests', rok[0][1])
    def test_outside_row_that_binds(self):
        keep, rok, left, out = self.run_({W: 'CBox::Items', '00403000': 'CBox::Items'}, [W], {W: [(X, T)], '00403000': [(X, T)]}, {(X, T): {W}})
        self.assertEqual((keep, rok), ([], [])); self.assertEqual(len(left), 1); self.assertIn('DELETE LEFT OUT', out); self.assertIn('z_00403000.cpp', out)
    def test_outside_row_beside_a_kit_row(self):
        keep, rok, left, out = self.run_({'00402000': 'CBox::Items', '00403000': 'CBox::Items'}, [], {'00402000': [(X, T)], '00403000': [(X, T)]}, {(X, T): {'00402000'}})
        self.assertEqual(keep, []); self.assertIn('1 landed rows outside', out); self.assertNotIn('y_00402000', out)
    def test_outside_row_without_census(self):
        keep, rok, left, out = self.run_({'00403000': 'CBox::Items'}, [], {}, {(X, T): {W}})
        self.assertEqual(keep, []); self.assertIn('DELETE LEFT OUT', out)
    def test_respelt_at_another_address_is_no_excuse(self):
        keep, rok, left, out = self.run_({'00402000': 'CBox::Items'}, [], {'00402000': [(X, T)]}, {(X, '01300004'): {'00402000'}})
        self.assertEqual(keep, []); self.assertIn('DELETE LEFT OUT', out)
    def test_outside_row_that_does_not_bind(self):   # as before
        keep, rok, left, out = self.run_({W: 'CBox::Items', '00403000': 'CBox::Items'}, [W], {W: [(X, T)], '00403000': [('?f@@YAXXZ', '00500000')]}, {(X, T): {W}}, tests=('t_test.cpp',))
        self.assertEqual(keep, [DEL]); self.assertEqual(out, ''); self.assertIn('1 other landed rows and 1 tests', rok[0][1]); self.assertNotIn('more hits', rok[0][1])
    def test_no_hit_and_other_actions(self):         # as before
        add = ('add', '?n@@3HA', T, W, 'note'); keep, rok, left, out = self.run_({W: 'CBox::Items'}, [W], {W: [(X, T)]}, {(X, T): {W}}, tch=(add, DEL))
        self.assertEqual((keep, rok, left, out), ([add, DEL], [], [], ''))
    def test_renamed_is_no_delete(self):
        keep, rok, left, out = self.run_({'00403000': 'CBox::Items'}, [], {'00403000': [(X, T)]}, {}, tch=(), renamed=((X, T),))
        self.assertEqual((keep, rok), ([], [])); self.assertEqual(len(left), 1); self.assertEqual(out, '')
if __name__ == '__main__': unittest.main()
