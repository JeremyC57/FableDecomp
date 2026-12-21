#!/usr/bin/env python3
"""name_proposal_check.py DIR : check a name-research agent's DIR/PROPOSALS.tsv against DIR/ROWS.tsv (run from the repo root).

Columns of PROPOSALS.tsv: address, verdict, proposed, kind, evidence1, evidence2, twins, note.
 verdict  PROVEN (two sources, or in a PDB name set) | PLACED (a PDB name, but which of the identical bodies it belongs to is a best guess:
          the row goes into rebuild/oracles/placement_guesses.tsv and counts as descriptive) | DESCRIPTIVE (one source or best guess) | GENERATE (no evidence) | OPEN (conflict / ruling)
 kind     pdb | std | sdk | map | caller | style | -
Checks: every listed row exactly once, no other row; PROVEN pdb spellings really are in a PDB name set; the spelling is no other address's self
and is proposed once; no DESCRIPTIVE / GENERATE over a self that is already a PDB name; no placeholder spelling; PROVEN rows cite two sources unless kind is pdb;
every PROVEN / PLACED / DESCRIPTIVE row says whether the body has twins. Exit 1 on any error."""
import sys, os, csv, re, collections
sys.path.insert(0, 'tools/decomp_pipeline')
import naming_status as N

def main():
    d = sys.argv[1]; rd = lambda f: list(csv.DictReader(open(os.path.join(d, f), encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE))
    rows = {r['address'] for r in rd('ROWS.tsv')}; P = rd('PROPOSALS.tsv'); ps = N.pdb_sets(); own = collections.defaultdict(set); self_ = {}
    for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
        p = l.rstrip('\n').split('\t'); own[p[1]].add(p[0]); self_[p[0]] = p[1]
    err = []; e = lambda a, m: err.append('%s\t%s' % (a, m)); seen = collections.Counter(r['address'] for r in P); use = collections.defaultdict(set)
    for a in sorted(rows-set(seen)): e(a, 'missing')
    for a, n in seen.items():
        if a not in rows: e(a, 'not in ROWS.tsv')
        if n > 1: e(a, 'listed %d times' % n)
    for r in P:
        a, v, s = r['address'], r['verdict'], (r['proposed'] or '').strip()
        if v not in ('PROVEN', 'PLACED', 'DESCRIPTIVE', 'GENERATE', 'OPEN'): e(a, 'bad verdict %s' % v); continue
        if v in ('PROVEN', 'PLACED', 'DESCRIPTIVE'):
            if not re.match(r'[?_@A-Za-z]\S*$', s): e(a, 'no decorated spelling'); continue
            use[s].add(a)
            if own[s]-{a}: e(a, 'TAKEN by %s: %s' % (','.join(sorted(own[s]-{a})), s[:90]))
            if N.STANDIN.search(s): e(a, 'placeholder spelling %s' % s[:90])
            if (v == 'PLACED' or v == 'PROVEN' and r['kind'] == 'pdb') and s not in ps: e(a, 'not in any PDB name set: %s' % s[:90])
            if v == 'PROVEN' and r['kind'] != 'pdb' and len((r['evidence2'] or '').strip()) < 8: e(a, 'PROVEN needs a second source')
            if v == 'DESCRIPTIVE' and s in ps: e(a, 'is a PDB name, so say PROVEN / pdb, PLACED or OPEN: %s' % s[:90])
            if not (r['twins'] or '').strip(): e(a, 'twins column empty')
        if v in ('PLACED', 'DESCRIPTIVE', 'GENERATE') and self_.get(a) in ps: e(a, 'current self is a PDB name')
        if len((r['evidence1'] or '').strip()) < 8: e(a, 'no evidence / reason given')
    for s, l in use.items():
        if len(l) > 1: e(','.join(sorted(l)), 'same spelling proposed twice: %s' % s[:90])
    print('\n'.join(err)); print('PROPOSALS %s: %d of %d rows, %s, %d errors' % ('BAD' if err else 'OK', len(seen), len(rows), dict(collections.Counter(r['verdict'] for r in P)), len(err)))
    return 1 if err else 0

if __name__ == '__main__': sys.exit(main())
