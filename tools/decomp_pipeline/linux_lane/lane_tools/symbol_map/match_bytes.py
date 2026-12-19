#!/usr/bin/env python3
"""match_bytes.py OUT: place Ego_r.pdb names on retail Fable.exe addresses by masked code bytes plus reference propagation.

Run: python3 -I match_bytes.py OUT   (env: FABLE_EXE, EGO_R_EXE, EGO_R_PDB, REPO, optional STARTS_GZ = extra retail start list)
Inputs are read only; everything is written under OUT (scratch; PDB-derived, never commit).

Method
  1. Donor symbols: every S_PUB32 of Ego_r.pdb (functions and data), seg:off -> VA with ego_r.exe's section table; function
     extents from ghidra_out/egor_obj_functions.tsv (module-stream procs: va, code_size).
  2. Masking (capstone, same rule on both images): a 4-byte displacement or immediate whose value lies inside the image is zeroed
     and recorded as a reference; the rel32 of E8 / E9 is zeroed and its target recorded. Everything else stays.
  3. Candidates: retail starts = manifest functions + tracker addresses + rtti vtable slots + every E8 target in .text
     (+ STARTS_GZ). Index by the masked prefix up to the first instruction boundary >= 12 bytes; verify the donor's whole length.
  4. Tiers
       B1 bytes_unique      one donor function <-> one retail start, length >= 16
       B2 bytes+ref         masked bytes equal and a matched caller/referrer points donor->retail the same way (resolves folds/short bodies)
       R2 ref_multi         bodies differ (or data); >= 2 distinct matched referrers agree, none disagree
       R1 ref_single        one matched referrer, none disagree
     B2 / B1 pairs propagate their references (fixpoint). R pairs do not.
"""
import sys, os, struct, csv, gzip, json, collections, bisect, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'pydeps'))
import pefile, capstone
from capstone import x86_const as X
csv.field_size_limit(10 ** 9)
T0 = time.time()
OUT = sys.argv[1] if len(sys.argv) > 1 else os.environ.get('OUT', '.'); os.makedirs(OUT, exist_ok=True)
REPO = os.environ['REPO']


class Img:
    def __init__(self, path):
        pe = pefile.PE(path, fast_load=True); self.base = pe.OPTIONAL_HEADER.ImageBase
        self.lo = self.base + 0x1000; self.hi = self.base + pe.OPTIONAL_HEADER.SizeOfImage
        self.secs = [(self.base + s.VirtualAddress, s.Misc_VirtualSize, s.get_data(), s.Name.strip(b'\0').decode()) for s in pe.sections]
        t = next(x for x in self.secs if x[3] == '.text'); self.tlo, self.thi, self.text = t[0], t[0] + min(t[1], len(t[2])), t[2]
        self.segva = [s[0] for s in self.secs]

    def code(self, va, n):
        o = va - self.tlo
        return self.text[o:o + n] if 0 <= o and o + n <= len(self.text) else b''


MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); MD.detail = True


def mask(img, va, n, want_refs=True, stop_at=None):
    """Masked bytes of [va, va+n) and the reference list. stop_at: return at the first boundary >= stop_at (prefix key).
    Returns (masked bytes, refs, end offset) ; end offset != n means the range does not end on an instruction boundary."""
    buf = img.code(va, n + 15 if stop_at else n)
    if not buf: return b'', [], -1
    out = bytearray(); refs = []; off = 0
    for ins in MD.disasm(buf, va):
        if off >= n or (stop_at and off >= stop_at): break
        b = bytearray(ins.bytes); e = ins.encoding
        if b[0] in (0xE8, 0xE9) and ins.size == 5:
            refs.append(ins.operands[0].imm & 0xFFFFFFFF); b[1:5] = b'\0\0\0\0'
        else:
            if e.disp_size == 4:
                v = struct.unpack_from('<I', b, e.disp_offset)[0]
                if img.lo <= v < img.hi: refs.append(v); b[e.disp_offset:e.disp_offset + 4] = b'\0\0\0\0'
            if e.imm_size == 4 and not (0x0F == b[0] and 0x80 <= b[1] <= 0x8F):
                v = struct.unpack_from('<I', b, e.imm_offset)[0]
                if img.lo <= v < img.hi: refs.append(v); b[e.imm_offset:e.imm_offset + 4] = b'\0\0\0\0'
        out += b; off += ins.size
    return bytes(out), refs, off


def pdb_publics(path, img, data=None):
    """S_PUB32 names by address. data: optional dict filled with S_LDATA32 / S_GDATA32 names (undecorated) by address."""
    f = open(path, 'rb'); sb = f.read(56)
    bs, fpm, nb, ndb, _, bma = struct.unpack('<6I', sb[32:56])
    def blk(i): f.seek(i * bs); return f.read(bs)
    nd = (ndb + bs - 1) // bs
    f.seek(bma * bs); dblocks = struct.unpack(f'<{nd}I', f.read(4 * nd))
    d = b''.join(blk(i) for i in dblocks)[:ndb]
    ns = struct.unpack('<I', d[:4])[0]; sizes = struct.unpack(f'<{ns}I', d[4:4 + 4 * ns]); pos = 4 + 4 * ns; sb_ = []
    for s in sizes:
        n = 0 if s == 0xFFFFFFFF else (s + bs - 1) // bs
        sb_.append(struct.unpack(f'<{n}I', d[pos:pos + 4 * n])); pos += 4 * n
    def stream(i): return b''.join(blk(b) for b in sb_[i])[:sizes[i]]
    dbi = stream(3); sym = struct.unpack('<H', dbi[20:22])[0]; r = stream(sym); i = 0; out = collections.defaultdict(list)
    while i + 4 <= len(r):
        ln, k = struct.unpack('<HH', r[i:i + 4])
        if k == 0x110e:
            fl, o, s = struct.unpack('<IIH', r[i + 4:i + 14]); nm = r[i + 14:i + 2 + ln].split(b'\0')[0].decode('latin1')
            if 1 <= s <= len(img.segva): out[img.segva[s - 1] + o].append((nm, fl & 2))
        elif data is not None and k in (0x110c, 0x110d):
            ti, o, s = struct.unpack('<IIH', r[i + 4:i + 14]); nm = r[i + 14:i + 2 + ln].split(b'\0')[0].decode('latin1')
            if 1 <= s <= len(img.segva): data.setdefault(img.segva[s - 1] + o, set()).add(('L:' if k == 0x110c else 'G:') + nm)
        i += 2 + ln
    return out


def main():
    R = Img(os.environ['FABLE_EXE']); D = Img(os.environ['EGO_R_EXE'])
    pub = pdb_publics(os.environ['EGO_R_PDB'], D)
    print('donor publics', sum(len(v) for v in pub.values()), 'addresses', len(pub), flush=True)
    # donor function extents
    dfun = {}
    for l in open(REPO + '/ghidra_out/egor_obj_functions.tsv', encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        try: va, sz = int(p[2], 16), int(p[3])
        except Exception: continue
        if sz > 0 and D.tlo <= va < D.thi: dfun[va] = max(dfun.get(va, 0), sz)
        if len(p) > 6 and p[6] and not any(n == p[6] for n, _ in pub.get(va, [])): pub[va].append((p[6], 2))
        elif len(p) > 5 and va not in pub: pub[va].append(('proc:' + p[5], 2))
    print('donor functions', len(dfun), flush=True)
    # retail starts
    starts = set()
    def addcol(path, col):
        for r in csv.DictReader(open(path, encoding='utf-8', errors='replace'), delimiter='\t'):
            try: a = int(r[col], 16)
            except Exception: continue
            if R.tlo <= a < R.thi: starts.add(a)
    addcol(REPO + '/rebuild/manifest/functions.tsv', 'address'); addcol(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv', 'address')
    addcol(REPO + '/rebuild/manifest/rtti-vtables-full.tsv', 'func_va')
    t = R.text; i = t.find(b'\xE8')
    while i != -1 and i + 5 <= len(t):
        tg = (R.tlo + i + 5 + struct.unpack_from('<i', t, i + 1)[0]) & 0xFFFFFFFF
        if R.tlo <= tg < R.thi: starts.add(tg)
        i = t.find(b'\xE8', i + 1)
    if os.environ.get('STARTS_GZ'):
        for l in gzip.open(os.environ['STARTS_GZ'], 'rt'):
            try: a = int(l.split('\t')[0], 16)
            except Exception: continue
            if R.tlo <= a < R.thi: starts.add(a)
    print('retail candidate starts', len(starts), 't', int(time.time() - T0), flush=True)
    KEY = 12; LEVELS = (12, 32, 64, 128)
    idx = {k: collections.defaultdict(list) for k in LEVELS}
    for s in starts:
        for k in LEVELS:
            m, _, off = mask(R, s, k + 16, stop_at=k)
            if off >= k: idx[k][m].append(s)
            else: break
    short = collections.defaultdict(list)     # exact short bodies: looked up by trying the donor's full masked body
    print('retail index', [len(v) for v in idx.values()], 't', int(time.time() - T0), flush=True)
    # donor masks and candidate verification
    dmask = {}; cand = {}; rcand = collections.defaultdict(list)
    rshort = None
    for n, (va, sz) in enumerate(sorted(dfun.items())):
        m, refs, off = mask(D, va, sz)
        if n % 5000 == 0: print(' donor', n, 't', int(time.time() - T0), flush=True)
        if off != sz: continue
        dmask[va] = (m, refs)
        if sz >= KEY:
            cs = []
            for lv in reversed(LEVELS):
                if sz < lv: continue
                k, _, ko = mask(D, va, sz, stop_at=lv)
                if ko >= lv and ko <= sz: cs = idx[lv].get(k, []); break
        else:
            if rshort is None:
                rshort = collections.defaultdict(list)
                for s in starts:
                    b, _, o = mask(R, s, 16)
                    # every boundary prefix shorter than KEY
                    pos = 0
                    for ins in MD.disasm(R.code(s, 16), s):
                        pos += ins.size
                        if pos >= KEY: break
                        rshort[b[:pos]].append(s)
            cs = rshort.get(m, [])
        ok = []
        for s in cs:
            if sz >= KEY:
                rm, rrefs, ro = mask(R, s, sz)
                if ro == sz and rm == m and len(rrefs) == len(refs): ok.append(s)
            else: ok.append(s)
        if ok:
            cand[va] = ok
            for s in ok: rcand[s].append(va)
        if n % 10000 == 0: print(' donor', n, 't', int(time.time() - T0), flush=True)
    print('donor masked', len(dmask), 'with retail candidates', len(cand), 'retail starts hit', len(rcand), flush=True)
    # tiers
    pair = {}      # retail -> (donor, tier)
    used = {}
    def accept(r, d, tier):
        if r in pair or d in used: return False
        pair[r] = (d, tier); used[d] = r; return True
    queue = []
    for d, rs in cand.items():
        if len(rs) == 1 and len(rcand[rs[0]]) == 1 and dfun[d] >= 16:
            if accept(rs[0], d, 'B1'): queue.append((rs[0], d))
    print('B1', len(pair), flush=True)
    votes = collections.defaultdict(lambda: collections.defaultdict(set))   # retail target -> donor target -> referrers
    b2 = 0
    while queue:
        nxt = []
        for r, d in queue:
            m, drefs = dmask[d]
            if dfun[d] < KEY: continue      # a short body's references cannot be re-read reliably at retail length
            _, rrefs, _ = mask(R, r, dfun[d])
            if len(rrefs) != len(drefs): continue
            for rt, dt in zip(rrefs, drefs): votes[rt][dt].add(r)
        for rt, dv in votes.items():
            if rt in pair or len(dv) != 1: continue
            dt = next(iter(dv))
            if dt in used: continue
            if rt in cand.get(dt, ()):
                if accept(rt, dt, 'B2'): nxt.append((rt, dt)); b2 += 1
        queue = nxt
    print('B2', b2, 'votes on', len(votes), 't', int(time.time() - T0), flush=True)
    rows = []
    for r, (d, tier) in pair.items(): rows.append((r, d, tier, 0, 0))
    conf = 0
    for rt, dv in votes.items():
        if rt in pair: continue
        tot = sum(len(v) for v in dv.values()); best = max(dv, key=lambda k: len(dv[k])); nb = len(dv[best])
        if len(dv) > 1:
            conf += 1; rows.append((rt, best, 'RX', nb, tot - nb)); continue
        if best in used: rows.append((rt, best, 'RD', nb, 0)); continue      # donor already placed elsewhere (fold / duplicate)
        rows.append((rt, best, 'R2' if nb >= 2 else 'R1', nb, 0))
    with gzip.open(OUT + '/bytes_pairs.tsv.gz', 'wt') as f:
        f.write('retail\tdonor\ttier\tvotes\tagainst\tdonor_size\tin_text\tnames\n')
        for r, d, tier, nb, ag in sorted(rows):
            nm = ' '.join(sorted({n for n, _ in pub.get(d, [])}))
            f.write('%08x\t%08x\t%s\t%d\t%d\t%d\t%d\t%s\n' % (r, d, tier, nb, ag, dfun.get(d, 0), R.tlo <= r < R.thi, nm))
    c = collections.Counter(t for _, _, t, _, _ in rows)
    json.dump({'tiers': c, 'donor_functions': len(dfun), 'retail_starts': len(starts), 'seconds': int(time.time() - T0), 'conflicts': conf}, open(OUT + '/bytes_summary.json', 'w'), indent=1)
    print(dict(c), 'seconds', int(time.time() - T0))


if __name__ == '__main__':
    main()
