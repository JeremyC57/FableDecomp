#!/usr/bin/env python3
"""predmoves.py OUT : (CX1k) predict gate step 8 for a built kit: in $W (cleaned first: git checkout / clean of rebuild), dump the tracker
baseline, apply what gate steps 1-3 apply that the tracker reads (FILES stage copies, ORACLE_EDITS, TABLE_CHANGES via apply_table with
adds already present skipped, SELF_SYMBOLS replace/add as step 3, DESCRIPTIVE adds), dump again, restore. Prints step 8's verdict
against OUT/EXPECTED_MOVES.tsv and writes OUT/../<kit>.predmoves.tsv (address from to)."""
import sys, os, json, csv, re, subprocess, shutil
out = os.path.abspath(sys.argv[1]); W = os.environ['W']; os.chdir(W)
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'
def sh(*c, **k): return subprocess.run(list(c), capture_output=True, text=True, **k)
def clean(): sh('git', 'checkout', '-q', '--', 'rebuild', 'ghidra_out'); sh('git', 'clean', '-fdq', '--', 'rebuild', 'ghidra_out')
clean()
tmp = os.path.join(out + '.predmoves_work'); shutil.rmtree(tmp, ignore_errors=True); os.makedirs(tmp)
env = dict(os.environ, FABLE_ROOT=W)
r = sh('python3', 'tools/decomp_pipeline/naming_status.py', '--out', tmp + '/t0', '--dump-rec', tmp + '/base.json', env=env)
assert r.returncode == 0, r.stderr[-500:]
try:
    for q in csv.DictReader(open(out + '/FILES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if q['kind'] in ('replace', 'new', 'add'): os.makedirs(os.path.dirname(q['staged_path']) or '.', exist_ok=True); shutil.copy(os.path.join(out, q['scratch_location']), q['staged_path'])
        elif q['kind'] == 'delete': os.remove(q['staged_path'])
    p = 'rebuild/oracles/auto-re-candidates.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n'); col = {'name': 1, 'length': 2, 'bytes': 3}
    idx = {l.split('\t')[0]: i for i, l in enumerate(L)}
    for q in csv.DictReader(open(out + '/ORACLE_EDITS.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        a = q['address'].lower(); x = L[idx[a]].split('\t'); assert x[col[q['field']]] == q['old'], (a, x[col[q['field']]], q['old']); x[col[q['field']]] = q['new']; L[idx[a]] = '\t'.join(x)
    open(p, 'w', encoding='utf-8', newline='').write('\n'.join(L))
    NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
    have = set((NA(l.split('\t')[0]), l.split('\t')[1]) for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:] if l.count('\t'))
    T = open(out + '/TABLE_CHANGES.tsv').read().splitlines(); keep = [T[0]] + [l for l in T[1:] if l.strip() and not (l.split('\t')[0] == 'add' and (NA(l.split('\t')[1]), l.split('\t')[2].lower()) in have)]
    open(tmp + '/tc.tsv', 'w').write('\n'.join(keep) + '\n')
    r = sh('python3', LT + '/naming_batch/apply_table.py', tmp + '/tc.tsv', env=env); print('apply_table:', (r.stdout + r.stderr).strip().splitlines()[-1:])
    p = 'rebuild/oracles/self_symbols.tsv'; t = open(p, encoding='utf-8').read(); hv = {l.split('\t')[0] for l in t.split('\n')}
    new = [l for l in open(out + '/SELF_SYMBOLS.tsv', encoding='utf-8').read().split('\n') if l.strip()]
    own = set(l.split('\t')[0] for l in open(out + '/OWNERS.tsv').read().splitlines()[1:] if l.strip())
    rep = {l.split('\t')[0]: l for l in new if l.split('\t')[0] in hv and l.split('\t')[0] in own}
    LL = [rep.get(l.split('\t')[0], l) for l in t.rstrip('\n').split('\n')]; add = [l for l in new if l.split('\t')[0] not in hv]
    open(p, 'w', encoding='utf-8').write('\n'.join(LL) + '\n' + ''.join(l + '\n' for l in add))
    p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n'); hd = {l.split('\t')[0] for l in s}
    for q in csv.reader(open(out + '/DESCRIPTIVE.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if q and q[0] == 'add' and q[1].lower() not in hd: s.append('\t'.join([q[1].lower()] + q[2:5])); hd.add(q[1].lower())
        elif q and q[0] in ('replace', 'delete'):   # land_check step 3: replace / delete the address's line (note was:<old>)
            s = [('\t'.join([q[1].lower()] + q[2:5]) if q[0] == 'replace' else None) if l.split('\t')[0] == q[1].lower() else l for l in s]
            s = [l for l in s if l is not None]
    open(p, 'w').write('\n'.join(s) + '\n')
    r = sh('python3', 'tools/decomp_pipeline/naming_status.py', '--out', tmp + '/t1', '--dump-rec', tmp + '/after.json', env=env)
    assert r.returncode == 0, r.stderr[-500:]
finally:
    clean()
b, a = json.load(open(tmp + '/base.json')), json.load(open(tmp + '/after.json'))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
exp = {r['address'].lower(): (r['from'], r['to']) for r in csv.DictReader(open(out + '/EXPECTED_MOVES.tsv'), delimiter='\t')}
bad = [f'UNEXPECTED {x} {v}' for x, v in mv.items() if exp.get(x) != v] + [f'MISSING {x} {v}' for x, v in exp.items() if x not in mv]
g = [x for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0) and x not in exp]
print('moves', len(mv), 'expected', len(exp)); print(*bad, sep='\n'); print('gain a spelling outside EXPECTED_MOVES:', len(g), *g)
for x, v in sorted(mv.items()): print('MOVE', x, v[0], '->', v[1], (a.get(x) or {}).get('n_spellings'), (a.get(x) or {}).get('self_leaf'), sep='\t')
with open(out + '.predmoves.tsv', 'w') as f:
    f.write('address\tfrom\tto\n'); [f.write('%s\t%s\t%s\n' % (x, v[0], v[1])) for x, v in sorted(mv.items())]
