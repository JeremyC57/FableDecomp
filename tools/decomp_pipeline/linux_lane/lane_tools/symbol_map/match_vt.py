#!/usr/bin/env python3
"""match_vt.py OUT: retail RTTI walk + vtable slot pairing against both donors. Uses no tracker name as input, so its precision
is measured against the whole tracker (VT_PRECISION.tsv), not a holdout.

Env: FABLE_EXE, EGO_R_EXE, EGO_R_PDB, FABLEWIN_EXE, FABLEWIN_PDB, REPO (clean worktree), CACHE (optional pickle dir).
Rules (column `rule` of OUT/vt_pairs_NN.tsv.gz):
  rt7 / rt4 / rt0 / rt3 / rt2   retail RTTI names a vftable / complete object locator / type descriptor / hierarchy descriptor /
                                base class array, and the exact spelling is a public of Ego_r.pdb or FableWin.pdb
  vs2   slot i of a retail vftable = slot i of the same-named donor vftable, equal slot count, BOTH donors give the same name
  vsE / vsW   only Ego_r / only FableWin gives a name (or the other has no such vftable / a different slot count)
  vsX   the donors, or two vftables sharing the retail function, give different names (a retail fold or an override mismatch)
Scratch output only (PDB-derived; never commit).
"""
import sys, os, struct, gzip, csv, collections, pickle, bisect, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import match_bytes as mb
csv.field_size_limit(10 ** 9)
T0 = time.time()


class Mem:
    def __init__(self, img): self.i = img; self.s = sorted((s[0], s[0] + len(s[2]), s[2], s[3]) for s in img.secs); self.k = [x[0] for x in self.s]
    def sec(self, va):
        j = bisect.bisect_right(self.k, va) - 1
        return self.s[j] if j >= 0 and va < self.s[j][1] else None
    def u32(self, va):
        s = self.sec(va)
        return struct.unpack_from('<I', s[2], va - s[0])[0] if s and va + 4 <= s[1] else None
    def cstr(self, va, n=600):
        s = self.sec(va)
        if not s: return ''
        b = s[2][va - s[0]:va - s[0] + n]; e = b.find(b'\0')
        return b[:e].decode('latin1') if e >= 0 else ''
    def named(self, nm): return next(x for x in self.s if x[3] == nm)


def cached(tag, fn):
    p = os.path.join(os.environ.get('CACHE', '/nonexistent'), tag + '.pkl')
    if os.path.exists(p): return pickle.load(open(p, 'rb'))
    v = fn()
    if os.path.isdir(os.path.dirname(p)): pickle.dump(v, open(p, 'wb'), 4)
    return v


def publics(which, img):
    """(names by address, static data names by address) of a donor PDB."""
    def go():
        d = {}; p = mb.pdb_publics(os.environ[which + '_PDB'], img, d); return dict(p), d
    return cached('pub_' + which, go)


def thunk(mem, img, va):
    """Follow an incremental-link jump thunk (E9 rel32) once or twice."""
    for _ in range(2):
        s = mem.sec(va)
        if not s or va + 5 > s[1] or s[2][va - s[0]] != 0xE9: break
        va = (va + 5 + struct.unpack_from('<i', s[2], va - s[0] + 1)[0]) & 0xFFFFFFFF
    return va


def main():
    OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True); REPO = os.environ['REPO']
    R = mb.Img(os.environ['FABLE_EXE']); MR = Mem(R)
    don = {}
    for tag, env in (('E', 'EGO_R'), ('W', 'FABLEWIN')):
        I = mb.Img(os.environ[env + '_EXE']); pub, _ = publics(env, I); by = collections.defaultdict(list)
        for va, ns in pub.items():
            for n, _f in ns: by[n].append(va)
        don[tag] = (I, Mem(I), pub, by, sorted(pub))
    if os.path.exists(REPO + '/ghidra_out/fablewin_obj_functions.tsv'):      # decorated names of FableWin procs without a public
        pubW = don['W'][2]
        for l in open(REPO + '/ghidra_out/fablewin_obj_functions.tsv', encoding='utf-8', errors='replace'):
            p = l.rstrip('\n').split('\t')
            if len(p) > 6 and p[6] and len(p[2]) == 8:
                va = int(p[2], 16)
                if not any(n == p[6] for n, _ in pubW.get(va, [])): pubW.setdefault(va, []).append((p[6], 2))
    nameset = set(don['E'][3]) | set(don['W'][3])
    rd = MR.named('.rdata'); dt = MR.named('.data'); out = []      # (addr, kind, rule, names)
    # 1. complete object locators
    cols = {}
    for off in range(0, len(rd[2]) - 20, 4):
        sig, o, cd, td, chd = struct.unpack_from('<5I', rd[2], off)
        if sig == 0 and dt[0] <= td < dt[1] and rd[0] <= chd < rd[1] and o < 0x10000:
            nm = MR.cstr(td + 8)
            if nm.startswith('.?A') and nm.endswith('@@'): cols[rd[0] + off] = (o, td, chd, nm)
    vts = {}
    for off in range(0, len(rd[2]) - 8, 4):
        v = struct.unpack_from('<I', rd[2], off)[0]
        if v in cols: vts[rd[0] + off + 4] = v
    print('COLs', len(cols), 'vftables', len(vts), 't', int(time.time() - T0), flush=True)
    bound = set(vts) | {a - 4 for a in vts}
    def cls(tdname): return tdname[4:]        # '.?AVCFoo@@' -> 'CFoo@@'
    seen = set(); vname = {}; amb = 0
    for vt, col in sorted(vts.items()):
        o, td, chd, nm = cols[col]; c = cls(nm)
        cands = set()
        if o == 0 and '??_7' + c + '6B@' in nameset: cands.add('6B@')
        if not cands:
            nb = MR.u32(chd + 8) or 0; arr = MR.u32(chd + 12) or 0
            for i in range(min(nb, 64)):
                bcd = MR.u32(arr + 4 * i)
                if bcd is None: break
                btd = MR.u32(bcd); md = MR.u32(bcd + 8); pd = MR.u32(bcd + 12)
                if btd is None or md != o or pd != 0xFFFFFFFF: continue
                bn = MR.cstr(btd + 8)
                if bn.startswith('.?A') and '??_7' + c + '6B' + cls(bn) + '@' in nameset: cands.add('6B' + cls(bn) + '@')
        if len(cands) == 1:
            suf = cands.pop(); vname[vt] = '??_7' + c + suf; out.append((vt, 'data', 'rt7', vname[vt]))
            if '??_R4' + c + suf in nameset: out.append((col, 'data', 'rt4', '??_R4' + c + suf))
        elif cands: amb += 1
        for key, addr, n in (('rt0', td, '??_R0' + nm[1:] + '@8'), ('rt3', chd, '??_R3' + c + '8'), ('rt2', MR.u32(chd + 12), '??_R2' + c + '8')):
            if addr and (key, addr) not in seen and n in nameset: seen.add((key, addr)); out.append((addr, 'data', key, n))
    print('vftables named', len(vname), 'ambiguous', amb, flush=True)
    # 2. slots
    def rslots(vt):
        s = []; a = vt
        while True:
            v = MR.u32(a)
            if v is None or not (R.tlo <= v < R.thi) or (a != vt and a in bound): break
            s.append(v); a += 4
        return s
    def dslots(tag, va):
        I, M, pub, by, keys = don[tag]; s = []; a = va
        while True:
            v = M.u32(a)
            if v is None or not (I.tlo <= v < I.thi) or (a != va and a in pub): break
            s.append(thunk(M, I, v) if tag == 'W' else v); a += 4
        return s
    pvotes = collections.defaultdict(lambda: {'E': [], 'W': []})      # common prefix of vftables whose slot counts differ (rules vp*)
    votes = collections.defaultdict(lambda: {'E': [], 'W': []}); stat = collections.Counter()
    for vt, n in vname.items():
        rs = rslots(vt)
        for tag in 'EW':
            I, M, pub, by, keys = don[tag]; d = by.get(n, [])
            if len(d) != 1: stat[tag + '_novt'] += 1; continue
            ds = dslots(tag, d[0])
            pre = len(ds) != len(rs); stat[tag + ('_count_differs' if pre else '_paired')] += 1
            for r, x in zip(rs, ds):
                ns = frozenset(nn for nn, _ in pub.get(x, []))
                if ns and '__purecall' not in ns: (pvotes if pre else votes)[r][tag].append(ns)
    for r, v in sorted(list(votes.items()) + [(r, v) for r, v in pvotes.items() if r not in votes]):
        px = 'vp' if r not in votes else 'vs'
        def common(l): return frozenset.intersection(*l) if l else frozenset()
        e, w = common(v['E']), common(v['W'])
        if v['E'] and v['W']:
            rule, ns = (px + '2', e & w) if e & w else (px + 'X', frozenset().union(*v['E'], *v['W']))
        elif v['E']: rule, ns = (px + 'E', e) if e else (px + 'X', frozenset().union(*v['E']))
        else: rule, ns = (px + 'W', w) if w else (px + 'X', frozenset().union(*v['W']))
        out.append((r, 'code', rule, ' '.join(sorted(ns)[:12])))
    print('slot pairing', dict(stat), 'targets', len(votes), 't', int(time.time() - T0), flush=True)
    # precision against the tracker (independent: nothing above read it)
    sys.path.insert(0, REPO + '/tools/decomp_pipeline'); import naming_status as ns_
    trk = {r['address']: r for r in csv.DictReader(open(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv', encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE)}
    prec = collections.defaultdict(lambda: [0, 0]); out.sort()
    for a, kind, rule, names in out:
        t = trk.get('%08x' % a)
        if t and t['status'] == 'agree_pdb': prec[rule][0 if ns_.norm(t['symbol']) in {ns_.norm(x) for x in names.split(' ')} else 1] += 1
    with open(OUT + '/VT_PRECISION.tsv', 'w') as f:
        f.write('rule\trows\ttracker_agree\ttracker_disagree\tprecision\n'); cnt = collections.Counter(x[2] for x in out)
        for k in sorted(cnt):
            y, n = prec[k]; f.write('%s\t%d\t%d\t%d\t%s\n' % (k, cnt[k], y, n, '%.4f' % (y / (y + n)) if y + n else ''))
    per = 20000
    for i in range(0, len(out), per):
        with gzip.open(OUT + '/vt_pairs_%02d.tsv.gz' % (i // per), 'wt') as f:
            f.write('retail\tkind\trule\tnames\n')
            for a, kind, rule, names in out[i:i + per]: f.write('%08x\t%s\t%s\t%s\n' % (a, kind, rule, names))
    print(open(OUT + '/VT_PRECISION.tsv').read())


if __name__ == '__main__':
    main()
