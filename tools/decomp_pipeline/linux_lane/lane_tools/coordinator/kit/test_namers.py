#!/usr/bin/env python3
"""test_namers.py [N] (run from the tree's root): namers.py gives the same rows as the per-token greps it replaced (plus thin rows), for N tokens (default 12) of landed selves."""
import os, random, re, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import namers as N
bysrc = {}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(), re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if 'Address' in kv: bysrc.setdefault('rebuild/src/compiled/' + kv.get('Source', '-'), set()).add(kv['Address'].lower())
CPP = [tuple(re.match(r'(.*?):\s*#\s*include *[<"](?:[^">]*/)?([^">/]*)', l).groups()) for l in subprocess.run(['grep', '-roE', r'^\s*#\s*include *[<"][^">]*\.cpp[">]', 'rebuild/src/compiled'], capture_output=True, text=True).stdout.splitlines()]
def old(tok):
    g = lambda args: subprocess.run(['grep', '-rl'] + args, capture_output=True, text=True).stdout.split()
    hs = {os.path.basename(x) for x in g(['-w', tok, 'rebuild/include'])}; files = set(g(['-w', tok, 'rebuild/src/compiled']))
    while hs:
        more = {os.path.basename(x) for x in g(['-E', '#include *[<"]([^">]*/)?(%s)[">]' % '|'.join(re.escape(x) for x in sorted(hs)), 'rebuild/include'])}
        if more <= hs: break
        hs |= more
    if hs: files |= set(g(['-E', '#\\s*include *[<"]([^">]*/)?(%s)[">]' % '|'.join(re.escape(x) for x in sorted(hs)), 'rebuild/src/compiled']))
    while True:   # thin rows (2026-12-23): a source that includes the .cpp of a file found so far
        b = {os.path.basename(f) for f in files}; more = {f for f, c in CPP if c in b} - files
        if not more: break
        files |= more
    return set().union(*[bysrc.get(f, set()) for f in files]) if files else set()
n = int(sys.argv[1]) if len(sys.argv) > 1 else 12
ts = {t for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:] for t in re.findall(r'[?@]([A-Za-z_]\w+)(?=@)', l.split('\t')[1])}
random.seed(int(os.environ.get('SEED', '1'))); ts = sorted(random.sample(sorted(ts), n - 5)) + ['CCharString', 'C3DVector', 'CBaseClass', 'vector', 'NoSuchName_xyz']
t0 = time.time(); q = N.Namers(bysrc); q.prime(ts); new = {t: q(t) for t in ts}; t1 = time.time()
print('new method: %d tokens in %.1f s' % (len(ts), t1 - t0), flush=True)
with ThreadPoolExecutor(3) as ex: ref = dict(zip(ts, ex.map(old, ts)))
bad = [t for t in ts if new[t] != ref[t]]
for t in bad: print('DIFFERS', t, len(new[t]), len(ref[t]), sorted(new[t] ^ ref[t])[:6])
print('namers: %d tokens, %d rows named in all, new %.1f s, old %.1f s (3 at a time)' % (len(ts), sum(map(len, ref.values())), t1 - t0, time.time() - t1))
print('NAMERS_SAME' if not bad else 'NAMERS_DIFFER'); sys.exit(bool(bad))
