#!/usr/bin/env python3
"""confirm.py OUT: promote a weak candidate by checking the candidate function's OWN references against the donors.

A weak vote (one referrer, order assumed; a FableWin gap vote; a Codex review-tier name; a unique-bytes match) says "retail X is
N". Independent test: the named things retail X itself references (callees and data whose names are already placed) must be
referenced by the donor function called N.
  cfE   Ego_r's N references every one of them (>= MIN distinct named references, rare ones only: see COMMON)
  cfW   FableWin's N does (thunks resolved; a debug build references a superset)
  cf2   both donors do
  cf0   the candidate fails the test in every donor that has N (kept as evidence against; never a name)
Precision per rule: CF_PRECISION.tsv on the withheld tracker seeds (run with HOLDOUT set).
Env as match_fw.py (+ CODEX_MAP optional). Scratch output only (PDB-derived; never commit).
"""
import sys, os, csv, gzip, glob, collections, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import match_bytes as mb, match_fuzzy as mf, match_vt as mvt
csv.field_size_limit(10 ** 9)
MIN = int(os.environ.get('CF_MIN', '1')); COMMON = int(os.environ.get('CF_COMMON', '200'))      # a reference used by > COMMON retail functions proves nothing


def tsv(p):
    return csv.DictReader((gzip.open if p.endswith('.gz') else open)(p, 'rt', encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE)


def main():
    T0 = time.time(); OUT = sys.argv[1]; REPO = os.environ['REPO']; R = mf.img('R'); W = mf.img('W'); D = mf.img('D'); MW = mvt.Mem(W)
    sys.path.insert(0, REPO + '/tools/decomp_pipeline'); import naming_status as ns_; norm = ns_.norm
    def donor(env, I, objtsv):
        pub, _ = mvt.publics(env, I); nm = collections.defaultdict(set); fun = {}
        for va, l in pub.items():
            for n, _f in l: nm[va].add(norm(n))
        for l in open(REPO + '/ghidra_out/' + objtsv, encoding='utf-8', errors='replace'):
            p = l.rstrip('\n').split('\t')
            try: va, sz = int(p[2], 16), int(p[3])
            except Exception: continue
            if sz > 0 and I.tlo <= va < I.thi: fun[va] = max(fun.get(va, 0), sz)
            if len(p) > 6 and p[6]: nm[va].add(norm(p[6]))
        by = collections.defaultdict(set)
        for va in fun:
            for n in nm.get(va, ()): by[n].add(va)
        return nm, fun, by
    en, efun, eby = donor('EGO_R', D, 'egor_obj_functions.tsv'); wn, wfun, wby = donor('FABLEWIN', W, 'fablewin_obj_functions.tsv')
    rfun = {}
    for l in gzip.open(os.environ['STARTS_GZ'], 'rt'):
        p = l.split('\t')
        try: a, sz = int(p[0], 16), int(p[1])
        except Exception: continue
        if p[2] == 'function' and sz > 0 and R.tlo <= a < R.thi: rfun[a] = sz
    FR = mf.features('R', rfun.items()); FE = mf.features('D', efun.items()); FW = mf.features('W', wfun.items())
    trk = {int(r['address'], 16): r for r in tsv(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv') if len(r['address']) == 8}
    name = {a: norm(r['symbol']) for a, r in trk.items() if r['status'] == 'agree_pdb' and not mf.held(a)}
    cand = collections.defaultdict(set)                         # retail -> candidate names
    for fn in sorted(glob.glob(OUT + '/prop_pairs_*.tsv.gz')):
        for r in tsv(fn):
            a = int(r['retail'], 16); ns = {norm(n) for n in r['names'].split(' ') if n and n[1:2] != ':' and not n.startswith('proc:')}
            strong = '!' not in r['class'] and (r['seed'] or r['class'].rstrip('~').endswith('s') or r['shape'] in ('S1', 'S2'))
            if strong and len(ns) == 1 and a not in name: name[a] = next(iter(ns))
            elif a not in name: cand[a] |= ns
    for fn in sorted(glob.glob(OUT + '/vt_pairs_*.tsv.gz')) + sorted(glob.glob(OUT + '/fw_pairs_*.tsv.gz')) + sorted(glob.glob(OUT + '/cf_pairs_*.tsv.gz')):
        for r in tsv(fn):
            a = int(r['retail'], 16); ns = {norm(n) for n in r['names'].split(' ') if n}
            if r['rule'] in mvt_strong and len(ns) == 1 and a not in name: name[a] = next(iter(ns))
            elif a not in name: cand[a] |= ns
    for fn, col, ok in ((OUT + '/bytes_pairs.tsv.gz', 'names', ('B1', 'B2')), (OUT + '/fuzzy_pairs.tsv.gz', 'names', ('F1', 'F2'))):
        for r in tsv(fn):
            a = int(r['retail'], 16)
            if r['tier'] in ok and a not in name: cand[a] |= {norm(n) for n in r['names'].split(' ') if n and not n.startswith('proc:')}
    cdx_only = set()          # candidates that only Codex's review tier proposes (Codex saw the tracker: scored apart)
    CM = os.environ.get('CODEX_MAP')
    if CM:
        for r in tsv(CM + '/results/needs_review.tsv.gz'):
            a = int(r['address'], 16)
            if a not in name and r['symbol']:
                if a not in cand: cdx_only.add(a)
                cand[a].add(norm(r['symbol']))
    use = collections.Counter()
    for a, f in FR.items():
        for c in set(f[5]) | set(f[6]): use[c] += 1
    tc = {}
    def res(v):
        if v not in tc: tc[v] = mvt.thunk(MW, W, v)
        return tc[v]
    def refs_named(F, nm, va, thunked):
        f = F.get(va); out = set()
        if not f: return None
        for c in list(f[5]) + list(f[6]):
            out |= nm.get(res(c) if thunked else c, set())
        return out
    out = []; prec = collections.defaultdict(lambda: [0, 0]); stat = collections.Counter()
    for a, ns in sorted(cand.items()):
        f = FR.get(a)
        if not f or a in name: continue
        mine = {name[c] for c in set(f[5]) | set(f[6]) if c in name and c != a and use[c] <= COMMON}
        if len(mine) < MIN: stat['too_few_named_refs'] += 1; continue
        res_ = {}
        for n in ns:
            e = [refs_named(FE, en, v, False) for v in eby.get(n, ())]; w = [refs_named(FW, wn, v, True) for v in wby.get(n, ())]
            eo = any(x is not None and mine <= x for x in e) if e else None; wo = any(x is not None and mine <= x for x in w) if w else None
            res_[n] = 'cf2' if eo and wo else 'cfE' if eo else 'cfW' if wo else 'cf0' if (eo is False or wo is False) else None
        good = [n for n, c in res_.items() if c and c != 'cf0']
        if len(good) == 1: rule = res_[good[0]]; nm_ = good[0]
        elif not good and any(c == 'cf0' for c in res_.values()): rule = 'cf0'; nm_ = ' '.join(sorted(ns)[:4])
        else: stat['ambiguous_or_untestable'] += 1; continue
        out.append((a, rule, nm_)); stat[rule] += 1
        t = trk.get(a)
    with open(OUT + '/CF_PRECISION.tsv', 'w') as f_:
        f_.write('rule\tagree\tdisagree\tprecision\n')
        for k, (y, n) in sorted(prec.items()): f_.write('%s\t%d\t%d\t%.4f\n' % (k, y, n, y / (y + n)))
    prev = {}
    for fn in glob.glob(OUT + '/cf_pairs_*.tsv.gz'):          # keep earlier rounds' confirmations (they are anchors now)
        for r in tsv(fn):
            if r['rule'] != 'cf0':
                prev[int(r['retail'], 16)] = (int(r['retail'], 16), r['rule'], r['names'])
                if r.get('origin') == 'codex-only': cdx_only.add(int(r['retail'], 16))
        os.remove(fn)
    got = {x[0] for x in out}; out = sorted(out + [v for a, v in prev.items() if a not in got])
    for a, rule, nm_ in out:
        t = trk.get(a)
        if t and t['status'] == 'agree_pdb' and mf.held(a): prec[rule + ('/codex-only' if a in cdx_only else '/own')][0 if norm(t['symbol']) in nm_.split(' ') else 1] += 1
    with open(OUT + '/CF_PRECISION.tsv', 'w') as f_:
        f_.write('rule\tagree\tdisagree\tprecision\n')
        for k, (y, n) in sorted(prec.items()): f_.write('%s\t%d\t%d\t%.4f\n' % (k, y, n, y / (y + n)))
    per = 8000
    for i in range(0, max(len(out), 1), per):
        with gzip.open(OUT + '/cf_pairs_%02d.tsv.gz' % (i // per), 'wt') as f_:
            f_.write('retail\tkind\trule\tnames\torigin\n')
            for a, rule, nm_ in out[i:i + per]: f_.write('%08x\tcode\t%s\t%s\t%s\n' % (a, rule, nm_, 'codex-only' if a in cdx_only else 'own'))
    print(dict(stat), open(OUT + '/CF_PRECISION.tsv').read(), 'seconds', int(time.time() - T0))


mvt_strong = {'vs2', 'vsE', 'vsW', 'cf2', 'cfE', 'cfW'}
if __name__ == '__main__':
    main()
