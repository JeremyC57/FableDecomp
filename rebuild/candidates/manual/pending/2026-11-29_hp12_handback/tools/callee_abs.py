#!/usr/bin/env python3
"""callee_abs.py <spec.json> <out.tsv>: the absolute callee check (RHP7 note): every relocation pair (symbol, retail target) of each
unit's NEW object (reloc_identity, as mkspec_hp6 records it, data references included) against the target's landed self
(self_symbols.tsv, last line wins) and the tracker status at the target (naming/status/OPEN.tsv). Verdicts: SELF (the pair names the
target's self), SELF_IS_ROW (the row's own leaf), DIFF_AT_CLOSED (a closed target whose self differs: a wrong binding), TARGET_OPEN:<status>,
NO_SELF (target not landed). Repo root, python3 -I -B."""
import sys, json, csv
spec = json.load(open(sys.argv[1])); o = open(sys.argv[2], 'w'); o.write('row\tsymbol\ttarget\tself_at_target\tverdict\n')
selfs = {}
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfs[r['address'].lower().replace('0x', '')] = r['symbol']
op = {r['target'].lower().replace('0x', ''): r['status'] for r in csv.DictReader(open('rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t')}
for u in spec['units']:
    for s, t in u['relpairs_new']:
        me = selfs.get(t)
        if t == u['addr']: v = 'SELF_IS_ROW'
        elif me == s or (me and s.replace('??_E', '??_G', 1) == me): v = 'SELF'
        elif t in op: v = 'TARGET_OPEN:' + op[t]
        elif me is None: v = 'NO_SELF'
        else: v = 'DIFF_AT_CLOSED'
        o.write(f"{u['addr']}\t{s}\t{t}\t{me or '-'}\t{v}\n")
