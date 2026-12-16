# phaseC.py <worktree> <outdir> : for rows with a D list (phase B), tag each graded leaf relocation pair D (symbol defined in the row's own
# object) / U, and classify the D pairs: own self, duplicate definer (copy of another row's self, right target), wrong callee (symbol's self
# home is elsewhere, or no home while retail's target has a landed self of another name), copy with no home. TU-local and data counted apart.
import sys, os, re, hashlib, collections
WT, OUT = sys.argv[1:3]; S = os.environ['S']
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
def local(s): return bool(re.search(r'\?A0x|^_\$E|\?\$S\d|^\$', s)) or not s.startswith(('?', '_'))
def data(s): return s.startswith(('??_7', '??_C', '??_R', '??_8', '??_9')) or bool(re.search(r'@@[23][A-Z0-9?]', s)) or (s.startswith('?') and re.search(r'@@[0-9]', s) is not None and not re.search(r'@@[A-Z]', s))
du = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(OUT + '/du_src.tsv')}
cnt = collections.Counter(); det = open(OUT + '/D_PAIRS.tsv', 'w')
det.write('row\tsymbol\tretail_target\tpattern\tsymbol_self_homes\tself_at_target\n')
defs = collections.defaultdict(set)   # symbol -> rows whose object defines it (function symbols, from the D lists)
for a, (_, src, p) in du.items():
    if src == 'none': continue
    D = set(); 
    for l in open(p, encoding='utf-8', errors='replace'):
        u, n = l.rstrip('\n').split('\t', 1)
        if u == 'D': D.add(NA(n))
    for n in D:
        if n.startswith('?') or n.startswith('_'): defs[n].add(a)
    kv = ent[a]; h = hashlib.sha1(open(WT + '/rebuild/src/compiled/' + kv['Source'], 'rb').read()).hexdigest()
    cp = f'{S}/tools1/size/lane/cache/{a}.{h}.tsv'
    if not os.path.exists(cp): cp = f'{S}/census/cache/{a}.{h}.tsv'
    if not os.path.exists(cp): cnt['row_no_pairs'] += 1; continue
    L = open(cp).read().splitlines(); hd = L[0].split('\t') + [''] * 5
    own = NA(hd[4]) if hd[4] else self_at.get(a, '')
    cnt['rows_checked'] += 1
    for l in L[1:]:
        s, t = l.split('\t'); s = NA(s); t = t.lower(); cnt['pairs'] += 1
        if s not in D: cnt['pairs_U'] += 1; continue
        cnt['pairs_D'] += 1
        homes = self_of.get(s, set()); sat = self_at.get(t, '')
        if local(s): pat = 'tu_local'
        elif data(s): pat = 'data'
        elif s == own and t == a: pat = 'own_self(recursion)'
        elif t in homes: pat = 'duplicate_definer(right_target)'
        elif homes: pat = 'WRONG_CALLEE(self_home_elsewhere)'
        elif sat and sat != s: pat = 'WRONG_CALLEE?(no_home,target_has_other_self)'
        else: pat = 'copy_no_home' + ('(bound_by_other_rows)' if bind[s].get(t, set()) - {a} else '')
        cnt[pat] += 1; det.write(f'{a}\t{s}\t{t}\t{pat}\t{",".join(sorted(homes))}\t{sat}\n')
for k, v in sorted(cnt.items()): print(f'{k}\t{v}')
# the nine rows: does any other D-listed object define the row's self (duplicate definers of it), or does the row define another row's self?
nine = '00d68f00 00d80c30 009baa10 00a02c00 00afe220 00afe2a0 00b50c80 0064cc11 0041db84'.split()
with open(OUT + '/NINE.tsv', 'w') as f:
    f.write('row\tself\trow_has_D_list\tother_objects_defining_self\trow_defines_other_selfs\n')
    for a in nine:
        s = self_at.get(a, ''); others = sorted(defs.get(s, set()) - {a}) if s else []
        src = du.get(a, ['', 'none'])[1]
        mine = []
        if src != 'none':
            for l in open(du[a][2], encoding='utf-8', errors='replace'):
                u, n = l.rstrip('\n').split('\t', 1); n = NA(n)
                if u == 'D' and n in self_of and n != s: mine.append(n + '@' + ','.join(sorted(self_of[n])))
        f.write(f'{a}\t{s}\t{src}\t{len(others)}:{",".join(others[:12])}\t{len(mine)}:{";".join(sorted(mine)[:6])}\n')
