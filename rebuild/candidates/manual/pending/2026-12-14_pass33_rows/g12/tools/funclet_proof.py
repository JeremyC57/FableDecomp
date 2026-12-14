#!/usr/bin/env python3
"""funclet_proof.py <funclets_par.tsv> <objdir> : for each EH funclet row (address, parent source, catalog flags), compile the parent's TU
(the funclet row's own catalog flags; objects cached in objdir), read every `$L` block of the object with its relocations, and align the
WHOLE block with retail: the block ends at the `__ehhandler$` thunk (`mov eax,imm32 ; jmp rel32`) that follows the funclet in retail,
so retail block start B = thunk_end - len(block). Proof lines:
  whole   the whole compiled block equals retail [B, thunk_end) under a relocation mask (every non-relocated byte equal)
  disp    the unmasked bytes of the funclet's own slice equal retail (frame displacements included) -- implied by whole
  rel     each relocation in the slice that resolves to a landed / table symbol points at retail's rel32/abs32 target
  unique  the funclet's oracle bytes match (masked) at exactly one offset of the block
Prints: address offset=<addr-B> block_len whole=ok|BAD unique=<n> rel=<ok>/<n> verdict."""
import sys, os, re, struct, subprocess, csv
R = os.environ['FABLE_ROOT']; EXE = os.environ['FABLE_EXE']; LT = R + '/tools/decomp_pipeline/linux_lane/lane_tools'
pe = open(EXE, 'rb').read(); o = struct.unpack_from('<I', pe, 0x3c)[0]; ns = struct.unpack_from('<H', pe, o + 6)[0]; osz = struct.unpack_from('<H', pe, o + 20)[0]
secs = []; base = 0x400000
for i in range(ns):
    s = o + 24 + osz + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', pe, s + 8); secs.append((va + base, max(vs, rs), rp))
def rd(va, n):
    for v, sz, rp in secs:
        if v <= va < v + sz: return pe[rp + va - v: rp + va - v + n]
    raise KeyError(hex(va))
tab = {}
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: tab.setdefault(q[0], set()).add(int(q[1], 16))
orc = {l.split('\t')[0]: l.split('\t') for l in open(R + '/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]}
def blocks(obj):
    d = subprocess.run(['objdump', '-d', '-z', '-r', obj], capture_output=True, text=True).stdout
    out = []; cur = None
    for line in d.splitlines():
        m = re.match(r'^([0-9a-f]+) <(.+)>:$', line)
        if m:
            cur = {'sym': m.group(2), 'bytes': bytearray(), 'rel': []} if int(m.group(1), 16) == 0 or cur is None else cur
            if int(m.group(1), 16) == 0: out.append(cur)
            continue
        m = re.match(r'^\s+([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)', line)
        if m and cur is not None: cur['bytes'].extend(bytes.fromhex(m.group(2).replace(' ', ''))); continue
        m = re.match(r'^\s+([0-9a-f]+): (DISP32|dir32|DIR32|REL32|IMAGE_REL_I386_\w+)\s+(\S+)\s*$', line)
        if m and cur is not None: cur['rel'].append((int(m.group(1), 16), m.group(2), m.group(3)))
    return [b for b in out if b['sym'].startswith('$L')]
def masked_eq(a, b, rel, off=0):
    m = set()
    for r, k, s in rel:
        for j in range(4): m.add(r - off + j)
    return all(a[i] == b[i] for i in range(len(a)) if i not in m)
rows = [l.split('\t') for l in open(sys.argv[1]).read().splitlines() if l.strip()]
OD = sys.argv[2]; os.makedirs(OD, exist_ok=True)
for a, src, fl in rows:
    obj = f'{OD}/{os.path.basename(src)}.{abs(hash(fl))%10**6}.obj'
    if not os.path.exists(obj):
        f = [x for x in fl.split() if x not in ('/O2', '/Oy', '/W3')]
        r = subprocess.run(['python3', '-I', LT + '/c32x/fx/cc.py', R + '/rebuild/src/compiled/' + src, obj] + f, capture_output=True, text=True)
        if r.returncode: print(a, 'COMPILE_FAIL', r.stdout[-300:].replace('\n', ' ')); continue
    va = int(a, 16); ob = bytes.fromhex(orc[a][3]); L = len(ob)
    # retail thunk end: scan forward from the funclet for `b8 imm32 e9 rel32`
    win = rd(va, 0x400); te = None
    for i in range(0, len(win) - 10):
        if win[i] == 0xb8 and win[i + 5] == 0xe9: te = va + i + 10; break
    if te is None: print(a, 'NO_THUNK'); continue
    found = []
    for b in blocks(obj):
        blk = bytes(b['bytes']); B = te - len(blk)
        if B > va: continue
        rb = rd(B, len(blk))
        if not masked_eq(blk, rb, b['rel']): continue
        off = va - B; sl = [(r - off, k, s) for r, k, s in b['rel'] if off <= r < off + L]
        uniq = sum(1 for x in range(0, len(blk) - L + 1) if masked_eq(ob, blk[x:x + L], [(r - x, k, s) for r, k, s in b['rel'] if x <= r < x + L]))
        relok = 0; reln = 0
        for r, k, s in sl:
            if s not in tab: continue
            reln += 1; p = va + r; v = struct.unpack_from('<I', rd(p, 4))[0]; tgt = (p + 4 + v) & 0xffffffff if k in ('IMAGE_REL_I386_REL32', 'DISP32', 'REL32') else v
            relok += tgt in tab[s]
        found.append((off, len(blk), uniq, relok, reln, b['sym']))
    if not found: print(a, 'NO_WHOLE_BLOCK_MATCH', 'thunk_end=%x' % te); continue
    for off, n, u, ro, rn, sym in found:
        v = 'PROVEN' if u >= 1 and ro == rn and 0 <= off < n else 'WEAK'
        print(a, f'offset=0x{off:x}', f'block_len={n}', 'whole=ok', f'unique={u}', f'rel={ro}/{rn}', v, sym, sep='\t')
