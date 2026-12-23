#!/usr/bin/env python3
"""land_check.sh onetu and lnk_gained.py follow OPTION_S.tsv through every step (first case: funclet row 0x012164E0 -> thin row 0x00C698D0 -> unit 0x00C6A650,
kit B_REVERB_3A). No compiler, no linker: onetu is read out of the script, lnk_gained.py reads two short logs. Run: python3 test_lnk_chain.py"""
import os, re, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
OPT = 'thin\tparent\n012164e0\t00c698d0\n00c698d0\t00c6a650\n'
SYM = '?Destroy@CFloatReverbDspEngine@@QAEXXZ'
line = lambda x, y: '%s.obj : error LNK2005: "public: void __thiscall CFloatReverbDspEngine::Destroy(void)" (%s) already defined in %s.obj\n' % (x, SYM, y)
def put(p, t):
    with open(p, 'w') as f: f.write(t)
def gained(new, head, opt=OPT):
    with tempfile.TemporaryDirectory() as d:
        P = [os.path.join(d, n) for n in ('new.log', 'head.log', 'OPTION_S.tsv')]
        for p, t in zip(P, (new, head, opt)): put(p, t)
        r = subprocess.run([sys.executable, os.path.join(HERE, 'lnk_gained.py')] + P, capture_output=True, text=True); assert not r.stderr, r.stderr
        return r.stdout.split('\n')[:-1]
def onetu(rows, opt=OPT):
    with open(os.path.join(HERE, 'land_check.sh'), encoding='utf-8') as f: src = f.read()
    py = re.search(r"^onetu\(\) \{ python3 - [^\n]*<<'PY'\n(.*?)^PY$", src, re.M | re.S).group(1)
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, 'OPTION_S.tsv'); put(p, opt)
        r = subprocess.run([sys.executable, '-', p, 'L'] + rows, input=py, capture_output=True, text=True, timeout=30); assert not r.returncode, r.stderr
        return [os.path.basename(x)[:-4] for x in r.stdout.split()]
class T(unittest.TestCase):
    def test_one_object_for_the_chain(self): self.assertEqual(len(onetu(['012164e0', '00c698d0', '00c6a650'])), 1)
    def test_unit_outside_the_rows(self): self.assertEqual(len(onetu(['012164e0', '00c698d0'])), 1)
    def test_other_units_stay(self): self.assertEqual(sorted(onetu(['012164e0', '00c698d0', '00aaaaaa', '00bbbbbb'])[1:]), ['00aaaaaa', '00bbbbbb'])
    def test_circle_ends(self): self.assertTrue(onetu(['00aaaaaa', '00bbbbbb'], 'thin\tparent\n00aaaaaa\t00bbbbbb\n00bbbbbb\t00aaaaaa\n'))
    def test_same_unit_is_no_new_definer(self): self.assertEqual(gained(line('00aaaaaa', '012164e0'), line('00aaaaaa', '00c6a650')), [])
    def test_a_real_second_definer_counts(self): self.assertTrue(gained(line('00aaaaaa', '012164e0') + line('00bbbbbb', '012164e0'), line('00aaaaaa', '00c6a650')))
    def test_a_new_clash_counts(self): self.assertTrue(gained(line('00aaaaaa', '012164e0'), ''))
if __name__ == '__main__': unittest.main()
