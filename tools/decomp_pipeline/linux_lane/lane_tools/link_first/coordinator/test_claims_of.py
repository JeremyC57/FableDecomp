#!/usr/bin/env python3
"""python3 test_claims_of.py : claims_of.py on small claims files."""
import contextlib, io, os, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode = True
import claims_of as C
H, R = 'rebuild/include/libpk/CX.h', 'rebuild/src/compiled/00/c1/CX_Tick_00c1c110.cpp'
def line(who, items, status='claimed', date='2026-12-22'): return '\t'.join((date, who, items, 'naming', status, 'KIT of ' + who))
class T(unittest.TestCase):
    def go(self, *files, f=(H, R)):
        with tempfile.TemporaryDirectory() as d:
            ps = [os.path.join(d, 'c%d' % i) for i in range(len(files))]
            for p, ls in zip(ps, files): open(p, 'w').write('date\taccount\titem\tkind\tstatus\tnote\n' + '\n'.join(ls) + '\n')
            l = os.path.join(d, 'l'); open(l, 'w').write('\n'.join(f) + '\n'); o = io.StringIO()
            with contextlib.redirect_stdout(o): r = C.main('B', l, *ps)
            return r, [x.split('\t')[0] for x in o.getvalue().splitlines()]
    def test_header_held(self): self.assertEqual(self.go([line('B', H)]), (1, [H]))
    def test_row_held_in_a_list(self): self.assertEqual(self.go([line('B', '00c1c000,00c1c110')]), (1, ['00c1c110']))
    def test_row_held_through_its_test(self): self.assertEqual(self.go([line('B', '0x00C1C110')], f=('rebuild/tests/00/c1/CX_Tick_00c1c110_test.cpp',)), (1, ['00c1c110']))
    def test_nothing_held(self): self.assertEqual(self.go([line('B', '00c1c111'), line('A', H)]), (0, []))
    def test_newer_line_of_the_other_account_wins(self): self.assertEqual(self.go([line('B', '00c1c110'), line('A', '00c1c110', date='2026-12-23')]), (0, []))
    def test_date_goes_before_place(self): self.assertEqual(self.go([line('A', H, date='2026-12-21'), line('B', H, date='2026-12-23'), line('A', H, date='2026-12-22')]), (1, [H]))
    def test_same_date_last_line_wins(self): self.assertEqual(self.go([line('A', H), line('B', H)])[0], 1); self.assertEqual(self.go([line('B', H), line('A', H)])[0], 0)
    def test_done_and_released_do_not_hold(self): self.assertEqual(self.go([line('B', H), line('B', H, 'done')])[0], 0); self.assertEqual(self.go([line('B', H), line('B', H, 'released')])[0], 0)
    def test_lines_only_the_other_branch_has(self): self.assertEqual(self.go([line('A', H)], [line('A', H), line('B', H)]), (1, [H]))
    def test_header_with_a_remark(self): self.assertEqual(self.go([line('B', H + ' (class CY under a new opt-in),00c1c110')]), (1, ['00c1c110', H]))
    def test_no_claims(self): self.assertEqual(self.go([])[0], 2)
if __name__ == '__main__': unittest.main()
