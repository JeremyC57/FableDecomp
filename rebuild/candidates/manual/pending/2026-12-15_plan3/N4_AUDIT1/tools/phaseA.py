# phaseA.py <worktree> <census_cache> <out> : classify every graded leaf relocation pair (census cache at the tip's source sha) against
# the tip's self_symbols (address -> self) and reloc_bindings (symbol -> targets, witnesses). No compile. Writes out/pairs.tsv.
import sys, os, re, hashlib, collections
WT, CACHE, OUT = sys.argv[1:4]; os.makedirs(OUT, exist_ok=True)
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
ps = open(WT + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
self_at = {}
for l in open(WT + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1 and q[1]: self_at[q[0].lower()] = NA(q[1])
self_of = collections.defaultdict(set)
for a, s in self_at.items(): self_of[s].add(a)
bind = collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(WT + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) >= 3: bind[NA(q[0])][q[1].lower()].add(q[2].lower())
cnt = collections.Counter(); out = open(OUT + '/pairs.tsv', 'w'); miss = []
out.write('row\tsymbol\ttarget\tcategory\tself_homes\tself_at_target\tother_witnesses_at_target\tother_targets\n')
for a, kv in sorted(ent.items()):
    try: h = hashlib.sha1(open(WT + '/rebuild/src/compiled/' + kv['Source'], 'rb').read()).hexdigest()
    except OSError: continue
    cp = f'{CACHE}/{a}.{h}.tsv'
    if not os.path.exists(cp): miss.append(a); continue
    L = open(cp).read().splitlines(); hd = (L[0].split('\t') + [''] * 5)
    if hd[1] not in ('MATCH', 'RELOCATION_MATCH'): cnt['row_not_graded_' + hd[1][:12]] += 1; continue
    cnt['rows_read'] += 1
    for l in L[1:]:
        s, t = l.split('\t'); s = NA(s); t = t.lower(); cnt['pairs'] += 1
        homes = self_of.get(s, set()); sat = self_at.get(t, '')
        ow = sorted(bind[s].get(t, set()) - {a}); ot = sorted(set(bind[s]) - {t})
        if t in homes: cat = 'ok_self_home'
        elif homes: cat = 'self_home_elsewhere'
        elif sat and sat != s: cat = 'nohome_target_self_other_name'
        elif sat == s: cat = 'ok_self_home'   # unreachable (homes would hold it)
        elif ow: cat = 'nohome_target_bound_by_others'
        elif ot: cat = 'nohome_symbol_bound_elsewhere'
        else: cat = 'nohome_only_this_row'
        cnt[cat] += 1
        if cat != 'ok_self_home':
            out.write(f'{a}\t{s}\t{t}\t{cat}\t{",".join(sorted(homes))}\t{sat}\t{",".join(ow[:5])}\t{",".join(ot[:5])}\n')
open(OUT + '/missing_rows.txt', 'w').write('\n'.join(miss) + '\n')
for k, v in sorted(cnt.items()): print(k, v)
print('cache_missing_rows', len(miss))
