"""ppcache.py: remembers, per catalog row, what the preprocessed text of its source gave (orphan_check.py's cache key and its operator searches), so that a row whose
inputs did not change is not preprocessed again.

A record holds every file the preprocessor read (cpp -MD) with its sha1, the row's flags / toolset / command, and the results. It is used only when
  1. the flags, toolset and command are the same;
  2. every file read then has the same content now;
  3. no file whose base name is one the row includes was added to rebuild/include (or, other than a .cpp, to rebuild/src/compiled) since: such a file could win the include search.
Anything else, or an unreadable record, runs the preprocessor. Each run also repeats PPCACHE_VERIFY (default 25) of its used records in full, and a difference stops the run.
A record is not kept when a file it read was written since the run began (2026-12-26): its text and the hashes may then belong to two states of the tree.
Records: $PP_CACHE (default $S/pp_cache), one JSON file per row, newest KEEP records."""
import os, sys, json, hashlib, random, threading, tempfile, time
KEEP = 4
class Cache:
    def __init__(self, tree='.', d=None):
        self.t0 = time.time() - 0.05   # a file time is up to one clock tick old
        self.tree = os.path.abspath(tree); self.d = d or os.environ.get('PP_CACHE') or os.path.join(os.environ.get('S', ''), 'pp_cache'); os.makedirs(os.path.join(self.d, 'names'), exist_ok=True)
        self.sha = {}; self.names = {}; self.lock = threading.Lock(); self.hits = self.misses = 0; self.used = []
        l = []
        for base, cpp in (('rebuild/include', True), ('rebuild/src/compiled', False)):
            for r, _, fs in os.walk(os.path.join(self.tree, base)):
                rr = os.path.relpath(r, self.tree); l += [rr + '/' + f for f in fs if cpp or not f.endswith('.cpp')]
        self.now = set(l); t = '\n'.join(sorted(l)); self.fp = hashlib.sha1(t.encode()).hexdigest()
        p = os.path.join(self.d, 'names', self.fp)
        if not os.path.exists(p): self._write(p, t)
    def _write(self, p, t):
        fd, q = tempfile.mkstemp(dir=os.path.dirname(p)); os.write(fd, t.encode()); os.close(fd); os.replace(q, p)
    def filesha(self, p):   # p: relative to the tree, or absolute (the stub directory)
        s = self.sha.get(p)
        if s is None:
            try: s = hashlib.sha1(open(os.path.join(self.tree, p), 'rb').read()).hexdigest()
            except OSError: s = '-'
            self.sha[p] = s
        return s
    def added(self, fp):   # base names of the files added since the tree listing `fp`; None when that listing is gone
        if fp == self.fp: return frozenset()
        if fp not in self.names:
            try: old = set(open(os.path.join(self.d, 'names', fp)).read().split('\n')); self.names[fp] = frozenset(os.path.basename(x) for x in self.now - old)
            except OSError: self.names[fp] = None
        return self.names[fp]
    def load(self, a):
        try: return json.load(open(os.path.join(self.d, a + '.json')))
        except (OSError, ValueError): return []
    def find(self, a, ident):
        for r in self.load(a):
            try:
                if r['ident'] != ident or not r['deps']: continue
                ad = self.added(r['names'])
                if ad is None or (ad and ad & {os.path.basename(p) for p, _ in r['deps']}): continue
                if all(self.filesha(p) == s for p, s in r['deps']): return r
            except (KeyError, TypeError, ValueError): continue
        return None
    def written(self, p):   # since the run began; ctime, so a copy that keeps the old mtime counts too
        try: return os.stat(os.path.join(self.tree, p)).st_ctime >= self.t0
        except OSError: return True
    def save(self, a, rec):
        if any(self.written(p) for p, _ in rec['deps']): return
        with self.lock:
            l = [r for r in self.load(a) if (r.get('ident'), r.get('deps')) != (rec['ident'], rec['deps'])]
            self._write(os.path.join(self.d, a + '.json'), json.dumps([rec] + l[:KEEP - 1]))
def parse_deps(t):
    t = t.replace('\\\n', ' '); t = t.split(': ', 1)[1] if ': ' in t else ''; out = []; cur = ''; i = 0
    while i < len(t):
        c = t[i]
        if c == '\\' and i + 1 < len(t) and t[i + 1] in ' #\\': cur += t[i + 1]; i += 2; continue
        if c.isspace():
            if cur: out.append(cur); cur = ''
        else: cur += c
        i += 1
    return out + ([cur] if cur else [])
