#!/usr/bin/env python3
# apply_oracle.py ORACLE_CHANGES.tsv : grow (in place) the oracle line of a landed row in rebuild/oracles/auto-re-candidates.tsv to the
# retail extent its new text matches (run from the repo root). Each line carries the old length and the sha1 of the old hex bytes; the
# tool refuses a tree whose line differs, and checks that the old bytes are a prefix of the new ones (the row grows, never moves).
# An address whose line already has the new length and bytes is skipped (idempotent).
import sys, csv, hashlib
p = 'rebuild/oracles/auto-re-candidates.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n')
idx = {l.split('\t')[0]: i for i, l in enumerate(L) if '\t' in l}; done = skip = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
    a = r['address']; q = L[idx[a]].split('\t')
    if q[2] == r['new_length'] and q[3] == r['new_bytes']: skip += 1; continue
    assert q[2] == r['old_length'] and hashlib.sha1(q[3].encode()).hexdigest() == r['old_sha1'], ('oracle line is not the one the kit was built on', a)
    assert r['new_bytes'].startswith(q[3]) and len(r['new_bytes']) == 2 * int(r['new_length']), ('new oracle does not extend the old one', a)
    q[2], q[3] = r['new_length'], r['new_bytes']; L[idx[a]] = '\t'.join(q); done += 1
open(p, 'w', encoding='utf-8', newline='').write('\n'.join(L)); print('oracle lines grown', done, 'already grown', skip)
