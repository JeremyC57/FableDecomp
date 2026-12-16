# cached_scan.py <worktree> <removed.tsv> <out> : every landed row whose orphan_check cache entry (orphan_check.ppkey, read only) exists,
# scanned for the removed symbols still gone at the tip: defines (D) or references (U). Rows without an entry are listed as unscanned.
import sys, os, re, hashlib, subprocess, csv, collections
from concurrent.futures import ThreadPoolExecutor
WT, REM, OUT = sys.argv[1:4]; S = os.environ['S']; os.chdir(WT)
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
gone = collections.defaultdict(list)
for r in csv.DictReader(open(REM), delimiter='\t', quoting=csv.QUOTE_NONE):
    if r['at_tip'] == 'NONE': gone[r['symbol']].append(r['kit'])
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
STUB = S + '/tools1/size/stubinc'; INC = os.path.abspath('rebuild/include')
def pptext(a):
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    args = ['cpp', '-P', '-nostdinc', '-undef', '-D_MSC_VER=1310', '-D_M_IX86=600', '-D_WIN32', '-x', 'c++', '-I', INC, '-I', STUB, '-idirafter', INC, f]
    for _ in range(60):
        r = subprocess.run(args, capture_output=True, text=True, errors='replace'); m = re.search(r"fatal error: ([^:\n]+): No such file", r.stderr)
        if not m: break
        q = os.path.join(STUB, m.group(1).strip())
        if '..' in q: break
        os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'a').close()
    return ' '.join(r.stdout.split()).replace(os.path.abspath('.'), 'TREE')
def one(a):
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    if not os.path.exists(f): return a, None
    k = hashlib.sha1((pptext(a) + '\n##FLAGS##\n' + ent[a].get('CompilerFlags', '') + '\n' + f).encode()).hexdigest()
    p = f'{S}/orphan_cache/{a}.{k}.tsv'
    if not os.path.exists(p): return a, None
    hits = []
    for l in open(p, encoding='utf-8', errors='replace'):
        u, n = l.rstrip('\n').split('\t', 1); n = NA(n)
        if n in gone: hits.append((n, 'defines' if u == 'D' else 'references'))
    return a, hits
with ThreadPoolExecutor(2) as ex: res = list(ex.map(one, sorted(ent)))
uns = [a for a, h in res if h is None]
with open(OUT + '/CACHED_ORPHANS.tsv', 'w') as f:
    f.write('kit\tsymbol\trow\tuse\n')
    for a, h in res:
        for n, u in (h or []): f.write(f'{",".join(sorted(set(gone[n])))}\t{n}\t{a}\t{u}\n')
open(OUT + '/UNSCANNED.txt', 'w').write('\n'.join(uns) + '\n')
print('rows', len(res), 'scanned', len(res) - len(uns), 'unscanned', len(uns), 'hits', sum(len(h or []) for _, h in res))
