#!/usr/bin/env python3
"""strongdef_check: U(x) follows a chain of thin rows to the unit that is compiled (first case 0x012164E0 -> 0x00C698D0 -> 0x00C6A650, kit B_REVERB_3A).
Reads the function out of the script, because the script runs on import. No compiler. Run: python3 test_strongdef_chain.py"""
import os, re, unittest
SRC = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'strongdef_check.py'), encoding='utf-8').read()
def U(unitof):
    g = {'unitof': unitof}; exec(re.search(r'^def U\(x\):.*?^    return x$', SRC, re.M | re.S).group(0), g); return g['U']
class T(unittest.TestCase):
    def test_own_unit(self): self.assertEqual(U({})('00c6a650'), '00c6a650')
    def test_one_step(self): self.assertEqual(U({'00c698d0': '00c6a650'})('00c698d0'), '00c6a650')
    def test_chain(self):
        u = U({'012164e0': '00c698d0', '00c698d0': '00c6a650'}); self.assertEqual(u('012164e0'), '00c6a650'); self.assertEqual(u('012164e0'), u('00c698d0'))
    def test_other_unit_stays_apart(self):
        u = U({'012164e0': '00c698d0', '00c698d0': '00c6a650', '00aaaaaa': '00bbbbbb'}); self.assertNotEqual(u('012164e0'), u('00aaaaaa'))
    def test_self_and_cycle_end(self):
        self.assertEqual(U({'a': 'a'})('a'), 'a'); self.assertIn(U({'a': 'b', 'b': 'a'})('a'), ('a', 'b'))
if __name__ == '__main__': unittest.main()
