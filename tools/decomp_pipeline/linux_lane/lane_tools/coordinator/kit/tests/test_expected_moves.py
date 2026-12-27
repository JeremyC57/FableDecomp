#!/usr/bin/env python3
"""test_expected_moves.py: the comparison of gate step 8 (the Python text inside land_check.sh) on small tracker dumps."""
import json, os, re, subprocess, sys, tempfile, unittest
SH = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'land_check.sh')
CODE = re.search(r"EXPECTED_MOVES\.tsv <<'PY' > \$L/tracker\.txt[^\n]*\n(.*?)\nPY\n", open(SH, encoding='utf-8').read(), re.S).group(1)
A = '012117a5'

class T(unittest.TestCase):
    def run8(self, before, after, lines):   # before / after: (status, spellings) of one row or None; a second row stays as it is
        with tempfile.TemporaryDirectory() as d:
            for f, r in (('b', before), ('a', after)):
                rec = {'00401000': dict(status='agree_pdb', n_spellings=1)}
                if r: rec[A] = dict(status=r[0], n_spellings=r[1])
                json.dump(rec, open(f'{d}/{f}', 'w'))
            open(f'{d}/e', 'w').write('address\tfrom\tto\n' + ''.join('\t'.join(l) + '\n' for l in lines))
            r = subprocess.run([sys.executable, '-c', CODE, f'{d}/b', f'{d}/a', f'{d}/e'], capture_output=True, text=True)
            self.assertNotIn('Traceback', r.stderr); return r.returncode == 0, r.stdout
    def test_moves(self):   # as before the change
        m = [(A, 'conflict', 'agree_pdb')]
        self.assertTrue(self.run8(('conflict', 1), ('agree_pdb', 1), m)[0]); self.assertTrue(self.run8(('conflict', 1), ('agree_pdb', 2), m)[0])
        self.assertIn('UNEXPECTED', self.run8(('conflict', 1), ('agree_pdb', 1), [])[1]); self.assertIn('UNEXPECTED', self.run8(('conflict', 1), ('agree_std', 1), m)[1])
        self.assertIn('MISSING', self.run8(('conflict', 1), ('conflict', 1), m)[1]); self.assertFalse(self.run8(('conflict', 1), ('conflict', 2), m)[0])
    def test_gain_needs_a_line(self): self.assertFalse(self.run8(('agree_std', 0), ('agree_std', 1), [])[0])
    def test_first_spelling(self):
        same = [(A, 'agree_std', 'agree_std')]
        self.assertTrue(self.run8(('agree_std', 0), ('agree_std', 1), same)[0])
        for b, a in ((0, 0), (0, 2), (1, 1), (1, 2), (1, 0)): self.assertIn('NOT A FIRST', self.run8(('agree_std', b), ('agree_std', a), same)[1])
        for b, a in ((('conflict', 0), ('conflict', 1)), (('conflict', 0), ('agree_std', 1)), (('agree_std', 0), ('conflict', 1)), (None, ('agree_std', 1)), (('agree_std', 0), None), (None, None)):
            self.assertFalse(self.run8(b, a, same)[0], (b, a))
        self.assertFalse(self.run8(None, None, [(A, '-', '-')])[0])

if __name__ == '__main__': unittest.main()
