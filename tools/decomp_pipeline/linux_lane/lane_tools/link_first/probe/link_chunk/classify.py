#!/usr/bin/env python3
"""classify.py: the link-blocker chunk (link_probe REPORT sections 3, 4) as one table, re-checked against FABLE_ROOT's HEAD.
Writes $LC/CLASSIFY.tsv (one line per item) and $LC/decisions/PLAN.tsv (naming decisions in map_to_decisions PLAN.tsv columns).
Head re-check here is by self symbols only (W1 / W2 / D1); D2 / D3 copies are re-checked from the head objects (dupcheck.py).
Env: FABLE_ROOT (head worktree), LC, LP, MAP."""
import os, sys, csv, glob, gzip, re, subprocess, collections, json
csv.field_size_limit(10 ** 9)
ROOT = os.environ['FABLE_ROOT']; LC = os.environ['LC']; LP = os.environ['LP']; MAP = os.environ['MAP']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/autoport'); sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5')
import reserved as RS
def rd(pat):
    for f in sorted(glob.glob(pat)):
        yield from csv.DictReader(open(f, errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE)
def selfs(text):
    d = {}
    for l in text.splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[1]: d[q[0].lower()] = q[1]
    return d
SELF = selfs(open(ROOT + '/rebuild/oracles/self_symbols.tsv', errors='replace').read())
for l in open(LC + '/leaf_self.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 2: SELF[q[0]] = q[1]      # the row's own `// Leaf:` line wins (self_symbols.tsv covers about half the rows)
SELF0 = selfs(subprocess.run(['git', '-C', ROOT, 'show', '7d81a86:rebuild/oracles/self_symbols.tsv'], capture_output=True, text=True, errors='replace').stdout)
BYSYM = collections.defaultdict(set)
for a, s in SELF.items(): BYSYM[s].add(a)
M = {}
for f in sorted(glob.glob(MAP + '/map_part*.tsv.gz')):
    for r in csv.DictReader(gzip.open(f, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE): M[r['address']] = r
PROVEN = {'P1', 'P2', 'P3', 'LIB', 'P1a', 'P2a'}
def mapname(a):
    x = M.get(a)
    if x and x['tier'] in PROVEN and x['name'] and not x['name'].startswith('static '): return x['name'], x['tier'], x['sources'], x['tracker_status']
    return None
OWN = RS.owners()
def owner(a):
    o = OWN.get(a); return o[0] if o else 'none'
# assign records (unit, family, rows_touched) per address
ASG = {}
for letter in ('a', 'b', 'c', 'codex'):
    for r in rd(ROOT + '/rebuild/candidates/manual/naming/plan5/assign/%s/*.tsv' % letter): ASG.setdefault(r['address'].lower(), dict(r, letter=letter))
L5 = {'P1': 'A', 'P2': 'C', 'P3': 'B', 'CODEX': 'CODEX'}

# undecorate every symbol once (class scope for the owner's same-class rule)
syms = set()
dups = [r for r in rd(LP + '/duplicates.part*.tsv') if r['kind'] == 'strong']
wbs = list(rd(LP + '/wrong_bindings.part*.tsv'))
for r in dups: syms.add(r['symbol'])
for r in wbs: syms.add(r['symbol']); syms.add(r['target_row_self'])
for s in list(SELF.values()): syms.add(s)
syms = sorted(x for x in syms if x)
UND = {}
q = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True, errors='replace').stdout.split('\n')
i = 0
while i < len(q) - 1:
    if q[i] in UND or not q[i]: i += 1; continue
    UND[q[i]] = q[i + 1] if not q[i + 1].startswith('error') else ''; i += 3
def scope(sym):
    """the class (last scope component, template args dropped) of a decorated name, '' for a free function"""
    u = UND.get(sym, '')
    if not u:
        m = re.match(r'^\?\?[0-9A-Z_]([A-Za-z_]\w*)@', sym) or re.match(r'^\?\w+@([A-Za-z_]\w*)@', sym)
        return m.group(1) if m else ''
    d = 0; cut = len(u)
    for j, ch in enumerate(u):
        if ch == '<': d += 1
        elif ch == '>': d -= 1
        elif ch == '(' and d == 0: cut = j; break
    head = u[:cut]
    d = 0; tok_start = 0
    for j, ch in enumerate(head):
        if ch == '<': d += 1
        elif ch == '>': d -= 1
        elif ch == ' ' and d == 0: tok_start = j + 1
    qn = head[tok_start:]
    parts = []; d = 0; cur = ''
    j = 0
    while j < len(qn):
        if qn[j] == '<': d += 1
        elif qn[j] == '>': d -= 1
        if d == 0 and qn[j:j + 2] == '::': parts.append(cur); cur = ''; j += 2; continue
        cur += qn[j]; j += 1
    if not parts: return ''
    return re.sub(r'<.*$', '', parts[-1])

shared = {r['symbol'] for r in dups if r['addr_relation'] == 'diff_addr'}
items = []
def add(**k): items.append(k)
for r in dups:
    s = r['symbol']; objs = [x for x in r['objs'].split(',') if x]; sa = [x for x in r['self_addrs'].split(',') if x]
    cls = {'diff_addr': 'D1', 'same_addr': 'D2', 'no_self_row': 'D3'}[r['addr_relation']]
    add(cls=cls, symbol=s, objs=objs, self_addrs=sa, target='', bound='')
for r in wbs:
    k = r['kind']
    if k == 'copy_differs' and r['symbol'] in shared: cls = 'W2s'
    elif k == 'wrong_other_row_self': cls = 'W2'
    elif k == 'wrong_nonrow_copy_pickany': cls = 'W1'
    elif k == 'wrong_nonrow_copy_strong': cls = 'W3'
    else: continue
    add(cls=cls, symbol=r['symbol'], objs=[r['bound_object']], self_addrs=[], target=r['retail_target'], bound=r['bound_object'], target_self=r['target_row_self'])

dec = {}     # address -> (new_symbol, basis, evidence, why)
def decide(a, why, fallback=None):
    """a naming decision for address a: the map's proven name, else (W1 / W2) the caller's spelling when it is in a PDB set
    (decisions_check decides); returns the proposed name or ''"""
    m = mapname(a); cur = SELF.get(a, '')
    if m:
        if m[0] != cur: dec.setdefault(a, (m[0], 'pdb', 'symbol map %s: %s; link probe %s' % (m[1], m[2], why), why))
        return m[0], 'map ' + m[1]
    if fallback and fallback != cur:
        dec.setdefault(a, (fallback, 'pdb', 'caller spelling at the retail target (census reference, link probe %s); no proven map tier' % why, why + '_caller'))
        return fallback, 'caller spelling (no map tier)'
    return '', 'none'
out = []
for n, it in enumerate(items):
    c = it['cls']; s = it['symbol']; head = 'open'; edit = ''; prop = []; sub = ''
    if c == 'D1':
        now = sorted(BYSYM.get(s, set()) & set(it['self_addrs']) | BYSYM.get(s, set()))
        if len(now) <= 1: head = 'fixed_at_head (spelling is the self of %d row)' % len(now)
        for a in it['self_addrs']:
            nm, b = decide(a, 'D1')
            prop.append('%s:%s=%s[%s]' % (a, owner(a), nm or '-', b))
        edit = 'respell the rows whose proven name differs (one address = one spelling)'
        rows = it['self_addrs']
    elif c in ('W1', 'W3', 'W2', 'W2s'):
        T = it['target']; B = it['bound']
        if SELF.get(T) == s: head = 'fixed_at_head (target row now emits the spelling)' if c == 'W1' else 'target emits the spelling at head'
        nm, b = decide(T, c, s if c in ('W1', 'W2', 'W2s', 'W3') else None)
        prop.append('%s:%s=%s[%s]' % (T, owner(T), nm or '-', b))
        rows = [T]
        if c in ('W2', 'W2s') and B in SELF:
            nm2, b2 = decide(B, c + '_bound')
            prop.append('%s:%s=%s[%s]' % (B, owner(B), nm2 or '-', b2)); rows = [T, B]
        edit = {'W1': 'target row takes its real spelling (stand-in -> template / header spelling): respell or T1 port',
                'W2': 'the row with the wrong name takes its own name (naming split)', 'W2s': 'the row with the wrong name takes its own name (naming split)',
                'W3': 'target row takes the spelling, and the strong local copy in the bound row becomes a declaration (D2 edit)'}[c]
        if c == 'W3': sub = 'copy_in:' + B
    else:     # D2 / D3: per copy row the owner's same-class split; (ii) / (iii) need the head objects (dupcheck.py)
        home = it['self_addrs'][0] if it['self_addrs'] else ''
        cs = scope(s); hc = scope(SELF.get(home, '')) if home else ''
        subs = []
        for o in it['objs']:
            if o == home: continue
            oc = scope(SELF.get(o, ''))
            subs.append('%s:%s' % (o, 'i' if oc and (oc == cs or oc == hc) else 'x'))
        sub = ' '.join(subs)
        edit = 'copies become declarations (new edit kind; ruling needed)'
        rows = it['objs']
        prop.append('home=%s:%s class=%s' % (home or '-', owner(home) if home else '-', cs or '-'))
    owners = sorted({owner(a) for a in rows if a})
    out.append((n, c, s, ','.join(rows), ' '.join(owners), head, edit, ' | '.join(prop), sub))
with open(LC + '/CLASSIFY.tsv', 'w') as f:
    f.write('item\tclass\tsymbol\trows\towners\thead\tproposed_edit\tproposed_names\tsub\n')
    for o in out: f.write('\t'.join(str(x) for x in o) + '\n')
# decisions for the pipeline (PLAN.tsv columns); lane = the owner's PLAN5 letter, unowned -> A with an address unit
os.makedirs(LC + '/decisions', exist_ok=True)
def tail(sym):
    i = sym.find('@@'); return sym[i + 2:] if i >= 0 else ''
with open(LC + '/decisions/PLAN.tsv', 'w') as f, open(LC + '/decisions/ALL.tsv', 'w') as g:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\tunit\tfamily\tshape\trows_touched\ttracker_status\twhy\towner\n')
    g.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for a, (new, basis, ev, why) in sorted(dec.items()):
        o = owner(a); x = ASG.get(a, {}); lane = L5.get(o, 'A'); cur = SELF.get(a, '') or x.get('self_symbol', '')
        if new.startswith('??_') and basis == 'pdb': basis = 'compiler'
        shape = 'binders' if cur == new else 'token' if cur and tail(cur) == tail(new) else 'signature'
        ts = (M.get(a) or {}).get('tracker_status', '')
        f.write('\t'.join([a, new, basis, ev, lane, x.get('unit') or 'address:' + a, x.get('family', ''), shape, x.get('rows_touched', ''), ts, why, o]) + '\n')
        g.write('\t'.join([a, new, basis, ev, lane]) + '\n')
cc = collections.Counter((o[1], o[5].split(' ')[0]) for o in out)
print(json.dumps({'%s %s' % k: v for k, v in sorted(cc.items())}, indent=0))
print('decisions', len(dec), collections.Counter(v[3] for v in dec.values()))
