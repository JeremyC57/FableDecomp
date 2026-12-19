#!/usr/bin/env python3
"""match_prop.py OUT: anchored reference propagation. Seeds = the tracker's settled PDB names (agree_pdb) whose spelling is at one
Ego_r address, plus match_fuzzy's F1 shape seeds. Every seed pair (retail function, donor function) votes for the identity of what
it references: call targets in order, and in-image data references in order.

Run: python3 -I match_prop.py OUT   (same env as match_fuzzy.py). Scratch output only (PDB-derived; never commit).
Vote strength: `s` the pair has equal S2 shape (positions correspond exactly); `c` only the number of call sites (data refs) is
equal, so order is assumed. A target is accepted (and becomes a seed, fixpoint) when
   A  >= 2 distinct referrers, unanimous                       B  1 referrer of strength s and equal S2 shape of the target itself
Precision is measured leave-one-out on the tracker: for every settled agree_pdb address, do the votes of its referrers name the
tracker's symbol? (PRECISION.tsv, by vote class). Output prop_pairs.tsv.gz: every voted retail address, its class and the names.
"""
import sys, os, csv, gzip, json, collections, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import match_fuzzy as mf, match_bytes as mb, match_vt as mvt
csv.field_size_limit(10 ** 9)


def main():
    T0 = time.time(); OUT = sys.argv[1]; REPO = os.environ['REPO']; D = mf.img('D'); R = mf.img('R')
    pub, sdata = mvt.publics('EGO_R', D); pub = collections.defaultdict(list, pub); dfun = {}
    for l in open(REPO + '/ghidra_out/egor_obj_functions.tsv', encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        try: va, sz = int(p[2], 16), int(p[3])
        except Exception: continue
        if sz > 0 and D.tlo <= va < D.thi: dfun[va] = max(dfun.get(va, 0), sz)
        if len(p) > 6 and p[6] and not any(n == p[6] for n, _ in pub.get(va, [])): pub[va].append((p[6], 2))
    byname = collections.defaultdict(set)
    for va, ns in pub.items():
        for n, _ in ns: byname[n].add(va)
    rfun = {}
    for l in gzip.open(os.environ['STARTS_GZ'], 'rt'):
        p = l.split('\t')
        try: a, sz = int(p[0], 16), int(p[1])
        except Exception: continue
        if p[2] == 'function' and sz > 0 and R.tlo <= a < R.thi: rfun[a] = sz
    FD = mf.features('D', dfun.items()); FR = mf.features('R', rfun.items())
    trk = {int(r['address'], 16): r for r in csv.DictReader(open(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv', encoding='utf-8', errors='replace'), delimiter='\t') if len(r['address']) == 8}
    pair = {}; used = collections.defaultdict(set); how = {}
    for a, r in trk.items():
        if r['status'] == 'agree_pdb' and len(byname.get(r['symbol'], ())) == 1 and not mf.held(a):
            d = next(iter(byname[r['symbol']])); pair[a] = d; used[d].add(a); how[a] = 'T'
    nseed_t = len(pair)
    for r in csv.DictReader(gzip.open(OUT + '/fuzzy_pairs.tsv.gz', 'rt'), delimiter='\t'):
        a, d = int(r['retail'], 16), int(r['donor'], 16)
        if r['tier'] == 'F1' and a not in pair and d not in used and a not in trk: pair[a] = d; used[d].add(a); how[a] = 'F1'
    import glob
    for fn in sorted(glob.glob(OUT + '/vt_pairs_*.tsv.gz')) + sorted(glob.glob(OUT + '/cf_pairs_*.tsv.gz')):          # vftable slots named by both donors (match_vt.py; tracker-independent)
        for r in csv.DictReader(gzip.open(fn, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE):
            a = int(r['retail'], 16); ds = {d for n in r['names'].split(' ') for d in byname.get(n, ())}
            if r['rule'] in ('vs2', 'cf2', 'cfE', 'cfW') and a not in pair and len(ds) == 1 and a in rfun:
                d = ds.pop(); pair[a] = d; used[d].add(a); how[a] = 'V'
    MR = mvt.Mem(R); MD_ = mvt.Mem(D)
    def lit_ok(a, b):          # a string literal / const data vote needs equal bytes in both images
        if not any(n.startswith('??_C@') for n, _ in pub.get(b, [])): return True
        sa, sb = MR.sec(a), MD_.sec(b)
        if not sa or not sb: return False
        x = sa[2][a - sa[0]:a - sa[0] + 24]; y = sb[2][b - sb[0]:b - sb[0] + 24]
        return x == y
    print('seeds tracker', nseed_t, 'shape', len(pair) - nseed_t, 't', int(time.time() - T0), flush=True)
    votes = collections.defaultdict(lambda: collections.defaultdict(dict))      # retail target -> donor target -> {referrer: strength}
    def spread(r):
        fr = FR.get(r); fd = FD.get(pair[r]); out = []
        if not fr or not fd: return out
        st = 's' if fr[4] == fd[4] else 'c'
        for k in (5, 6):
            if fr[k] and len(fr[k]) == len(fd[k]):
                for a, b in zip(fr[k], fd[k]):
                    if a != r and lit_ok(a, b): votes[a][b][r] = st; out.append(a)
        return out
    queue = list(pair); rounds = 0
    while queue:
        rounds += 1; touched = set()
        for r in queue: touched.update(spread(r))
        queue = []
        for a in touched:
            if a in pair: continue
            dv = votes[a]
            if len(dv) != 1: continue
            b, refs = next(iter(dv.items()))
            if b not in pub or (b in used and not (R.tlo <= a < R.thi)): pass
            fr = FR.get(a); fd = FD.get(b)
            if len(refs) >= 2: h = 'A'
            elif fr and fd and fr[4] == fd[4] and 's' in refs.values(): h = 'B'
            else: continue
            if not (fr and fd): continue      # data: recorded from the votes, never a seed
            pair[a] = b; used[b].add(a); how[a] = h; queue.append(a)
    print('pairs', dict(collections.Counter(how.values())), 'rounds', rounds, 't', int(time.time() - T0), flush=True)

    def klass(a):
        dv = votes.get(a)
        if not dv: return None
        best = max(dv, key=lambda k: len(dv[k])); nb = len(dv[best]); ag = sum(len(v) for v in dv.values()) - nb
        ns = sum(1 for v in dv[best].values() if v == 's')
        fr = FR.get(a); fd = FD.get(best)
        shape = 'S1' if fr and fd and fr[3] == fd[3] else 'S2' if fr and fd and fr[4] == fd[4] else '-'
        n = '3+' if nb >= 3 else str(nb)
        return best, 'v%s%s%s' % (n, 's' if ns else 'c', '' if not ag else ('!' if ag * 3 >= nb else '~')), shape, nb, ag
    # leave-one-out precision on the tracker's settled PDB names
    prec = collections.defaultdict(lambda: [0, 0])
    for a, r in trk.items():
        if r['status'] != 'agree_pdb' or (mf.HOLD and not mf.held(a)): continue
        k = klass(a)
        if not k: continue
        best, c, shape, nb, ag = k; names = {n for n, _ in pub.get(best, [])}
        kind = 'code' if R.tlo <= a < R.thi else 'data'
        prec[(kind, c.split('/')[0], shape)][0 if r['symbol'] in names else 1] += 1
    with open(OUT + '/PRECISION.tsv', 'w') as f:
        f.write('kind\tvote_class\ttarget_shape\tagree\tdisagree\tprecision\n')
        for k, (y, n) in sorted(prec.items()): f.write('%s\t%s\t%s\t%d\t%d\t%.4f\n' % (*k, y, n, y / (y + n)))
    for old in glob.glob(OUT + '/prop_pairs_*.tsv.gz'): os.remove(old)
    keys = sorted(votes); per = 6000
    for i in range(0, len(keys), per):
        with gzip.open(OUT + '/prop_pairs_%02d.tsv.gz' % (i // per), 'wt') as f:
            f.write('retail\tdonor\tclass\tshape\tvotes\tagainst\tin_text\tseed\tnames\n')
            for a in keys[i:i + per]:
                best, c, shape, nb, ag = klass(a)
                nm = ' '.join(sorted({n for n, _ in pub.get(best, [])} | sdata.get(best, set())))
                f.write('%08x\t%08x\t%s\t%s\t%d\t%d\t%d\t%s\t%s\n' % (a, best, c.split('/')[0], shape, nb, ag, R.tlo <= a < R.thi, how.get(a, ''), nm))
    json.dump({'seeds_tracker': nseed_t, 'pairs': collections.Counter(how.values()), 'voted_addresses': len(votes), 'seconds': int(time.time() - T0)}, open(OUT + '/prop_summary.json', 'w'), indent=1)
    print('voted', len(votes), 'seconds', int(time.time() - T0))


if __name__ == '__main__':
    main()
