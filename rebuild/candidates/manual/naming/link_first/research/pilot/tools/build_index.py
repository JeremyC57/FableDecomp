#!/usr/bin/env python3
"""build_index.py : one-pass indexes for the link-naming evidence table. Read-only on every input.
env: S (scratchpad), W (checkout, default $S/wt_census), OUT (index dir, default $S/research/rp1_work/idx).
Writes OUT/idx.pkl: exe call/abs xrefs, body hashes (twins), vftable slots (RTTI manifest + raw .rdata runs), binder index
(current-sha census entries only; STALE rows listed), tracker, PDB name sets, Ego_r/FableWin object proc orders, symbol map."""
import os, sys, struct, pickle, hashlib, json, glob, gzip, collections, bisect, re
S = os.environ['S']; W = os.environ.get('W', S + '/wt_census'); OUT = os.environ.get('OUT', S + '/research/rp1_work/idx')
os.makedirs(OUT, exist_ok=True)
EXE = os.environ.get('FABLE_EXE') or glob.glob(S + '/dl/game/*/Fable.exe')[0]
MAP = os.environ.get('SYMMAP', S + '/codex_review/symbol_map/out_7eefa5473e')
d = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
secs = []
for i in range(ns):
    o = pe + 24 + oh + 40 * i; name = d[o:o + 8].rstrip(b'\0').decode(); vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 8)
    secs.append((name, va + 0x400000, vs, rs, ro))
def sec(n): return next(s for s in secs if s[0] == n)
tn, tva, tvs, trs, tro = sec('.text'); text = d[tro:tro + trs]
def rd(va, n):
    for nm, a, vs, rs, ro in secs:
        if a <= va < a + rs: return d[ro + va - a: ro + va - a + n]
    return b''
# ---- tracker + landed state
trk = json.load(open(S + '/census/out/trk/real.json'))
landed = {}
for l in open(S + '/census/out/census/LANDED_STATE.tsv').read().split('\n')[1:]:
    p = l.split('\t')
    if len(p) >= 6: landed[p[0]] = {'grade': p[1], 'source': p[4], 'self': p[5]}
# ---- function starts
starts = set()
for l in open(W + '/rebuild/manifest/functions.tsv').read().split('\n')[1:]:
    a = l.split('\t', 1)[0]
    if re.fullmatch(r'[0-9a-f]{8}', a): starts.add(int(a, 16))
for a in trk:
    v = int(a, 16)
    if tva <= v < tva + trs: starts.add(v)
ss = sorted(starts)
def container(va):
    i = bisect.bisect_right(ss, va) - 1
    return ss[i] if i >= 0 else None
# ---- sizes + normalised body hash (rel32 of E8/E9 replaced by absolute target; naive scan as identscan.py)
size = {}; bodyhash = {}; hgroups = collections.defaultdict(list)
for i, a in enumerate(ss):
    e = ss[i + 1] if i + 1 < len(ss) else tva + trs
    b = text[a - tva:e - tva]
    n = len(b)
    while n > 0 and b[n - 1] in (0xCC, 0x90): n -= 1
    # keep a trailing 0x90/0xCC that is a real operand byte only if a ret/jmp does not precede: cheap rule, strip all padding
    b = b[:n]; size[a] = n
    h = hashlib.sha1(); k = 0; out = bytearray()
    while k < n:
        if b[k] in (0xE8, 0xE9) and k + 5 <= n:
            out += b'\xE8' if b[k] == 0xE8 else b'\xE9'; out += struct.pack('<I', (a + k + 5 + struct.unpack_from('<i', b, k + 1)[0]) & 0xffffffff); k += 5
        else: out.append(b[k]); k += 1
    hx = hashlib.sha1(bytes(out)).hexdigest()[:16]; bodyhash[a] = hx
    if n >= 6: hgroups[hx].append(a)
twins = {a: [x for x in hgroups[h] if x != a] for a, h in bodyhash.items() if len(hgroups.get(h, ())) > 1}
# shape hash: every rel32 and every imm32 that points into the image masked (same code over different callees/globals)
lo, hi = 0x400000, max(a + max(vs, rs) for n_, a, vs, rs, ro in secs)
shape = {}; sgroups = collections.Counter()
for a in ss:
    n = size[a]; b = bytearray(text[a - tva:a - tva + n]); k = 0
    while k < n:
        if b[k] in (0xE8, 0xE9) and k + 5 <= n: b[k + 1:k + 5] = b'\0\0\0\0'; k += 5; continue
        if k + 4 <= n:
            v = struct.unpack_from('<I', b, k)[0]
            if lo + 0x1000 <= v < hi: b[k:k + 4] = b'\0\0\0\0'; k += 4; continue
        k += 1
    shape[a] = hashlib.sha1(bytes(b)).hexdigest()[:12]; sgroups[shape[a]] += 1
# ---- call xrefs: target -> [(site, kind, caller_start)]
xcall = collections.defaultdict(list)
for i in range(len(text) - 4):
    c = text[i]
    if c == 0xE8 or c == 0xE9:
        t = (tva + i + 5 + struct.unpack_from('<i', text, i + 1)[0]) & 0xffffffff
        if t in starts: xcall[t].append((tva + i, 'call' if c == 0xE8 else 'jmp', container(tva + i)))
# ---- abs refs from data sections (4-aligned) and from .text (push/mov imm32: any offset)
xabs = collections.defaultdict(list)
for nm, a, vs, rs, ro in secs:
    if nm == '.text':
        for i in range(len(text) - 3):
            v = struct.unpack_from('<I', text, i)[0]
            if v in starts and tva <= v: xabs[v].append(('.text', tva + i, container(tva + i)))
    elif nm in ('.rdata', '.data'):
        b = d[ro:ro + rs]
        for i in range(0, len(b) - 3, 4):
            v = struct.unpack_from('<I', b, i)[0]
            if v in starts: xabs[v].append((nm, a + i, None))
# ---- vftables: manifest RTTI + RTTI hierarchy (bases) read from the exe
vslots = collections.defaultdict(list); vt_class = {}
for l in open(W + '/rebuild/manifest/rtti-vtables-full.tsv').read().split('\n')[1:]:
    p = l.split('\t')
    if len(p) >= 6:
        vslots[int(p[3], 16)].append((p[0], int(p[1], 16), int(p[2]), p[5], int(p[4])))
        vt_class[int(p[1], 16)] = (p[0], p[5], int(p[4]))
def cstr(va):
    b = rd(va, 300); return b[:b.index(b'\0')].decode('latin1') if b'\0' in b else ''
bases = {}
for vt, (cls, td, off) in vt_class.items():
    try:
        col = struct.unpack('<I', rd(vt - 4, 4))[0]; sig, offs, cd, ptd, phd = struct.unpack('<5I', rd(col, 20))
        attr_sig, attr, nb, parr = struct.unpack('<4I', rd(phd, 16)); bl = []
        for k in range(min(nb, 64)):
            bcd = struct.unpack('<I', rd(parr + 4 * k, 4))[0]; btd = struct.unpack('<I', rd(bcd, 4))[0]; bl.append(cstr(btd + 8))
        bases.setdefault(td, bl)
    except Exception: pass
rdslots = collections.defaultdict(list)   # raw: func -> [.rdata address] not covered by the RTTI manifest
known = set()
for f, l in vslots.items():
    for cls, vt, slot, td, off in l: known.add(vt + 4 * slot)
for f, l in xabs.items():
    for nm, a, c in l:
        if nm == '.rdata' and a not in known: rdslots[f].append(a)
# ---- no-RTTI tables: table start (walk back over code pointers), slot, and the functions that store the table address (imm32 in .text)
def u32(va):
    b = rd(va, 4); return struct.unpack('<I', b)[0] if len(b) == 4 else 0
rdtab = collections.defaultdict(list); tstarts = set()
for f, l in rdslots.items():
    for p_ in l:
        q = p_
        while tva <= u32(q - 4) < tva + trs and p_ - q < 1024: q -= 4
        rdtab[f].append((q, (p_ - q) // 4)); tstarts.add(q)
for vt in vt_class: tstarts.add(vt)
vtstores = collections.defaultdict(set)
for i in range(len(text) - 3):
    v = struct.unpack_from('<I', text, i)[0]
    if v in tstarts: vtstores[v].add(container(tva + i))
# ---- binder index (current-sha entries only)
cache = collections.defaultdict(set)
for n in os.listdir(S + '/census/cache'):
    p = n.split('.')
    if len(p) >= 3: cache[p[0]].add(p[1])
binders = collections.defaultdict(list); pairs = {}; stale = []; srcform = {}
for a, r in landed.items():
    f = os.path.join(W, r['source'])
    if not r['source'] or not os.path.exists(f): stale.append(a); continue
    raw = open(f, 'rb').read(); h = hashlib.sha1(raw).hexdigest()
    if h not in cache.get(a, ()): stale.append(a); continue
    pl = []
    for l in open(f'{S}/census/cache/{a}.{h}.tsv').read().split('\n')[1:]:
        q = l.split('\t')
        if len(q) >= 2 and re.fullmatch(r'[0-9a-f]{8}', q[1]): pl.append((q[0], q[1])); binders[q[1]].append((a, q[0]))
    pairs[a] = pl
    t = raw.decode('latin1')
    srcform[a] = {'inc': re.findall(r'#include\s+"([^"]+)"', t), 'structs': re.findall(r'^\s*(?:struct|class)\s+(\w+)\s*(?::[^{;]*)?\{', t, re.M),
                  'pragma_s': 'optimize("s"' in t.replace(' ', ''), 'tmpl_inst': bool(re.search(r'^\s*template\s+(class|struct)\s', t, re.M)),
                  'lines': t.count('\n'), 'ns_std': bool(re.search(r'namespace\s+std\b', t)), 'ns': re.findall(r'namespace\s+(\w+)', t), 'fwd': re.findall(r'^\s*(?:struct|class)\s+(\w+)\s*;', t, re.M), 'leaf': (re.search(r'//\s*Leaf:\s*(\S+)', t) or [None, ''])[1]}
# ---- PDB name sets
def names(fn, col):
    s = set()
    for l in open(W + '/ghidra_out/' + fn, errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        if len(p) > col and p[col]: s.add(p[col])
    return s
pdb = {'egor': names('egor_pdb_names.tsv', 1) | names('egor_obj_functions.tsv', 6), 'fablewin': names('fablewin_pdb_names.tsv', 1) | names('fablewin_obj_functions.tsv', 6),
       'egod': names('egod_carved_names.tsv', 0)}
# ---- object proc orders (Ego_r, FableWin): object -> [(va, size, kind, proc, decorated)]
def objs(fn):
    o = collections.defaultdict(list)
    for l in open(W + '/ghidra_out/' + fn, errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        if len(p) >= 7: o[p[0]].append((int(p[2], 16), int(p[3]), p[4], p[5], p[6]))
    for k in o: o[k].sort()
    return dict(o)
procs = {'egor': objs('egor_obj_functions.tsv'), 'fablewin': objs('fablewin_obj_functions.tsv')}
# ---- symbol map (code rows)
smap = {}
for f in sorted(glob.glob(MAP + '/map_part*.tsv.gz')):
    for l in gzip.open(f, 'rt', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 8 and p[2] == 'code': smap[p[0]] = (p[1], p[3], p[4], p[7])
desc = {}
for l in open(W + '/rebuild/oracles/descriptive_names.tsv', errors='replace').read().split('\n')[1:]:
    p = l.split('\t')
    if len(p) >= 3: desc[p[0]] = (p[1], p[2])
hdrs = set(os.path.basename(x)[:-2] for x in glob.glob(W + '/rebuild/include/engine/*.h'))
pickle.dump(dict(ss=ss, size=size, twins=twins, shape=shape, sgroups=dict(sgroups), xcall=dict(xcall), xabs=dict(xabs), vslots=dict(vslots), bases=bases,
                 rdslots=dict(rdslots), binders=dict(binders), pairs=pairs, stale=stale, srcform=srcform, pdb=pdb, procs=procs, smap=smap, trk=trk,
                 landed=landed, desc=desc, hdrs=hdrs, rdtab=dict(rdtab), vtstores={k: sorted(x for x in v if x) for k, v in vtstores.items()}), open(OUT + '/idx.pkl', 'wb'), protocol=4)
print('functions', len(ss), 'twinned', len(twins), 'call targets', len(xcall), 'vslot funcs', len(vslots), 'raw rdata funcs', len(rdslots),
      'binder targets', len(binders), 'rows with current census', len(pairs), 'stale rows', len(stale), 'map code rows', len(smap), 'headers', len(hdrs))
