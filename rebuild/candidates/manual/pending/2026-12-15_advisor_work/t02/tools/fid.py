# fid.py <addr_file> : census-fidelity worker (advisor t01, a copy of the census worker 2026-12-14_full_census/tools/drv.py).
# Differences from drv.py: one worker; the cache, work and log dirs are under $FID_DIR (never the census cache); an existing entry is
# recompiled, not skipped; objects of the FID_KEEP rows (all rows when unset) are kept, and `addr<TAB>leaf<TAB>object` lines go to $FID_DIR/objects.tsv (for pk_all / vtgate2).
# Original header: residual-binder census worker. Compiles every landed catalog row (or the rows in addr_file)
# once with its catalog flags/toolset (verify_and_land.parity_of, as the grader) and reads the graded function's relocations as
# (symbol, retail target) pairs (reloc_identity.check with the built bytes, as the lander's record_bindings does). EH funclet rows: the
# relocations inside the graded $L slice (the grader skips its reloc check there; tagged F). Cache: cache/<addr>.<sha1(src)>.tsv
# first line `#\t<status>\t<kind>\t<note>`, then `symbol\ttarget` lines. Objects are deleted once read.
import sys, os, re, json, hashlib, struct, io, contextlib, traceback, time
W, NW = 0, 1
ROOT = os.environ['FABLE_ROOT']; S = os.environ['S']; C = os.environ['FID_DIR']
for _d in ('cache', 'work', 'logs'): os.makedirs(C + '/' + _d, exist_ok=True)
OBJS = open(C + '/objects.tsv', 'a')
KEEP = set(open(os.environ['FID_KEEP']).read().split()) if os.environ.get('FID_KEEP') else None   # rows whose objects are kept (the rest are deleted once read)
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
TAG = os.environ.get('CENSUS_TAG', '') + str(W)
os.environ['LANDVERIFY_WORK'] = f'{C}/work/w{TAG}'
os.environ.pop('LANDVERIFY_STRICT_LEAF', None); os.environ.pop('LANDVERIFY_STRICT_HEADERS', None)
import verify_and_land as V, reloc_identity as R
from crawl import purity
from pathlib import Path
import subprocess
def run_tool(exe, args, e, _t=180):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd, 124, "", "timeout")
V.run_tool = run_tool
os.chdir(ROOT)
ps = open("rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
cat = {}
for l in open("rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]:
    q = l.split("\t"); cat[q[0].lower()] = q
BASE = ["/O2", "/Oy", "/W3"]
OPS = {"operator=": "??4", "operator==": "??8", "operator!=": "??9", "operator[]": "??A", "operator()": "??R",
       "operator<": "??M", "operator new": "??2", "operator delete": "??3", "operator new[]": "??_U",
       "operator delete[]": "??_V", "operator+=": "??Y", "operator-=": "??Z", "operator->": "??C"}
def mangled_leaf(leafname, mod):   # recheck.py
    cls = mod.rsplit("::", 1)[-1]
    def head(n): return ("?$" + n.split("<")[0]) if "<" in n else n
    if leafname.startswith("~"): return "??1" + head(leafname[1:]) + "@"
    if leafname == cls or (leafname.split("<")[0] == cls.split("<")[0] and mod != "_global"): return "??0" + head(cls) + "@"
    if leafname in OPS and mod != "_global": return OPS[leafname] + head(cls) + "@"
    return leafname
addrs = [l.split()[0].lower() for l in open(sys.argv[1]) if l.strip()]
mine = [a for i, a in enumerate(addrs) if i % NW == W]
e = V.env(); active = None
OVR = json.load(open(os.environ['CENSUS_OVERRIDE'])) if os.environ.get('CENSUS_OVERRIDE') else {}
log = open(f'{C}/logs/w{TAG}.log', 'a'); t0 = time.time(); n = 0
def funclet_pairs(obj, a, retail, off, built):
    """relocations of the $L slice the grader compared (funclet_extractor picks block + offset)"""
    out = subprocess.run([V.OBJDUMP, "-dr", "-w", str(obj)], capture_output=True, text=True).stdout
    ext = V.funclet_extractor(off, len(retail), retail)
    blk, sec, lab, o = ext(obj, "")
    pairs = []; bl = list(R._blocks(out))
    hit = [(bsec, start) for bsec, start, name, ln, rel in bl if name == lab]
    if not hit: raise RuntimeError('funclet label block not found: ' + lab)
    sec0, s0 = hit[0]
    # objdump splits the $L contribution at every label, so the slice can lie in a later block of the same section:
    # read the relocations of every block of that section by section offset
    for bsec, start, name, ln, rel in bl:
        if bsec != sec0: continue
        for ro, k, s in rel:
            off = ro - s0 - o
            if not (0 <= off and off + 4 <= len(retail)): continue
            if s.startswith(R.SKIP_PREFIXES): continue
            pairs.append((s, R.retail_target(int(a, 16), off, k, retail, built)))
    return pairs
for a in mine:
    kv = ent[a]; sp = "rebuild/src/compiled/" + kv["Source"]
    try: raw = open(sp, 'rb').read()
    except OSError: raw = b''
    h = hashlib.sha1(raw).hexdigest(); cp = f'{C}/cache/{a}.{h}.tsv'
    n += 1
    status, kind, note, pairs, selfsym = '', 'N', '', [], ''
    try:
        if a not in cat: raise RuntimeError('no oracle row')
        src0 = raw.decode('utf-8'); q = cat[a]; name = q[1]
        mod, leafname = name.rsplit("::", 1) if "::" in name else ("_global", name)
        m = re.search(r"^//\s*Leaf:\s*(\S+)", src0, re.M)
        leaf = m.group(1) if m else mangled_leaf(leafname, mod)
        fl = kv.get("CompilerFlags", "").split(); extra = [f for f in fl if f not in BASE] if fl else []
        if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
        want = kv.get("Compiler", "")
        if want != active: V.use_toolset(want); active = want
        src = V.vc71(src0); retail = bytes.fromhex(q[3])
        ov = OVR.get(a)
        if ov:   # the pragma / extra flag set verify_and_land's sweep needed for this row (vland --recheck-landed), applied as vland does
            if ov.get('pragma'): src = ov['pragma'] + '\n' + src
            extra = extra + ov.get('flags', [])
            note = ('SWEEP ' + (ov.get('pragma', '') + ' ' + ' '.join(ov.get('flags', []))).strip()) if (ov.get('pragma') or ov.get('flags')) else \
                   'FUNCLET_PROBE graded as an EH funclet slice (recheck.py/vland grade it whole: catalog name lacks Unwind@, source lacks the funclet block offset line)'
        if purity.classify(src) == "toolchain_library": status = 'LIBRARY'
        else:
            fo = re.search(r"funclet block offset (0x[0-9a-fA-F]+|\d+)", src0)
            ext = None
            if fo and "Unwind@" in name: ext = V.funclet_extractor(int(fo.group(1), 0), len(retail), retail); kind = 'F'
            elif ov and 'funclet' in ov:   # probe: grade as an EH funclet slice (offset searched, as funclet_extractor does)
                fo = re.match(r'(.*)', str(ov['funclet'])); ext = V.funclet_extractor(int(ov['funclet']), len(retail), retail); kind = 'F'
            work = V.shard_directory(V.WORK_ROOT, a, leaf=True); work.mkdir(parents=True, exist_ok=True)
            st, built, sec = V.parity_of(src, a, leaf, retail, work, e, extra=extra, text_extractor=ext)
            status = st; obj = work / f"{a}.obj"
            if obj.exists() and ext is None:
                try:
                    with contextlib.redirect_stderr(io.StringIO()): selfsym = str(V.obj_text(obj, leaf)[2])
                except Exception as x: selfsym = ''
                if selfsym and V.anon_norm(leaf) not in V.anon_norm(selfsym):
                    note = ('LEAF_NOT_GRADED leaf=' + leaf[:80] + ' graded=' + selfsym[:80] + (';' + note if note else ''))
            if not obj.exists(): status = 'NO_OBJECT:' + st
            elif ext is not None: pairs = funclet_pairs(obj, a, retail, int(fo.group(1), 0), built)
            else:
                with contextlib.redirect_stdout(io.StringIO()):
                    hard, warn, pp = R.check(ROOT, V.OBJDUMP, obj, leaf, a, retail, built=built)
                pairs = [(p[2], p[3] if isinstance(p[3], str) else '%08x' % p[3]) for p in pp]
                note = ';'.join([note] * bool(note) + [x[:150] for x in hard + [w for w in warn if w.startswith('RELOC_UNCHECKED')]])
            if KEEP is None or a in KEEP:
                if obj.exists(): OBJS.write(f'{a}\t{leaf}\t{obj}\n'); OBJS.flush()
            else:
                for f in work.glob('*'):
                    try: f.unlink()
                    except OSError: pass
                try: work.rmdir()
                except OSError: pass
    except Exception as x:
        status = 'EXC'; note = f'{type(x).__name__}: {str(x).splitlines()[0][:200] if str(x) else ""}'
    pairs = sorted(set((s, t if isinstance(t, str) else '%08x' % t) for s, t in pairs))
    with open(cp + '.tmp', 'w') as f:
        f.write(f'#\t{status}\t{kind}\t{note.replace(chr(9), " ").replace(chr(10), " ")}\t{selfsym}\n' + ''.join(f'{s}\t{t}\n' for s, t in pairs))
    os.replace(cp + '.tmp', cp)
    if n % 50 == 0: log.write(f'{time.time()-t0:.0f}s {n} rows (of {len(mine)})\n'); log.flush()
log.write(f'DONE {time.time()-t0:.0f}s {n} rows\n'); log.close()
