#!/usr/bin/env python3
"""match_fw.py OUT: FableWin.exe (debug build + FableWin.pdb) as the second donor.

No byte or shape match is possible against a debug build, but the order of the calls a function makes survives. For every retail
function whose name is known (tracker agree_pdb, match_prop.py strong pairs, match_vt.py vs2 slots) and sits on exactly one FableWin
function, align the two call sequences on the callees whose names are already placed in retail (difflib matching blocks). In a gap
between two anchors (or the ends), if exactly one retail callee is unnamed and exactly one FableWin callee has a name placed nowhere
in retail, that is a vote: retail callee = FableWin callee's name. Incremental-link jump thunks are resolved first.
Vote classes (FW_PRECISION.tsv, measured on withheld tracker seeds when HOLDOUT is set, else leave-one-out):
  fw3 / fw2 / fw1   3+ / 2 / 1 distinct referrers, unanimous        ...x  contested
  +e   the Ego_r propagation (match_prop.py) names the same address with the same name ; -e  it names it differently
Env: as match_vt.py, plus STARTS_GZ, HOLDOUT. Scratch output only (PDB-derived; never commit).
"""
import sys, os, csv, gzip, glob, collections, difflib, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import match_bytes as mb, match_fuzzy as mf, match_vt as mvt
csv.field_size_limit(10 ** 9)


def main():
    T0 = time.time(); OUT = sys.argv[1]; REPO = os.environ['REPO']; R = mf.img('R'); W = mf.img('W'); MW = mvt.Mem(W)
    sys.path.insert(0, REPO + '/tools/decomp_pipeline'); import naming_status as ns_; norm = ns_.norm
    pubW, _ = mvt.publics('FABLEWIN', W); wname = collections.defaultdict(set); wfun = {}
    for va, l in pubW.items():
        for n, _f in l: wname[va].add(norm(n))
    for l in open(REPO + '/ghidra_out/fablewin_obj_functions.tsv', encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        try: va, sz = int(p[2], 16), int(p[3])
        except Exception: continue
        if sz > 0 and W.tlo <= va < W.thi: wfun[va] = max(wfun.get(va, 0), sz)
        if len(p) > 6 and p[6]: wname[va].add(norm(p[6]))
    byW = collections.defaultdict(set)
    for va in wfun:
        for n in wname.get(va, ()): byW[n].add(va)
    rfun = {}
    for l in gzip.open(os.environ['STARTS_GZ'], 'rt'):
        p = l.split('\t')
        try: a, sz = int(p[0], 16), int(p[1])
        except Exception: continue
        if p[2] == 'function' and sz > 0 and R.tlo <= a < R.thi: rfun[a] = sz
    FR = mf.features('R', rfun.items()); FW = mf.features('W', wfun.items())
    print('features R', len(FR), 'W', len(FW), 't', int(time.time() - T0), flush=True)
    trk = {int(r['address'], 16): r for r in csv.DictReader(open(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv', encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE) if len(r['address']) == 8}
    name = {}                                                   # retail address -> placed name
    for a, r in trk.items():
        if r['status'] == 'agree_pdb' and not mf.held(a): name[a] = norm(r['symbol'])
    ego = {}
    for fn in sorted(glob.glob(OUT + '/prop_pairs_*.tsv.gz')):
        for r in csv.DictReader(gzip.open(fn, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE):
            a = int(r['retail'], 16); ns = {norm(n) for n in r['names'].split(' ') if n and n[1:2] != ':'}; ego[a] = (r['class'], ns)
            if a not in name and len(ns) == 1 and '!' not in r['class'] and (r['seed'] or r['class'].rstrip('~').endswith('s') or r['shape'] in ('S1', 'S2')): name[a] = next(iter(ns))
    for fn in sorted(glob.glob(OUT + '/vt_pairs_*.tsv.gz')) + sorted(glob.glob(OUT + '/cf_pairs_*.tsv.gz')):
        for r in csv.DictReader(gzip.open(fn, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE):
            a = int(r['retail'], 16)
            if r['rule'] in ('vs2', 'cf2', 'cfE', 'cfW') and a not in name and ' ' not in r['names']: name[a] = norm(r['names'])
    tcache = {}
    def res(v):
        if v not in tcache: tcache[v] = mvt.thunk(MW, W, v)
        return tcache[v]
    votes = collections.defaultdict(lambda: collections.defaultdict(set))      # retail target -> frozenset(names) -> referrers
    stat = collections.Counter()
    for rounds in range(3):
        placed = set(name.values()); new = 0
        ids = {}
        def tid(n): return ids.setdefault(n, len(ids))
        for r, n in list(name.items()):
            ws = byW.get(n, ())
            if len(ws) != 1 or r not in FR: continue
            w = next(iter(ws)); fw = FW.get(w)
            if not fw: continue
            rc = [c for c in FR[r][5] if not (r <= c < r + rfun[r])]; wc = [res(c) for c in fw[5]]; wc = [c for c in wc if not (w <= c < w + wfun[w])]
            if not rc or not wc or len(rc) * len(wc) > 400000: continue
            rs = [tid(name[c]) if c in name else -1 - i for i, c in enumerate(rc)]
            ws_ = []
            for j, c in enumerate(wc):
                pn = [x for x in wname.get(c, ()) if x in placed]
                ws_.append(tid(sorted(pn)[0]) if pn else -100000 - j)
            blocks = difflib.SequenceMatcher(None, rs, ws_, autojunk=False).get_matching_blocks(); pi = pj = 0
            for bi, bj, bn in blocks:              # the last block is the (len, len, 0) sentinel: the tail gap
                ur = {c for c in rc[pi:bi] if c not in name}
                uw = {c for c, t in zip(wc[pj:bj], ws_[pj:bj]) if t < 0 and wname.get(c)}
                if len(ur) == 1 and len(uw) == 1 and len([c for c in rc[pi:bi] if c in name]) == 0:
                    votes[next(iter(ur))][frozenset(wname[next(iter(uw))])].add(r); stat['votes'] += 1
                pi, pj = bi + bn, bj + bn
        for a, dv in votes.items():                # fixpoint: 2+ unanimous referrers, one name, becomes an anchor
            if a in name or len(dv) != 1: continue
            ns, refs = next(iter(dv.items()))
            if len(refs) >= 2 and len(ns) == 1: name[a] = next(iter(ns)); new += 1
        print('round', rounds, 'voted', len(votes), 'new anchors', new, 't', int(time.time() - T0), flush=True)
        if not new: break

    def klass(a):
        dv = votes[a]; best = max(dv, key=lambda k: len(dv[k])); nb = len(dv[best]); ag = sum(len(v) for v in dv.values()) - nb
        c = 'fw' + ('3' if nb >= 3 else str(nb)) + ('x' if ag else '')
        if a in ego and '!' not in ego[a][0]: c += '+e' if ego[a][1] & best else '-e'
        return c, best
    prec = collections.defaultdict(lambda: [0, 0])
    for a in votes:
        t = trk.get(a)
        if not t or t['status'] != 'agree_pdb' or (mf.HOLD and not mf.held(a)): continue
        # without HOLDOUT a tracked address is an anchor and never gets a vote, so the table is empty: run with HOLDOUT
        c, best = klass(a); prec[c][0 if norm(t['symbol']) in best else 1] += 1
    with open(OUT + '/FW_PRECISION.tsv', 'w') as f:
        f.write('vote_class\tagree\tdisagree\tprecision\n')
        for k, (y, n) in sorted(prec.items()): f.write('%s\t%d\t%d\t%.4f\n' % (k, y, n, y / (y + n)))
    for old in glob.glob(OUT + '/fw_pairs_*.tsv.gz'): os.remove(old)
    keys = sorted(votes); per = 8000
    for i in range(0, max(len(keys), 1), per):
        with gzip.open(OUT + '/fw_pairs_%02d.tsv.gz' % (i // per), 'wt') as f:
            f.write('retail\tkind\trule\tnames\n')
            for a in keys[i:i + per]:
                c, best = klass(a); f.write('%08x\tcode\t%s\t%s\n' % (a, c, ' '.join(sorted(best)[:8])))
    print(dict(stat), open(OUT + '/FW_PRECISION.tsv').read(), 'seconds', int(time.time() - T0))


if __name__ == '__main__':
    main()
