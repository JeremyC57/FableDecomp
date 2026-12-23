#!/usr/bin/env python3
"""trknow.py KITOUT TREE WORK : gate step 8 (tracker) alone, on TREE's tables as they are now: the kit's tables applied, moves against EXPECTED_MOVES.tsv and
the addresses that gain a spelling; the tables are restored. Run it before a gate when landings came in since the build. Exit 0 = step 8 passes."""
import os, sys, json, subprocess
tmp, O = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[3]); os.makedirs(O, exist_ok=True); os.chdir(sys.argv[2]); LT = os.environ['LT']
rows = lambda p: [l.split('\t') for l in open(p, encoding='utf-8').read().splitlines()]
T = ['rebuild/oracles/reloc_bindings.tsv', 'rebuild/oracles/self_symbols.tsv', 'rebuild/oracles/auto-re-candidates.tsv', 'rebuild/oracles/descriptive_names.tsv', 'rebuild/oracles/nohome_copies.tsv']; keep = {p: open(p, 'rb').read() for p in T}
ORPH = 0
NS = lambda n: subprocess.run(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', O + '/' + n, '--dump-rec', O + '/' + n + '.json'], check=True, capture_output=True)
NS('b')
try:
    r = subprocess.run(['python3', LT + '/naming_batch/apply_table.py', tmp + '/TABLE_CHANGES.tsv'], capture_output=True, text=True, env=dict(os.environ, FABLE_ROOT=os.getcwd()))
    ms = [l for l in (r.stdout + r.stderr).split('\n') if l.strip().startswith('MISS')]; print(*[l[:200] for l in ms], sep='\n')
    if [l for l in ms if 'MISS dup add' not in l]: sys.exit('apply_table misses')
    S = {q[0]: q for q in rows(tmp + '/SELF_SYMBOLS.tsv') if len(q) > 2 and q[0] != 'address'}
    L = open(T[1], encoding='utf-8').read().rstrip('\n').split('\n'); seen = set()
    for i, l in enumerate(L):
        q = l.split('\t')
        if q[0] in S: L[i] = '\t'.join([q[0], S[q[0]][1], S[q[0]][2], S[q[0]][1]]); seen.add(q[0])
    for x in sorted(set(S) - seen): L.append('\t'.join(S[x])); print('self_symbols.tsv has no line for', x, '- added, as gate step 3 does')
    open(T[1], 'w', encoding='utf-8').write('\n'.join(L) + '\n')
    b = open(T[2], 'rb').read().decode('utf-8'); n = 0; ln = b.split('\n')
    for a, f, o, w in [q for q in rows(tmp + '/ORACLE_EDITS.tsv')[1:]]:
        hit = [i for i, l in enumerate(ln) if l.split('\t')[0].lower().replace('0x', '').zfill(8) == a and l.split('\t')[1] == o]
        if f != 'name' or len(hit) != 1: sys.exit('oracle edit %s: %d lines' % (a, len(hit)))
        q = ln[hit[0]].split('\t'); q[1] = w; ln[hit[0]] = '\t'.join(q); n += 1
    open(T[2], 'wb').write('\n'.join(ln).encode('utf-8'))
    if os.path.exists(tmp + '/DESCRIPTIVE.tsv'):   # as gate step 3 does
        s = open(T[3], encoding='utf-8').read().rstrip('\n').split('\n'); have = {l.split('\t')[0]: i for i, l in enumerate(s)}
        for q in rows(tmp + '/DESCRIPTIVE.tsv')[1:]:
            ac, q = q[0], q[1:]
            if ac in ('replace', 'delete'):
                i = have[q[0]]; was = q[3].split('was:', 1)[1].split()[0]
                if s[i].split('\t')[1] != was: sys.exit('descriptive line of %s is not the one the kit was built on' % q[0])
                s[i] = None if ac == 'delete' else '\t'.join(q)
            elif ac == 'add' and q[0] not in have: s.append('\t'.join(q))
        open(T[3], 'w', encoding='utf-8').write('\n'.join(x for x in s if x is not None) + '\n')
    if os.path.exists(tmp + '/NOHOME_BOOK.tsv'): open(T[4], 'a', encoding='utf-8').write(''.join('\t'.join(q) + '\n' for q in rows(tmp + '/NOHOME_BOOK.tsv')[1:]))
    if 0:   # gate step 3d, on the same tables
        d = src + '/orph'; shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/orphan')
        for i, nm in ((1, 'self_head.tsv'), (0, 'bind_head.tsv')): open(d + "/" + nm, "wb").write(keep[T[i]])
        R = open(tmp + '/rows.txt').read().split()
        r = subprocess.run(['flock', 'LANEROOT/strong6b.lock', 'nice', '-n', '10', 'python3', LT + '/coordinator/kit/orphan_check.py', tmp, d, d + '/self_head.tsv', d + '/bind_head.tsv'] + R, capture_output=True, text=True); ORPH = r.returncode
        print('orphan check rc', ORPH, '' if ORPH == 0 else r.stdout[-300:] + r.stderr[-600:]); print(*[l for l in open(d + '/ORPHANS.tsv').read().splitlines()[1:] if '\tbooked ' not in l or 'DIFFERENT' in l], sep='\n')
    NS('a')
finally:
    for p, d in keep.items(): open(p, 'wb').write(d)
b, a = json.load(open(O + '/b.json')), json.load(open(O + '/a.json')); st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
ex = {q[0]: (q[1], q[2]) for q in rows(tmp + '/EXPECTED_MOVES.tsv')[1:]}; bad = [x for x in set(mv) | set(ex) if mv.get(x) != ex.get(x)]
for x in sorted(bad): print(x, '%s -> %s' % mv.get(x, ('-', 'no move')), 'PREDICTED %s' % (ex.get(x),))
g = [x for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0) and x not in ex]
print('trknow: %d moves, %d differ from the prediction, %d addresses gain a spelling: %s' % (len(mv), len(bad), len(g), ' '.join(g))); sys.exit(1 if bad or g else 0)
