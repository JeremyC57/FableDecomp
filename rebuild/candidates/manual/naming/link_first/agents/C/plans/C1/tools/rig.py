"""rig.py: trial-compile landed rows (optionally edited, optionally with a header overlay) and compare the function COMDATs of two objects.
Catalog flags/toolset as the lander's (verify_and_land.py). Objects are kept in ../obj/<variant>/<address>.obj, nothing is written elsewhere.
CLI:  rig.py build ADDR...            compile rows as they stand (variant 'head')
      rig.py dump VARIANT ADDR NAME   disassemble one function
      rig.py cmp VARIANT ADDR         every landed-homed function of the row's object against its home object (homes must be built)"""
import sys, os, re, struct, subprocess, hashlib, functools
S = os.environ['S']; ROOT = os.environ['FABLE_ROOT']; ME = S + '/research/C1'
sys.dont_write_bytecode = True
sys.path.insert(0, ROOT + '/tools/decomp_pipeline')
import verify_and_land as V
from pathlib import Path
BASE = ["/O2", "/Oy", "/W3"]
def catalog():
    c = ME + '/tmp/catalog.tsv'
    if not os.path.exists(c):
        ps = open(ROOT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
        with open(c, 'w') as g:
            for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
                kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
                if 'Address' in kv: g.write('\t'.join([kv['Address'].lower(), kv['Source'], kv.get('CompilerFlags', ''), kv.get('Compiler', '')]) + '\n')
    return {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:] for l in open(c)}
CAT = catalog()
def spath(a): return ROOT + '/rebuild/src/compiled/' + CAT[a][0]
def source(a): return open(spath(a), encoding='utf-8', errors='replace').read()
def flags(a):
    fl = CAT[a][1].split(); extra = [f for f in fl if f not in BASE] if fl else []
    if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
    return extra
def opath(a, v='head'): return f'{ME}/obj/{v}/{a}.obj'
def build(a, v='head', src=None, overlay=None, force=False, addflags=()):
    """returns '' or the compiler's message"""
    o = Path(opath(a, v)); o.parent.mkdir(parents=True, exist_ok=True)
    if o.exists() and not force: return ''
    if o.exists(): o.unlink()
    V.use_toolset(CAT[a][2])
    if overlay: os.environ['FABLE_HDR_OVERLAY'] = overlay
    else: os.environ.pop('FABLE_HDR_OVERLAY', None)
    e = V.env(); sp = o.with_suffix('.cpp')
    # an include-only row names its unit relative to rebuild/src/compiled or to include: keep the lander's way (a flat work folder)
    sp.write_text(V.vc71(src if src is not None else source(a)), encoding='utf-8')
    x = flags(a) + list(addflags)
    try: cp = V.cl(["/nologo", "/c"] + list(V.BASE_FLAGS) + x + V.row_defines(list(V.BASE_FLAGS) + x) + [f"/Fo{o}", str(sp)], e)
    except subprocess.TimeoutExpired: return 'TIMEOUT'
    if cp.returncode or not o.exists(): return (cp.stdout + cp.stderr)[-1500:] or 'no object'
    return ''
class F: pass
def funcs(p):
    """symbol -> F(code, masked, rel, sel, sec) for every external function with a body"""
    b = open(p, 'rb').read(); ns, _, ps, n = struct.unpack_from('<HIII', b, 2); st = ps + 18 * n
    nm = lambda x: b[st + struct.unpack('<I', x[4:])[0]:].split(b'\0', 1)[0] if x[:4] == b'\0\0\0\0' else x.rstrip(b'\0')
    N = {}; syms = []; sel = {}; i = 0; per = {}
    while i < n:
        o = ps + 18 * i; v, s, t, c, a = struct.unpack_from('<IhHBB', b, o + 8); m = nm(b[o:o + 8]).decode('latin1'); N[i] = (m, s, v, c)
        if s > 0 and c == 3 and a and s not in sel: sel[s] = b[o + 18 + 14]
        if s > 0 and c == 2: syms.append((s, v, m)); per.setdefault(s, []).append(v)
        i += 1 + a
    R = {}
    for s, v, m in syms:
        h = 20 + 40 * (s - 1); sz, po, rl, _, nr = struct.unpack_from('<IIIIH', b, h + 16); fl = struct.unpack_from('<I', b, h + 36)[0]
        if not fl & 0x20: continue
        end = min([x for x in per[s] if x > v] or [sz]); d = bytearray(b[po + v:po + end]); T = []
        for k in range(nr):
            a, si, ty = struct.unpack_from('<IIH', b, rl + 10 * k)
            if v <= a < end:
                q = N[si]; ad = struct.unpack_from('<I', d, a - v)[0]; d[a - v:a - v + 4] = b'\0\0\0\0'
                T.append((a - v, ty, q[0] if q[3] == 2 else '<%d' % q[3], 0 if q[3] == 3 else ad))
        while d and d[-1] in (0x90, 0xcc): d.pop()
        f = F(); f.masked = bytes(d); f.rel = T; f.sel = sel.get(s, 0) if fl & 0x1000 else 'strong'; f.n = len(d); R[m] = f
    return R
def verdict(f, h):
    if f.masked != h.masked: return 'BYTES'
    if f.rel != h.rel: return 'NAMES'
    return 'EQ'
_Q={}
def retail(a):
    if not _Q:
        for l in open(ROOT+'/rebuild/oracles/auto-re-candidates.tsv'):
            p=l.rstrip('\n').split('\t'); _Q[p[0].lower()]=p[3]
    return bytes.fromhex(_Q[a])
def leaf_of(a,f):
    """the row's own function in its baseline object: the Leaf line, else the one function that has retail's bytes; None for a funclet row"""
    m=re.search(r'^//\s*Leaf:\s*(\S+)',source(a),re.M); l=m[1] if m else ''
    if l in f: return l
    r=retail(a); K=[]
    for m,x in f.items():
        b=bytearray(r)
        for o,*_ in x.rel: b[o:o+4]=b'\0\0\0\0' if o+4<=len(b) else b''
        if bytes(b).rstrip(b'\x90\xcc')==x.masked.rstrip(b'\x90\xcc'): K.append(m)
    k=[m for m in K if l and l.split('@')[0] in m] or K
    return k[0] if k else None
def rows():
    R = [l.rstrip('\n').split('\t') for l in open(ROOT + '/rebuild/candidates/manual/naming/link_first/agents/C/lists/COPIES.tsv')][1:]
    return [r for r in R if r[0] == 'script']
def dis(a, v, name):
    out = subprocess.run(['objdump', '-dr', '-w', '--no-show-raw-insn', opath(a, v)], capture_output=True, text=True, errors='replace').stdout
    m = re.search(r'^[0-9a-f]+ <' + re.escape(name) + r'>:\n(.*?)(?=^\n|\Z)', out, re.S | re.M); return m[1] if m else 'absent'
if __name__ == '__main__':
    c, A = sys.argv[1], sys.argv[2:]
    if c == 'build':
        for a in A: r = build(a); print(a, r and r[-600:] or 'ok', flush=True)
    elif c == 'dump': print(dis(A[1], A[0], A[2]))
    elif c == 'cmp':
        H = {r[1]: r[2] for r in rows()}; f = funcs(opath(A[1], A[0]))
        for m in f:
            if m in H and H[m] != A[1]:
                p = opath(H[m]); print(verdict(f[m], funcs(p)[m]) if os.path.exists(p) and m in funcs(p) else 'home not built', f[m].n, funcs(p)[m].n if os.path.exists(p) and m in funcs(p) else '', f[m].sel, H[m], m)
