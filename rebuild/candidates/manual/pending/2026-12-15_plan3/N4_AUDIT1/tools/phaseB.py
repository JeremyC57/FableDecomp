# phaseB.py <worktree> <out> : per graded row, find its defined/undefined symbol list: orphan_check's cache key (gcc cpp text + catalog
# flags + source path, orphan_check.ppkey) in $S/orphan_cache (read only), else the lane drv .du file. Writes out/du_src.tsv
# (row, source of the D list: orphan_cache|lane|none) and out/need_compile.txt.
import sys, os, re, hashlib, subprocess
from concurrent.futures import ThreadPoolExecutor
WT, OUT = sys.argv[1:3]; S = os.environ['S']; os.chdir(WT)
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
def ppkey(a):
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    return hashlib.sha1((pptext(a) + '\n##FLAGS##\n' + ent[a].get('CompilerFlags', '') + '\n' + f).encode()).hexdigest()
rows = [l.split()[0] for l in open(OUT + '/graded_rows.txt') if l.strip()]
OC = S + '/orphan_cache'; LC = S + '/tools1/size/lane/cache'
def one(a):
    try: k = ppkey(a)
    except Exception: return a, 'none', ''
    p = f'{OC}/{a}.{k}.tsv'
    if os.path.exists(p): return a, 'orphan_cache', p
    try: h = hashlib.sha1(open('rebuild/src/compiled/' + ent[a]['Source'], 'rb').read()).hexdigest()
    except OSError: h = ''
    p = f'{LC}/{a}.{h}.du'
    if os.path.exists(p): return a, 'lane', p
    return a, 'none', ''
with ThreadPoolExecutor(3) as ex: res = list(ex.map(one, rows))
with open(OUT + '/du_src.tsv', 'w') as f: f.write(''.join(f'{a}\t{s}\t{p}\n' for a, s, p in res))
need = [a for a, s, p in res if s == 'none']
open(OUT + '/need_compile.txt', 'w').write('\n'.join(need) + '\n')
import collections; print(collections.Counter(s for _, s, _ in res))
