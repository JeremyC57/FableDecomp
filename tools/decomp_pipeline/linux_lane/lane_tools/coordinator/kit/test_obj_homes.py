#!/usr/bin/env python3
"""test_obj_homes.py: the verdicts of obj_homes.judge. Run: python3 test_obj_homes.py"""
import os, sys, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import obj_homes as O
class T(unittest.TestCase):
    def test_judge(self):
        j = lambda b, p={}, n={}: O.judge('?f@@X', {'?f@@X': b} if b else {}, p, n)
        self.assertEqual(j({})[0], 'NONE')
        self.assertEqual(j({'Ego_r': {'a.obj'}})[0], 'LOOK')
        self.assertEqual(j({'Ego_r': {'a.obj'}, 'FableWin': {'a.obj'}})[0], 'LOOK')
        self.assertEqual(j({'Ego_r': {'a.obj'}, 'FableWin': {'b.obj'}})[0], 'INLINE')
        self.assertEqual(j({'Ego_r': {'a.obj'}}, {'f': {'Ego_d': {'b.obj'}}}, {'f': {'?f@@X'}})[0], 'INLINE')
        self.assertEqual(j({'Ego_r': {'a.obj'}}, {'f': {'Ego_d': {'b.obj'}}}, {'f': {'?f@@X', '?f@@Y'}})[0], 'LOOK')   # overloaded: Ego_d has no say
    def test_obj(self): self.assertEqual(O.obj('FableLib\\debug\\TC_X.obj'), 'tc_x.obj')
if __name__ == '__main__': unittest.main()
