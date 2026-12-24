#!/usr/bin/env python3
"""respell_batch.including_rows / parentless: landed rows whose own text the kit leaves alone, but whose file compiles a source the kit changes, join the
kit as owners (first case 0x0122A790, the exit destructor that includes 0x01224100's file). No compiler. Run: python3 test_including_rows.py [-v]"""
import os, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, os.path.abspath(os.path.join(HERE, '..', '..', '..'))); sys.dont_write_bytecode = True
import respell_batch as RB   # noqa: E402
import naming_status as NS   # noqa: E402
PRE = 'rebuild/src/compiled/'; INC = '#include "../src/compiled/%s"\n'
S = {'01224100': '01/22/Log_init_01224100.cpp', '0122a790': '01/22/Log_exit_0122a790.cpp', '009a3460': '00/9a/Read_009a3460.cpp', '00401630': '00/40/Dtor_00401630.cpp',
     '00415c30': '00/41/Fold_00415c30.cpp', '00d00010': '00/d0/Unwind_00d00010.cpp', '00500000': '00/50/Other_00500000.cpp', '00500010': '00/50/Second_00500010.cpp'}
T = {'01224100': 'int LogFile;\n', '0122a790': '// Leaf: _$E2\n' + INC % S['01224100'], '009a3460': 'void Read() {}\n', '00401630': INC % S['009a3460'],
     '00415c30': INC % S['009a3460'] + 'void Fold() { Read(); }\n', '00d00010': '// EH unwind funclet @ 0x00D00010 (parent @ 0x009A3460)\n' + INC % S['009a3460'],
     '00500000': '// ' + INC % S['009a3460'] + 'int x;\n', '00500010': INC % S['00401630']}
class Base(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.TemporaryDirectory(); self.old = NS.P, NS._INCLUDERS.copy(); NS._INCLUDERS.clear(); NS.P = lambda *a: os.path.join(self.d.name, *a)
        for a, s in S.items():
            f = os.path.join(self.d.name, PRE, s); os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'w').write(T[a])
        self.ent = {a: {'Address': a, 'Source': s} for a, s in S.items()}
    def tearDown(self): NS.P = self.old[0]; NS._INCLUDERS.clear(); NS._INCLUDERS.update(self.old[1]); self.d.cleanup()
    def rows(self, changed, kit): return RB.including_rows([PRE + S[a] for a in changed], kit, self.ent, self.ent, T.get)
class Including(Base):
    def test_thin_row_joins(self): self.assertEqual(self.rows(['01224100'], ['01224100']), {'0122a790': [PRE + S['01224100']]})
    def test_thin_fold_and_through_another(self): self.assertEqual(list(self.rows(['009a3460'], ['009a3460'])), ['00401630', '00415c30', '00500010'])
    def test_funclet_row_does_not(self): self.assertNotIn('00d00010', self.rows(['009a3460'], ['009a3460']))
    def test_commented_include_does_not(self): self.assertNotIn('00500000', self.rows(['009a3460'], ['009a3460']))
    def test_row_of_the_kit_is_not_named_twice(self): self.assertEqual(list(self.rows(['009a3460', '00401630'], ['009a3460', '00401630'])), ['00415c30', '00500010'])
    def test_two_changed_sources(self): self.assertEqual(self.rows(['009a3460', '00401630'], ['009a3460', '00401630'])['00500010'], sorted([PRE + S['00401630'], PRE + S['009a3460']]))
    def test_nothing_includes_it(self): self.assertEqual(self.rows(['00500000'], ['00500000']), {})
    def test_changed_test_only(self): self.assertEqual(RB.including_rows(['rebuild/tests/01/22/Log_init_01224100_test.cpp'], ['01224100'], self.ent, self.ent, T.get), {})
class Parentless(unittest.TestCase):
    A = {PRE + s: a for a, s in S.items()}
    def test_parent_proved(self): self.assertEqual(RB.parentless({'0122a790': [PRE + S['01224100']]}, self.A, ['01224100']), [])
    def test_parent_went_back(self): self.assertEqual(RB.parentless({'0122a790': [PRE + S['01224100']]}, self.A, ['009a3460']), ['0122a790'])
    def test_one_of_two_left(self): self.assertEqual(RB.parentless({'00500010': [PRE + S['00401630'], PRE + S['009a3460']]}, self.A, ['009a3460']), [])
if __name__ == '__main__': unittest.main()
