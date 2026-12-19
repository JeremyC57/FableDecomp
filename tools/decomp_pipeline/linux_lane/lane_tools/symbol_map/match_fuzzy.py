#!/usr/bin/env python3
"""match_fuzzy.py OUT: place Ego_r.pdb names on retail addresses by instruction shape plus reference propagation.

Run: python3 -I match_fuzzy.py OUT  (env FABLE_EXE EGO_R_EXE EGO_R_PDB REPO STARTS_GZ; STARTS_GZ = retail starts with sizes:
address<TAB>size<TAB>kind...). Scratch output only (PDB-derived; never commit).

Ego_r is the same code base built with other class layouts, so exact bytes rarely survive (match_bytes.py: 1,272 unique pairs).
Signatures per function (capstone):
  S1  mnemonic + operand shapes with register names (displacements and immediates dropped)
  S2  mnemonic + operand kinds only (r / m / i)
References per function: E8 / E9 targets in order (calls), and in-image 32-bit displacements / immediates in order (data).
Tiers
  F1  S1 equal, unique on both sides (>= 8 instructions)            seed
  F2  S2 equal, unique on both sides (>= 20 instructions)           seed
  P1  a matched referrer points donor -> retail and S1 is equal     (propagated, shape confirmed)
  P2  same with S2 equal
  V2  bodies differ; >= 2 distinct strong referrers agree, none disagree     V1  one referrer
A pair with equal S2 propagates all its references; a V pair propagates its calls only when both sides have the same number of
call sites (weak votes: they can only produce V tiers).
"""
import sys, os, struct, csv, gzip, json, collections, time, hashlib
from multiprocessing import Pool
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'pydeps')); sys.path.insert(0, HERE)
import capstone
from capstone import x86_const as X
import match_bytes as mb
T0 = time.time()
REPO = os.environ['REPO']
IMG = {}


def img(which):
    if which not in IMG: IMG[which] = mb.Img(os.environ[{'R': 'FABLE_EXE', 'D': 'EGO_R_EXE', 'W': 'FABLEWIN_EXE'}[which]])
    return IMG[which]


def feat(args):
    which, items = args; I = img(which); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True; out = []
    for va, sz in items:
        buf = I.code(va, sz)
        if not buf: continue
        s1 = hashlib.blake2b(digest_size=8); s2 = hashlib.blake2b(digest_size=8); calls = []; data = []; n = 0; off = 0
        for ins in md.disasm(buf, va):
            if ins.id == X.X86_INS_INT3 or (ins.id == X.X86_INS_NOP): off += ins.size; continue
            n += 1; off += ins.size; b = ins.bytes; e = ins.encoding
            p1 = [ins.mnemonic]; p2 = [ins.mnemonic]
            if b[0] in (0xE8, 0xE9) and ins.size == 5:
                calls.append(ins.operands[0].imm & 0xFFFFFFFF); p1.append('T'); p2.append('T')
            else:
                for op in ins.operands:
                    if op.type == X.X86_OP_REG: p1.append(ins.reg_name(op.reg)); p2.append('r')
                    elif op.type == X.X86_OP_MEM:
                        m = op.mem; p1.append('m%s.%s.%d.%d' % (ins.reg_name(m.base) if m.base else '', ins.reg_name(m.index) if m.index else '', m.scale, op.size)); p2.append('m%d' % op.size)
                    else: p1.append('i'); p2.append('i')
                if e.disp_size == 4 and e.disp_offset + 4 <= len(b):
                    v = struct.unpack_from('<I', b, e.disp_offset)[0]
                    if I.lo <= v < I.hi: data.append(v)
                if e.imm_size == 4 and ins.group(X.X86_GRP_JUMP) == 0 and e.imm_offset + 4 <= len(b):
                    v = struct.unpack_from('<I', b, e.imm_offset)[0]
                    if I.lo <= v < I.hi: data.append(v)
            s1.update(' '.join(p1).encode() + b';'); s2.update(' '.join(p2).encode() + b';')
        if n: out.append((va, sz, n, s1.digest(), s2.digest(), calls, data))
    return out


HOLD = int(os.environ.get('HOLDOUT', '0'))      # percent of tracker seeds withheld to measure precision through the whole fixpoint


def held(a):
    import zlib
    return bool(HOLD) and zlib.crc32(b'%08x' % a) % 100 < HOLD


def features(which, items):
    import pickle
    items = sorted(items); cp = os.path.join(os.environ.get('CACHE', '/nonexistent'), 'feat_%s_%s.pkl' % (which, hashlib.sha1(repr(items).encode()).hexdigest()[:12]))
    if os.path.exists(cp): return pickle.load(open(cp, 'rb'))
    res = _features(which, items)
    if os.path.isdir(os.path.dirname(cp)): pickle.dump(res, open(cp, 'wb'), 4)
    return res


def _features(which, items):
    items = sorted(items); ch = [(which, items[i:i + 400]) for i in range(0, len(items), 400)]; res = {}
    with Pool(4) as p:
        for part in p.imap_unordered(feat, ch):
            for r in part: res[r[0]] = r
    return res


def main():
    OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
    D = img('D'); R = img('R')
    pub = mb.pdb_publics(os.environ['EGO_R_PDB'], D)
    dfun = {}
    for l in open(REPO + '/ghidra_out/egor_obj_functions.tsv', encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        try: va, sz = int(p[2], 16), int(p[3])
        except Exception: continue
        if sz > 0 and D.tlo <= va < D.thi: dfun[va] = max(dfun.get(va, 0), sz)
        if len(p) > 6 and p[6] and not any(n == p[6] for n, _ in pub.get(va, [])): pub[va].append((p[6], 2))
        elif len(p) > 5 and va not in pub: pub[va].append(('proc:' + p[5], 2))
    rfun = {}
    for l in gzip.open(os.environ['STARTS_GZ'], 'rt'):
        p = l.split('\t')
        try: a, sz = int(p[0], 16), int(p[1])
        except Exception: continue
        if p[2] == 'function' and sz > 0 and R.tlo <= a < R.thi: rfun[a] = sz
    FD = features('D', dfun.items()); FR = features('R', rfun.items())
    print('features donor', len(FD), 'retail', len(FR), 't', int(time.time() - T0), flush=True)
    def uniq(F, k, minn):
        c = collections.defaultdict(list)
        for va, f in F.items():
            if f[2] >= minn: c[f[k]].append(va)
        return c
    pair = {}; used = {}; tier = {}
    def accept(r, d, t):
        if r in pair or d in used: return False
        pair[r] = d; used[d] = r; tier[r] = t; return True
    queue = []
    for k, minn, t in ((3, 8, 'F1'), (4, 20, 'F2')):
        cd = uniq(FD, k, minn); cr = uniq(FR, k, minn)
        for h, ds in cd.items():
            rs = cr.get(h, ())
            if len(ds) == 1 and len(rs) == 1 and accept(rs[0], ds[0], t): queue.append(rs[0])
    print('seeds', dict(collections.Counter(tier.values())), flush=True)
    strong = collections.defaultdict(lambda: collections.defaultdict(set)); weak = collections.defaultdict(lambda: collections.defaultdict(set))
    def spread(r):
        d = pair[r]; fr = FR.get(r); fd = FD.get(d)
        if not fr or not fd: return ()
        t = tier[r]; touched = []
        if fr[4] == fd[4]:      # S2 equal: positions correspond
            v = strong
            if len(fr[5]) == len(fd[5]):
                for a, b in zip(fr[5], fd[5]): v[a][b].add(r); touched.append(a)
            if len(fr[6]) == len(fd[6]):
                for a, b in zip(fr[6], fd[6]): v[a][b].add(r); touched.append(a)
        elif len(fr[5]) == len(fd[5]) and fr[5]:
            for a, b in zip(fr[5], fd[5]): weak[a][b].add(r); touched.append(a)
        return touched
    rounds = 0
    while queue:
        rounds += 1; touched = set()
        for r in queue: touched.update(spread(r))
        queue = []
        for a in touched:
            if a in pair: continue
            dv = strong.get(a)
            if not dv or len(dv) != 1: continue
            b = next(iter(dv))
            if b in used: continue
            fr = FR.get(a); fd = FD.get(b)
            if fr and fd:
                if fr[3] == fd[3]: t = 'P1'
                elif fr[4] == fd[4]: t = 'P2'
                elif len(dv[b]) >= 2: t = 'V2'
                else: continue
                if accept(a, b, t): queue.append(a)
    print('after propagation', dict(collections.Counter(tier.values())), 'rounds', rounds, 't', int(time.time() - T0), flush=True)
    rows = [(r, d, tier[r], len(strong.get(r, {}).get(d, ())), 0) for r, d in pair.items()]
    for a in set(strong) | set(weak):
        if a in pair: continue
        dv = strong.get(a) or {}; wv = weak.get(a) or {}
        if dv:
            best = max(dv, key=lambda k: len(dv[k])); nb = len(dv[best]); ag = sum(len(v) for v in dv.values()) - nb
            t = 'VX' if len(dv) > 1 else 'VD' if best in used else ('V2' if nb >= 2 else 'V1')
            if a not in FR and not (R.tlo <= a < R.thi): t = t.replace('V', 'D')       # data address
            rows.append((a, best, t, nb, ag))
        elif len(wv) == 1:
            best = next(iter(wv))
            if best not in used: rows.append((a, best, 'W', len(wv[best]), 0))
    with gzip.open(OUT + '/fuzzy_pairs.tsv.gz', 'wt') as f:
        f.write('retail\tdonor\ttier\tvotes\tagainst\tin_text\tnames\n')
        for r, d, t, nb, ag in sorted(rows):
            nm = ' '.join(sorted({n for n, _ in pub.get(d, [])}))
            f.write('%08x\t%08x\t%s\t%d\t%d\t%d\t%s\n' % (r, d, t, nb, ag, R.tlo <= r < R.thi, nm))
    c = collections.Counter(t for _, _, t, _, _ in rows)
    json.dump({'tiers': c, 'donor_functions': len(FD), 'retail_functions': len(FR), 'seconds': int(time.time() - T0)}, open(OUT + '/fuzzy_summary.json', 'w'), indent=1)
    print(dict(c), 'seconds', int(time.time() - T0))


if __name__ == '__main__':
    main()
