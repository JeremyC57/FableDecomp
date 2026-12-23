"""namers.py (2026-12-22): which catalog rows name a function or class, for orphan_check.py and strongdef_check.py.

The rows whose source names a token, or includes (directly or through other headers) a header under rebuild/include that names it, or includes the .cpp of
such a row (thin rows, 2026-12-23). Both checks used to run
`grep -r` over the 59,000 sources and 3,400 headers several times for every token. Here one grep reads the include lines and one grep finds all the tokens of
a call, so prime(all tokens) followed by namers(tok) reads the tree twice in total. The answers are the old ones (test_namers.py compares them with the greps)."""
import collections, os, re, subprocess, tempfile
SRC, INC = 'rebuild/src/compiled', 'rebuild/include'
class Namers:
    def __init__(self, bysrc):
        self.bysrc = bysrc; self.files = {}; self.graph = None; self.done = {}   # token -> files that name it; include graph; token -> rows
    def _run(self, args):
        r = subprocess.run(['grep'] + args, capture_output=True, text=True, errors='replace')
        if r.returncode > 1: raise SystemExit('namers: grep failed: ' + r.stderr[-300:])   # an unreadable tree must not look like "no candidates"
        return r.stdout.splitlines()
    def _graph(self):
        """{header basename: files that include it}, headers and sources apart; the two patterns are the old ones ('#include' / '#  include')"""
        if self.graph is None:
            self.graph = (collections.defaultdict(set), collections.defaultdict(set))
            for g, d, rx in ((self.graph[0], INC, r'#include *[<"]([^">]*)[">]'), (self.graph[1], SRC, r'#\s*include *[<"]([^">]*)[">]')):
                r_ = re.compile(rx)
                for l in self._run(['-raHE', '--null', r'#\s*include *[<"][^">]*[">]', d]):
                    f, _, t = l.partition('\0')
                    for m in r_.finditer(t): g[m.group(1).rsplit('/', 1)[-1]].add(f)
        return self.graph
    def prime(self, toks):
        """find all of toks in one pass over the tree"""
        todo = sorted({t for t in toks if t not in self.files})
        if not todo: return
        for t in todo: self.files[t] = set()
        fd, p = tempfile.mkstemp(); os.close(fd); open(p, 'w').write(''.join(t + '\n' for t in todo))
        try:
            for l in self._run(['-raoHwF', '--null', '-f', p, SRC, INC]):
                f, _, t = l.partition('\0')
                if t in self.files: self.files[t].add(f)
        finally: os.unlink(p)
    def __call__(self, tok):
        if tok in self.done: return self.done[tok]
        self.prime([tok]); fs = self.files[tok]; gh, gs = self._graph()
        hs = {os.path.basename(f) for f in fs if f.startswith(INC + '/')}; files = {f for f in fs if f.startswith(SRC + '/')}; new = set(hs)
        while new:
            new = {os.path.basename(f) for h in new for f in gh.get(h, ())} - hs; hs |= new
        for h in hs: files |= gs.get(h, set())
        new = files   # a thin row (an EH funclet, a second function of one unit) only includes another row's .cpp: it names what that file names
        while new:
            new = set().union(*[gs.get(os.path.basename(f), set()) for f in new]) - files; files |= new
        self.done[tok] = set().union(*[self.bysrc.get(f, set()) for f in files]) if files else set()
        return self.done[tok]
