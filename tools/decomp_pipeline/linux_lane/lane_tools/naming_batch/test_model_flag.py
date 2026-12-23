#!/usr/bin/env python3
"""test_model_flag.py: unit tests of respell_batch --model (class tables of the script classes, 2026-12-23): a row whose edit changes only
what a local class declares respells nothing, so it has no kit pair.
  M1  read_model: header and further columns allowed; a first column that is no address is refused
  M2  pairless: a row in --model is not reverted for having no pair; a row outside it is, as before; a changed header and NUMBER_SYMBOL.tsv
      keep their own exemption
  M3  the proof of such a row: its unchanged self is its own pair (leafeq_plan), and the real kit/leafeq.py passes an object whose class table
      changed and refuses one whose own function changed (bytes, or a call target) - also for a row in --model
  M4  the build wiring (static checks): the revert goes through pairless, --model never skips the proof
Synthetic COFF objects; no compiler. Run: python3 test_model_flag.py [-v]"""
import os, subprocess, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.dont_write_bytecode = True
import test_pk_debt_flag as T   # noqa: E402  its synthetic COFF writer; it also changes to the repo root
RB = T.RB; SELF = '??_GCGhost@CQ_Script@NScript@@UAEPAXI@Z'; TABLE = '??_7CGhost@CQ_Script@NScript@@6B@'
def tu(name, slots, raw=b'\x90' * 8, call='??1CGhost@CQ_Script@NScript@@UAE@XZ'):
    return T.obj(name, [dict(name='.text', leaf=SELF, raw=raw, relocs=[call]), dict(name='.rdata', leaf=TABLE, raw=b'\0' * 4 * len(slots), relocs=slots)])
S0 = ['?Init@CEntityScriptBase@@UAEXXZ', SELF]; S1 = ['?Init@CGhost@CQ_Script@NScript@@EAEXXZ', SELF]

class Model(unittest.TestCase):
    def w(self, text):
        p = os.path.join(T.TMP, 'model_%d.tsv' % abs(hash(text))); open(p, 'w').write(text); return p
    def test_M1(self):
        self.assertEqual(RB.read_model(self.w('row\tgroup\n00CF88C0\tG04\n0x00cfbdd0\n\n')), ({'00cf88c0', '00cfbdd0'}, ''))
        self.assertIn('line 2', RB.read_model(self.w('row\nCGhost\n'))[1])
    def test_M2(self):
        self.assertTrue(RB.pairless('00cf88c0', set(), {}, {'00cf88c0'}))
        self.assertFalse(RB.pairless('00cfbdd0', set(), {}, {'00cf88c0'}))
        self.assertFalse(RB.pairless('00cfbdd0', set(), {}, set()))
        self.assertTrue(RB.pairless('00cfbdd0', {'00cfbdd0'}, {}, set())); self.assertTrue(RB.pairless('00cfbdd0', set(), {'00cfbdd0': []}, set()))
    def test_M3(self):
        self.assertEqual(RB.leafeq_plan([], SELF, True), ((SELF, SELF), [])); self.assertEqual(RB.leafeq_plan([], SELF), (None, []))
        mp = os.path.join(T.TMP, 'model.map'); open(mp, 'w').write('old\tnew\n')
        run = lambda new: subprocess.run([sys.executable, os.path.join(RB.KT, 'leafeq.py'), '--retail-addr', '00cf88c0', head, new, SELF, SELF, mp], capture_output=True, text=True)
        head = tu('m_head.obj', S0); r = run(tu('m_slots.obj', S1)); self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        for bad in (tu('m_bytes.obj', S1, raw=b'\x90' * 7 + b'\xc3'), tu('m_call.obj', S1, call='??1CEntityScriptBase@@UAE@XZ')):
            r = run(bad); self.assertNotEqual(r.returncode, 0); self.assertIn('FAIL', r.stdout)
    def test_M4(self):
        t = open(os.path.join(HERE, 'respell_batch.py')).read()
        self.assertIn("ap.add_argument('--model', default='')", t)
        self.assertEqual(t.count("if not mp and not pairless(o, eqd, num, model): revert("), 1)
        self.assertIn("if o in num or o in model: selfm, calls = leafeq_plan(mp, _hs, True)", t)
        body = t[t.index('        # 3. proof\n'):t.index('        ok.append(o)\n        for x, p, ln in mp:')]
        self.assertEqual(body.count('in model'), 1)   # between the proof and the acceptance --model is asked once: for the pair, never to pass a failure

if __name__ == '__main__':
    unittest.main()
