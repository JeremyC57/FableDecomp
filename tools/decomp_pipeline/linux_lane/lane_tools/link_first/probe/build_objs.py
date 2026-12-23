#!/usr/bin/env python3
"""build_objs.py <nworkers> [addr file]: compile every landed catalog row of $FABLE_ROOT into $LP/obj/<addr>.obj with its catalog flags/toolset
(drv.py's flag rule, verify_and_land's env / vc71() / row_defines), batching sources per (toolset, flags) into multi-file cl runs.
Thin rows (source is only #include of another row .cpp) are skipped: their parent's object is the TU. Writes $LP/rows.tsv.
With an address file only those rows are compiled; rows.tsv still lists all."""
import sys, os, re, json, hashlib, subprocess, collections, time
from concurrent.futures import ThreadPoolExecutor
NW = int(sys.argv[1]) if len(sys.argv) > 1 else 3
ONLY = set(open(sys.argv[2]).read().split()) if len(sys.argv) > 2 else None
ROOT = os.environ['FABLE_ROOT']; LP = os.environ['LP']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = LP + '/lvwork'
import verify_and_land as V
from crawl import purity
os.chdir(ROOT)
ps = open("rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
BASE = ["/O2", "/Oy", "/W3"]
INC = re.compile(r'#\s*include\s*"([^"]*src/compiled/[^"]*\.cpp)"')
rows = []; groups = collections.defaultdict(list); bysrc = {}
for a, kv in sorted(ent.items()):
    bysrc[kv["Source"].split('/')[-1]] = a
for a, kv in sorted(ent.items()):
    sp = "rebuild/src/compiled/" + kv["Source"]
    try: src0 = open(sp, encoding='utf-8').read()
    except OSError: rows.append((a, 'NO_SOURCE', '', '', '')); continue
    incs = INC.findall(src0)
    body = [l for l in src0.splitlines() if l.strip() and not l.strip().startswith('//') and not INC.search(l)]
    kind = 'row'
    if incs and not body: kind = 'thin'
    elif incs: kind = 'fat'
    if purity.classify(V.vc71(src0)) == 'toolchain_library': kind = 'library'
    parents = ','.join(bysrc.get(x.split('/')[-1], '?' + x.split('/')[-1]) for x in incs)
    fl = kv.get("CompilerFlags", "").split(); extra = [f for f in fl if f not in BASE] if fl else []
    if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
    want = kv.get("Compiler", "")
    flags = BASE + extra; flags = flags + V.row_defines(flags)
    rows.append((a, kind, want, ' '.join(flags), parents))
    if kind in ('thin', 'library'): continue
    groups[(want, tuple(flags))].append((a, V.vc71(src0)))
with open(LP + '/rows.tsv', 'w') as f:
    f.write('addr\tkind\ttoolset\tflags\tincludes\n'); f.writelines('\t'.join(r) + '\n' for r in rows)
objd = LP + '/obj'; os.makedirs(objd, exist_ok=True)
jobs = []
for gi, ((want, flags), lst) in enumerate(sorted(groups.items())):
    todo = [(a, s) for a, s in lst if (ONLY is None or a in ONLY) and not os.path.exists(f'{objd}/{a}.obj')]
    for i in range(0, len(todo), 60): jobs.append((gi, want, list(flags), todo[i:i + 60]))
# BUILD_ORDER=down: highest addresses first, over all flag groups (when something else compiles the same rows upwards)
if os.environ.get('BUILD_ORDER') == 'down': jobs.sort(key=lambda j: j[3][-1][0], reverse=True)
print(f'{sum(len(v) for v in groups.values())} objects in {len(groups)} flag groups; {sum(len(j[3]) for j in jobs)} to compile in {len(jobs)} batches', flush=True)
envs = {}
for want in set(g[0] for g in groups):
    V.use_toolset(want); envs[want] = (str(V.CL_EXE), V.toolset_env(V.env()))
V.use_toolset('')
log = open(LP + '/compile.log', 'a'); t0 = time.time(); done = [0]
def run(job):
    gi, want, flags, lst = job
    d = f'{LP}/src/g{gi}_{lst[0][0]}'; os.makedirs(d, exist_ok=True)
    for a, s in lst: open(f'{d}/{a}.cpp', 'w', encoding='utf-8').write(s)
    exe, e = envs[want]
    rsp = f'{d}/cl.rsp'
    open(rsp, 'w').write('\n'.join(['/nologo', '/c'] + flags + ['/Fo' + V.wpath(d) + '\\', '/Fd' + V.wpath(d) + '\\'] + ['"%s"' % V.wpath(f'{d}/{a}.cpp') for a, _ in lst]) + '\n')
    try:
        r = subprocess.run(([V.WINE] if V.WINE else []) + [exe, '@' + V.wpath(rsp)], capture_output=True, text=True, errors='replace', env=e, timeout=1800, cwd=d)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired: out = 'TIMEOUT'
    errs = [l for l in out.splitlines() if ' error ' in l or 'fatal error' in l]
    ok = 0
    for a, _ in lst:
        o = f'{d}/{a}.obj'
        if os.path.exists(o): os.replace(o, f'{objd}/{a}.obj'); ok += 1
    for f in os.listdir(d):
        try: os.unlink(f'{d}/{f}')
        except OSError: pass
    os.rmdir(d)
    done[0] += len(lst)
    log.write(f'{time.time()-t0:.0f}s batch g{gi} {len(lst)} ok {ok} ' + (' | '.join(e[:200] for e in errs[:5])) + '\n'); log.flush()
    return ok
with ThreadPoolExecutor(NW) as ex:
    tot = sum(ex.map(run, jobs))
print(f'compiled {tot} in {time.time()-t0:.0f}s', flush=True)
