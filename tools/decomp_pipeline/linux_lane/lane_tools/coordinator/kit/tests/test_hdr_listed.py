#!/usr/bin/env python3
"""The strict header policy before the regrade: hdr_gate.py refused / as_head / listed (step 2b) and the HDR_AS_HEAD lines of handown.py (GEN_OPEN_1:
four rows with a local CString passed the pre-check and were refused in step 4). Run from the repository root."""
import json, os, subprocess, sys, tempfile, unittest
sys.dont_write_bytecode = True; KIT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, KIT)
import hdr_gate as G   # noqa: E402
HANDOWN = os.path.join(KIT, '..', '..', 'link_first', 'agent_tools', 'CX1', 'handown.py'); PIPE = os.path.join(KIT, '..', '..', '..', '..')
LOCAL = 'class CString { public:\n    char* m_p;\n};\n'; SHARED = '#include "engine/CString.h"\n'; W = 'SHARED_HEADER_AVAILABLE CString (engine/CString.h)'
P = lambda a: 'rebuild/src/compiled/00/x_%s.cpp' % a
class Refused(unittest.TestCase):
    def run_(self, texts, rows, hah=(), inc=None, pairs=frozenset()):
        return G.refused(rows, set(hah), lambda a: (texts[a], P(a), '') if a in texts else None,
                         lambda aa: {i for a in aa for i in (inc or {}).get(a, [])} - set(aa), pairs)
    A = '00c62c70'; B = '012164c0'
    def test_local_model_is_refused(self): self.assertEqual(self.run_({self.A: LOCAL}, [self.A]), {self.A: [W]})
    def test_listed_row_passes(self): self.assertEqual(self.run_({self.A: LOCAL}, [self.A], [self.A]), {})
    def test_shared_header_passes(self): self.assertEqual(self.run_({self.A: SHARED}, [self.A]), {})
    def test_class_without_header_passes(self): self.assertEqual(self.run_({self.A: LOCAL.replace('CString', 'CNoSuchClass_x')}, [self.A]), {})
    def test_includer_is_refused(self): self.assertEqual(self.run_({self.A: SHARED, self.B: LOCAL}, [self.A], (), {self.A: [self.B]}), {self.B: [W]})
    def test_listed_includer_of_a_strict_row(self): self.assertEqual(self.run_({self.A: SHARED, self.B: LOCAL}, [self.A], [self.B], {self.A: [self.B]}), {self.B: [W]})
    def test_includer_of_a_listed_row_is_not_strict(self): self.assertEqual(self.run_({self.A: LOCAL, self.B: LOCAL}, [self.A], [self.A], {self.A: [self.B]}), {})
    def test_cleanup_exception(self): self.assertEqual(self.run_({self.A: LOCAL}, [self.A], pairs={(self.A, 'CString')}), {})
    def test_library_stub_passes(self):
        old, G.V.purity.classify = G.V.purity.classify, lambda t: 'toolchain_library'
        try: self.assertEqual(self.run_({self.A: LOCAL}, [self.A]), {})
        finally: G.V.purity.classify = old
    def test_as_head(self):
        two = LOCAL + LOCAL.replace('CString', 'CEAXBuffer')
        self.assertEqual(G.as_head(LOCAL, LOCAL + '//\n', P(self.A), ''), (True, []))
        self.assertEqual(G.as_head(two, LOCAL, P(self.A), ''), (True, [])); self.assertEqual(G.as_head(LOCAL, SHARED, P(self.A), ''), (False, []))
        self.assertEqual(G.as_head(SHARED, LOCAL, P(self.A), ''), (False, [W])); self.assertFalse(G.as_head(LOCAL, two, P(self.A), '')[0])
class Leaves(unittest.TestCase):
    SYM = '?LoadSlave@CMaster@@QAEXPAX@Z'
    def run_(self, text, sym=SYM): return G.short_leaves({'00c4cab0': sym}, lambda a: (text, P(a), ''))
    def test_whole(self): self.assertEqual(self.run_('// x\n// Leaf: %s\n' % self.SYM), {})
    def test_cut_short(self): self.assertEqual(self.run_('// Leaf: ?LoadSlave@CMaster@@\n'), {'00c4cab0': '?LoadSlave@CMaster@@'})
    def test_missing(self): self.assertEqual(self.run_('// x\n'), {'00c4cab0': '(no line)'})
    def test_anonymous_namespace(self): self.assertEqual(self.run_('// Leaf: ?f@?A0x11111111@@YAXXZ\n', '?f@?A0x22222222@@YAXXZ'), {})
    def test_funclet(self): self.assertEqual(self.run_('// Grade: funclet block offset 0x8\n'), {})
class Tools(unittest.TestCase):
    """handown.py, then hdr_gate.py listed, in a small repository of three rows"""
    ROWS = {'00c00010': (LOCAL, LOCAL + '// new\n'), '00c00020': (LOCAL, SHARED), '00c00030': (SHARED, LOCAL)}   # as HEAD, cured, gained
    def test_chain(self):
        env = dict(os.environ, PYTHONPATH=os.path.abspath(PIPE), GIT_AUTHOR_NAME='t', GIT_AUTHOR_EMAIL='t@t', GIT_COMMITTER_NAME='t', GIT_COMMITTER_EMAIL='t@t')
        with tempfile.TemporaryDirectory() as d:
            w = lambda p, t: (os.makedirs(os.path.dirname(d + '/' + p), exist_ok=True), open(d + '/' + p, 'w').write(t))
            run = lambda *c: subprocess.run(c, cwd=d, env=env, capture_output=True, text=True)
            w('rebuild/build_candidates.ps1', '@(\n' + ''.join("    [pscustomobject]@{\n        Address = '%s'\n        Source = '00/x_%s.cpp'\n    }\n" % (a, a) for a in self.ROWS) + ')\n')
            w('rebuild/oracles/self_symbols.tsv', 'address\tsymbol\tgrade\tleaf\n' + ''.join('%s\t?f_%s@@YAXXZ\tMATCH\tf\n' % (a, a) for a in self.ROWS))
            w('k/HANDOWN.in', ''.join('%s\t?f_%s@@YAXXZ\t?f_%s@@YAXXZ\n' % (a, a, a) for a in self.ROWS)); os.mkdir(d + '/out')
            for a, (h, n) in self.ROWS.items(): w(P(a), h); w('k/src/%s.cpp' % a, n)
            run('git', 'init', '-q'); run('git', 'add', 'rebuild'); self.assertEqual(run('git', 'commit', '-qm', 'x').returncode, 0)
            r = run(sys.executable, HANDOWN, 'k', 'out'); self.assertEqual(r.returncode, 0, r.stderr)
            self.assertEqual(open(d + '/out/HDR_AS_HEAD.txt').read(), '00c00010\n'); self.assertIn('00c00030: GAINS ' + W, r.stdout)
            for a, (h, n) in self.ROWS.items(): w(P(a), '// Leaf: ?f_%s@@YAXXZ\n' % a + n)
            listed = lambda rows: (w('rows.txt', '\n'.join(rows)), run(sys.executable, os.path.join(KIT, 'hdr_gate.py'), 'listed', 'out', 'rows.txt'))[1]
            r = listed(['00c00010', '00c00020']); self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
            r = listed(list(self.ROWS)); self.assertEqual(r.returncode, 1); self.assertIn('HEADER_POLICY 00c00030: ' + W, r.stdout)
            w(P('00c00020'), '// Leaf: ?f_00c00020@@\n' + SHARED); r = listed(['00c00010', '00c00020']); self.assertEqual(r.returncode, 1); self.assertIn('LEAF_MISMATCH 00c00020', r.stdout)
            os.remove(d + '/out/HDR_AS_HEAD.txt'); r = listed(['00c00010', '00c00020']); self.assertEqual(r.returncode, 1, r.stderr); self.assertIn('HEADER_POLICY 00c00010', r.stdout)
if __name__ == '__main__': unittest.main(warnings='ignore')
