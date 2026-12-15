# fw.py <worker> <nworkers> : full-link census worker. Compiles every landed catalog row of FABLE_ROOT once, as the grader does
# (census/drv.py's path: verify_and_land.parity_of with the row's toolset, catalog flags and the census sweep overrides), and keeps the
# object as $FL/obj/<addr>.obj. Thin rows (a source that only includes another row's source: Option S members, EH funclets) and
# toolchain-library stubs get no object of their own. One line per row in $FL/logs/rows_<w>.tsv: address, outcome, note.
import sys, os, re, json, shutil, time, traceback
W, NW = int(sys.argv[1]), int(sys.argv[2])
ROOT = os.environ['FABLE_ROOT']; FL = os.environ['FL']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = f'{FL}/work/w{W}'
os.environ.pop('LANDVERIFY_STRICT_LEAF', None); os.environ.pop('LANDVERIFY_STRICT_HEADERS', None)
import verify_and_land as V
from crawl import purity
import subprocess
def run_tool(exe, args, e, _t=180):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd, 124, "", "timeout")
V.run_tool = run_tool
os.chdir(ROOT)
ps = open("rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
cat = {}
for l in open("rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]:
    q = l.split("\t"); cat[q[0].lower()] = q
OVR = json.load(open(os.environ['CENSUS_OVERRIDE'])) if os.environ.get('CENSUS_OVERRIDE') else {}
BASE = ["/O2", "/Oy", "/W3"]
THIN = re.compile(r'^\s*#\s*include\s*"\.\./src/compiled/[^"]+"\s*$')
addrs = sorted(ent); mine = [a for i, a in enumerate(addrs) if i % NW == W]
e = V.env(); active = None; out = open(f'{FL}/logs/rows_{W}.tsv', 'a'); t0 = time.time(); n = 0
for a in mine:
    o = f'{FL}/obj/{a}.obj'
    if os.path.exists(o): continue
    kv = ent[a]; sp = "rebuild/src/compiled/" + kv["Source"]; res, note = '', ''
    try:
        src0 = open(sp, encoding='utf-8').read()
        code = [l for l in re.sub(r'/\*.*?\*/', '', src0, flags=re.S).splitlines() if l.strip() and not l.strip().startswith('//')]
        if code and all(THIN.match(l) for l in code): res = 'THIN'; note = code[0].strip()
        else:
            m = re.search(r"^//\s*Leaf:\s*(\S+)", src0, re.M); q = cat.get(a)
            if not q: raise RuntimeError('no oracle row')
            leaf = m.group(1) if m else q[1].rsplit('::', 1)[-1]
            fl = kv.get("CompilerFlags", "").split(); extra = [f for f in fl if f not in BASE] if fl else []
            if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
            want = kv.get("Compiler", "")
            if want != active: V.use_toolset(want); active = want
            src = V.vc71(src0); ov = OVR.get(a)
            if ov:
                if ov.get('pragma'): src = ov['pragma'] + '\n' + src
                extra = extra + ov.get('flags', [])
            if purity.classify(src) == "toolchain_library": res = 'LIBRARY'
            else:
                work = V.shard_directory(V.WORK_ROOT, a, leaf=True); work.mkdir(parents=True, exist_ok=True)
                st, built, sec = V.parity_of(src, a, leaf, bytes.fromhex(q[3]), work, e, extra=extra)
                ob = work / f"{a}.obj"
                if ob.exists(): shutil.copy(ob, o + '.tmp'); os.replace(o + '.tmp', o); res = 'OBJ'; note = st
                else: res = 'NO_OBJECT'; note = st
                shutil.rmtree(work, ignore_errors=True)
    except Exception as x:
        res = 'EXC'; note = f'{type(x).__name__}: {str(x).splitlines()[0][:200] if str(x) else ""}'
    out.write(f'{a}\t{res}\t{note}\n'); out.flush(); n += 1
    if n % 200 == 0: print(f'{time.time()-t0:.0f}s {n}/{len(mine)}', flush=True)
print(f'DONE {time.time()-t0:.0f}s {n}', flush=True)
