#!/usr/bin/env python3
"""tablefix481.py <refscan dir> <batch...>: table lines from a compiled census (tools/ref_scan.py REFS.tsv: rows whose HEAD object names
the old symbol, the renaming rows left out). Per (old s, target t) a batch renames, with W the current table witness of (s, t):
  - no other landed row binds s (REFS status NONE, no row locked by another agent among the candidates):
      `delete s t W` -> TABLE_CHANGES.tsv when W is a row of the batch, else HAND_TABLE_CHANGES.tsv (stale witness, census-proved);
  - other rows still bind s: when W is in the batch (or W no longer binds s) `rewitness s t R` (R = the first still-binding row)
      -> HAND_TABLE_CHANGES.tsv; when W still binds s, nothing;
  - census not conclusive (TOO_MANY / NOT_COMPILED / candidates locked by another agent): when W is in the batch the row is HELD
      (HOLD.tsv), since its line could be neither deleted nor rewitnessed safely; otherwise nothing.
  - `add P t A` (A = the first batch row binding P) when the table has no (P, t) line yet.
Reads rebuild/oracles/reloc_bindings.tsv from the repo (read-only). Writes batches/<b>/{TABLE_CHANGES,HAND_TABLE_CHANGES,HOLD}.tsv."""
import sys, os, csv, collections
R = '/home/user/FableDecomp'; W_ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rs = sys.argv[1]; batches = sys.argv[2:]
tab = collections.defaultdict(list)
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) >= 3: tab[(f[0], f[1])].append(f[2])
ref = {}
for r in list(csv.reader(open(rs + '/REFS.tsv'), delimiter='\t'))[1:]:
    ref[r[0]] = (r[1], [x for x in r[2].split(',') if x], [x for x in (r[3].split(',') if len(r) > 3 else []) if x])
for b in batches:
    B = W_ + '/batches/' + b
    ren = [r for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t') if r]
    rows = set(open(B + '/rows.txt').read().split())
    tc, hc, hold = [], [], []
    seen = set()
    for a, s, P, t in ren:
        if (s, t) in seen: continue
        seen.add((s, t))
        movers = sorted({x[0] for x in ren if x[1] == s and x[3] == t})
        st, refs, locked = ref.get(s, ('MISSING', [], []))
        # held movers (batches/<b>_hold) were left out of the census but still bind s: they count as still-binding rows
        hp = B + '_hold/renames.tsv'
        heldm = sorted({r[0] for r in csv.reader(open(hp), delimiter='\t') if r and r[1] == s and r[3] == t}) if os.path.exists(hp) else []
        if heldm:
            refs = sorted(set(refs) | set(heldm)); st = 'REFS' if st in ('NONE', 'REFS') else st
        others = [x for x in refs if x not in rows]
        note = 'NF489 %s: %s -> %s at %s (rows %s)' % (b, s[:60], P[:60], t, ','.join(movers))
        for w in tab.get((s, t), []):
            win = w in rows
            if st == 'NONE' and not locked:
                (tc if win else hc).append(('delete', s, t, w, note + '; census: no other landed object references the old symbol'))
            elif st == 'REFS':
                if win or w not in refs:
                    if others: hc.append(('rewitness', s, t, others[0], note + '; census: %s still bind(s) the old symbol' % ','.join(others[:6])))
                    else: tc.append(('rewitness', s, t, refs[0], note + '; census: only batch row(s) %s still bind the old symbol' % ','.join(refs[:6])))
            else:
                if win: hold.append((a, s, t, 'census %s%s: the witness %s is in the batch and the line can be neither deleted nor rewitnessed' % (st, ' locked ' + ','.join(locked) if locked else '', w)))
        if not tab.get((P, t)):
            (tc).append(('add', P, t, movers[0], note + '; the PDB spelling had no table line at this target'))
    hdr = 'action\tsymbol\ttarget\twitness\tnote\n'
    open(B + '/TABLE_CHANGES.tsv', 'w').write(hdr + ''.join('\t'.join(x) + '\n' for x in tc))
    open(B + '/HAND_TABLE_CHANGES.tsv', 'w').write(hdr + ''.join('\t'.join(x) + '\n' for x in hc))
    open(B + '/HOLD.tsv', 'w').write('address\tsymbol\ttarget\treason\n' + ''.join('\t'.join(x) + '\n' for x in hold))
    print(b, 'table', collections.Counter(x[0] for x in tc), 'hand', collections.Counter(x[0] for x in hc), 'hold', len(hold))
