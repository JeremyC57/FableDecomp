#!/usr/bin/env python3
"""finalize488.py (NF488: finalize486 with NF488 provenance strings). finalize486.py (NF486 copy of finalize484.py: the route text comes from batches/<b>/route.txt; prefix NF486).
finalize484.py (NF484 copy of finalize482.py: B-nobase reason text; never writes the `; target` binder mark).
finalize482.py <batch>: NF484 class-port variant of finalize480.py. Differences: the row's own self rename (batches/<b>/selfren.tsv,
the QAE -> UAE override flip) gives RESULTS old = HEAD self, new = PDB self, and SELF_SYMBOLS the new self; the census is
selfcensus482.py --refs (work/<b>_refscan/REFS.tsv) over the old callee AND old self spellings; the reason names the class port.
Original docstring: write the land_scripted run-dir files of a gated caller-respell batch (NF479 layout).
Verdict ACCEPT per row when: objgate ALL_EQ; vland HEAD and new graded at one path, same grade, PASS; no LITERAL warn; no new WARN kind
(SHARED_HEADER_AVAILABLE tolerated only with ruling r3 in ruling.txt); name_gate NO_WORSE; pk OK (no new NEQ, copy count same); link gate
PASS; xrcheck OK for every rename of the row. Else HOLD (reason).
Table (TABLE_CHANGES.tsv = lines whose witness column is a row of this run; HAND_TABLE_CHANGES.tsv = rewitness onto rows outside the run):
  add       (new, target) has no line in reloc_bindings.tsv -> witness = the first ACCEPT row binding it;
  delete    (old, target) line exists and the ref_scan census (work/<b>_refscan/REFS.tsv, or work/<b>_refscan2 for a TOO_MANY symbol
            that raretok480.py narrowed soundly; compiled HEAD objects of every landed row
            naming the identifier, minus the batch rows that rename it) is NONE and nothing was held out of the census;
  rewitness (old, target) line exists, its witness is a renaming ACCEPT row, and a compiled HEAD object of another landed row names it
            (proven binder, D5; census passes 1-3): the line moves there (HAND, witness = the new bare address). No proven binder and an
            incomplete census -> evidence/TABLE_OPEN.tsv (line left unchanged; listed in NOTES).
RESULTS: `old` = `new` = the row's unchanged self symbol (callee-only respell; GOTCHAS 2026-11-25 lander note), reason ends `; target <addr>`.
SELF_SYMBOLS.tsv has five columns (address, symbol, status, leaf_given, current_line) with status = the new vland grade (GOTCHAS nf438).
head/payload.json = the HEAD recheck payload; its oracle stays in work/ (retail bytes are not handed back)."""
import sys, os, re, csv, glob, json, shutil, collections, subprocess
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
b = sys.argv[1]; B = A + '/batches/' + b; csv.field_size_limit(10**9)
rows = open(B + '/rows.txt').read().split()
ren = [l.rstrip('\n').split('\t') for l in open(B + '/renames.tsv') if l.strip()]
selfren = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()} if os.path.exists(B + '/selfren.tsv') else {}
ROUTE = 'NF488'
ROUTETXT = open(B + '/route.txt').read().strip() if os.path.exists(B + '/route.txt') else 'class port, route B-nobase (R483-1: the row\'s local model had no base and modelled the base\'s bytes itself; it now derives from the shared base header under a landed opt-in and drops exactly those fields, clang record layout equal for every kept field and sizeof equal)'
hdrnote = open(B + '/hdrnote.txt').read().strip() if os.path.exists(B + '/hdrnote.txt') else 'no header change (the base header and its opt-ins are landed)'
def tsvd(p, k=0): return {l.split('\t')[k]: l.rstrip('\n').split('\t') for l in open(p)} if os.path.exists(p) else {}
og = tsvd(B + '/evidence/objgate_summary.tsv'); ng = tsvd(B + '/evidence/namegate484_summary.tsv')   # NF484: name_gate on the new row against its new self (namegate484.py)
pk = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(B + '/evidence/pk_summary.txt') if l[:8].strip()} if os.path.exists(B + '/evidence/pk_summary.txt') else {}
lk = open(B + '/evidence/linkgate.txt').read().strip() if os.path.exists(B + '/evidence/linkgate.txt') else 'MISSING'
xr = collections.defaultdict(list)
for l in open(B + '/evidence/xrcheck.txt') if os.path.exists(B + '/evidence/xrcheck.txt') else []:
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: xr[q[0]].append(q[1])
ruling = open(B + '/ruling.txt').read().strip() if os.path.exists(B + '/ruling.txt') else ''
def grades(k):
    d = {}; lit = collections.Counter()
    for l in open('%s/work/vland_%s%s.log' % (A, b, k), errors='replace'):
        m = re.match(r'^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|DIFFER\S*|COMPILE\S*|FAIL\S*|NO_\S+)\s+(\S+)', l)
        if m: d[m.group(1)] = (m.group(2), m.group(3))
        m = re.match(r'^([0-9a-f]{8})\s+WARN LITERAL', l)
        if m: lit[m.group(1)] += 1
    return d, lit
(gh, _), (gn, litn) = grades('h'), grades('n')
def sgrades(k):   # NF484: the r449d strict check (LANDVERIFY_STRICT_HEADERS=1, runpair484s.sh tag <b>s)
    d = {}
    p = '%s/work/vland_%ss%s.log' % (A, b, k)
    for l in open(p, errors='replace') if os.path.exists(p) else []:
        m = re.match(r'^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|HEADER_POLICY|DIFFER\S*|COMPILE\S*|FAIL\S*|NO_\S+)\s+(\S+)', l)
        if m: d[m.group(1)] = (m.group(2), m.group(3))
    return d
STH, STN = sgrades('h'), sgrades('n')
wc = subprocess.run([sys.executable, A + '/tools/warncmp.py', b], capture_output=True, text=True).stdout
SS = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: SS[q[0]] = q
def leaf(a):
    m = re.search(r'^// Leaf:\s*(\S+)', open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read(), re.M); return m.group(1) if m else ''
res, checks, selfs = [], [], []
linknote = ''
acc = set()
for a in rows:
    rr = [r for r in ren if r[0] == a]; why = []
    o = og.get(a, ['', 'MISSING'])[1]
    if o != 'ALL_EQ': why.append('objgate ' + o)
    if a not in gh or a not in gn or gh[a] != gn[a] or gn[a][1] != 'PASS': why.append('vland %s -> %s' % (gh.get(a), gn.get(a)))
    if litn.get(a): why.append('LITERAL warn')
    nw = re.search(r'^%s NEW WARN KINDS (.*)$' % a, wc, re.M)
    if nw and not (ruling == 'r3' and set(re.findall(r"'(\w+)'", nw.group(1))) <= {'SHARED_HEADER_AVAILABLE'}): why.append('new vland warn kind ' + nw.group(1))
    if ng.get(a, ['MISSING'])[-1] != 'NO_WORSE': why.append('name_gate ' + ng.get(a, ['MISSING'])[-1])
    if a not in STH or a not in STN: why.append('strict check missing')
    elif STH[a][1] == 'PASS' and STN[a][1] != 'PASS': why.append('strict check PASS -> %s (r449d: header port)' % STN[a][0])
    p = pk.get(a, ['', '', 'MISSING'])
    if p[2] != 'OK': why.append('pk ' + p[2])
    linkok = lk.endswith('PASS') or '; PASS' in lk
    if not linkok and os.path.exists(B + '/evidence/link.txt'):   # data respell with no landed definer: unresolved before (old) and after (PDB name) only
        lt = open(B + '/evidence/link.txt').read(); nu = set(re.findall(r'^NEW_UNRESOLVED (\S+)', lt, re.M))
        m = re.search(r'duplicates HEAD (\d+) -> new (\d+)', lk); newn = {r[2] for r in ren}
        linkok = bool(m) and int(m.group(2)) <= int(m.group(1)) and ' + 0 definers' in lk and nu <= newn and all(r[2].endswith('@@3NA') for r in ren)
        if linkok: linknote = 'link: data defined by no landed row; old names unresolved at HEAD, PDB names unresolved after (NF302 Q2 shape), duplicates not up'
    if not linkok: why.append('link gate')
    if len(xr.get(a, [])) != len(rr) or any(x != 'OK' for x in xr.get(a, [])): why.append('xrcheck %s' % xr.get(a))
    v = 'ACCEPT' if not why else 'HOLD'
    ss = (SS.get(a) or [a, leaf(a)])[1] or leaf(a)
    so, sn = (selfren[a][1], selfren[a][2]) if a in selfren else (ss, ss)
    if v == 'ACCEPT': acc.add(a)
    tg = ', '.join(sorted({r[3] for r in rr}))
    reason = ('NF488 %s: @@ROUTETXT@@ (%s); self %s; callee(s) %s; objgate ALL_EQ (sections, relocations, DEF set equal under the self rename; UND delta exactly '
              'old -> new; .drectve equal); vland HEAD %s / new %s PASS (one path); name_gate NO_WORSE; pk %s; link PASS; xrcheck: each new callee resolves '
              'to its witness address; strict check (r449d) HEAD %s -> new %s; leaf bytes equal to HEAD, no mutation control (NF419 r1)%s%s' % (b, hdrnote, ('%s -> %s (override of the PDB virtual; both PDB sets; no landed object binds the old spelling, selfcensus486)' % (so, sn)) if so != sn else 'unchanged', ' || '.join('%s -> %s' % (r[1], r[2]) for r in rr),
              gh.get(a, ('?',))[0], gn.get(a, ('?',))[0], p[1].strip(), STH.get(a, ('?',))[0], STN.get(a, ('?',))[0], ('; ' + linknote) if linknote else '', (' (callee witnesses ' + tg + ')') if tg else '')) if v == 'ACCEPT' else '; '.join(why) + ((' (callee witnesses ' + tg + ')') if tg else '')
    reason = reason.replace('@@ROUTETXT@@', ROUTETXT)
    res.append([a, v, so, sn, reason])
    checks.append([a, o, '%s/%s' % (gh.get(a, ('?', '?'))[0], gn.get(a, ('?', '?'))[0]), ng.get(a, ['?'])[-1], p[2] if len(p) > 2 else '-', ','.join(xr.get(a, [])), ('PASS' if linkok else 'FAIL'),   # NF488: the parsed verdict (linkgate488 puts the self-flip clause after it)
 '%s/%s' % (STH.get(a, ('?', '?'))[1] if STH.get(a, ('?',))[0] != 'HEADER_POLICY' else 'HEADER_POLICY', STN.get(a, ('?', '?'))[1] if STN.get(a, ('?',))[0] != 'HEADER_POLICY' else 'HEADER_POLICY')])
    cur = SS.get(a)
    selfs.append([a, sn, gn.get(a, ('?',))[0], leaf(a) or (cur[3] if cur and len(cur) > 3 and cur[3] else sn), ' | '.join(cur) if cur else ''])   # HEAD's leaf_given form when the row has no // Leaf: line
# table
tab = collections.defaultdict(list)
for r in csv.DictReader(open(R + '/rebuild/oracles/reloc_bindings.tsv'), delimiter='\t'): tab[(r['symbol'], r['target'])].append(r['address'])
refs = {}
narrowed = set()
proven = collections.defaultdict(list)   # rows whose compiled HEAD object names the symbol (D5), from every census pass
for k, rp in (('', A + '/work/%s_refscan/REFS.tsv' % b), ('2', A + '/work/%s_refscan2/REFS.tsv' % b), ('3', A + '/work/%s_refscan3/REFS.tsv' % b)):
    if os.path.exists(rp):   # 2 = raretok480 narrowed census (complete); 3 = witness480 sample (proof of binders only, never complete)
        for r in csv.DictReader(open(rp), delimiter='\t'):
            ad = [x for x in r['addresses'].split(',') if x]
            if r['status'] == 'REFS': proven[r['symbol']] += [x for x in ad if x not in proven[r['symbol']]]
            if k == '3': continue
            refs[r['symbol']] = (r['status'], ad)
            if k: narrowed.add(r['symbol'])
heldout = collections.defaultdict(list)
for l in open(A + '/work/%s_refscan_heldout.tsv' % b) if os.path.exists(A + '/work/%s_refscan_heldout.tsv' % b) else []:
    q = l.rstrip('\n').split('\t')
    if q[1] == 'TOO_MANY' and q[0] in narrowed: continue
    heldout[q[0]].append(q[1])
# pass 4: the held-out (precheck-failed test) candidates compiled from their row sources only (ref_scan480 --no-tests); it completes pass 1
p4 = A + '/work/%s_refscan4/REFS.tsv' % b; c4 = {}
if os.path.exists(p4):
    for l in open(A + '/work/%s_refsyms4.tsv' % b):
        q = l.rstrip('\n').split('\t')
        if len(q) > 2: c4[q[0]] = set(q[2].split(','))
    for r in csv.DictReader(open(p4), delimiter='\t'):
        sym = r['symbol']; ad = [x for x in r['addresses'].split(',') if x]
        if r['status'] not in ('REFS', 'NONE'): continue
        heldout[sym] = [x for x in heldout.get(sym, []) if x not in c4.get(sym, set())]
        if r['status'] == 'REFS':
            proven[sym] += [x for x in ad if x not in proven[sym]]; refs[sym] = ('REFS', refs.get(sym, ('', []))[1] + ad)
tc, hand, notes = [], [], []
seen_new, seen_old = set(), set()
for a, old, new, t in ren:
    if a not in acc: continue
    if (new, t) not in tab and (new, t) not in seen_new:
        seen_new.add((new, t)); tc.append(['add', new, t, a, 'NF488 %s: the respelt caller binds the PDB spelling at this target; no line bound it before' % b])
    if (old, t) in tab and (old, t) not in seen_old:
        seen_old.add((old, t)); wit = tab[(old, t)][0]
        st, ad = refs.get(old, ('NOT_SCANNED', []))
        renamers = {r[0] for r in ren if r[1] == old and r[3] == t and r[0] in acc}
        left = [x for x in ad if x not in renamers]
        if st == 'NONE' and not heldout.get(old):
            line = ['delete', old, t, wit, 'NF488 %s: ref_scan census (compiled HEAD objects of every landed row naming the identifier) finds no row outside the run still referencing it' % b]
            (tc if wit in acc else hand).append(line)
        elif wit in renamers and [x for x in proven.get(old, []) if x not in renamers]:
            pv = [x for x in proven[old] if x not in renamers]
            hand.append(['rewitness', old, t, pv[0], 'NF488 %s: the witness %s moved to the PDB spelling; %s still binds it (compiled HEAD object names the symbol, D5)%s' % (b, wit, ','.join(pv[:5]), '' if st in ('NONE', 'REFS') else '; census incomplete (%s), line kept' % st)])
        elif wit in renamers:
            notes.append('TABLE_OPEN\t%s\t%s\twitness %s moves; no proven remaining binder and the census is incomplete (%s; held out: %s): line left unchanged' % (old, t, wit, st, ','.join(heldout.get(old, [])[:5])))
        elif wit in renamers: notes.append('%s %s: census %s, no other referencing row found but not NONE; line kept (check)' % (old[:60], t, st))
os.makedirs(B + '/head', exist_ok=True)
shutil.copy('%s/work/p_%sh/payload.json' % (A, b), B + '/head/payload.json')
def wt(n, hdr, L): open(B + '/' + n, 'w').write('\t'.join(hdr) + '\n' + ''.join('\t'.join(x) + '\n' for x in L))
wt('RESULTS.tsv', ['address', 'verdict', 'old', 'new', 'reason'], res)
wt('CHECKS.tsv', ['address', 'objgate', 'vland_head/new', 'name_gate', 'pk', 'xrcheck', 'link', 'strict_head/new'], checks)
if not os.path.exists(B + '/UNITS.tsv'): wt('UNITS.tsv', ['address', 'unit'], [[a, a] for a in rows])
wt('SELF_SYMBOLS.tsv', ['address', 'symbol', 'status', 'leaf_given', 'current_line'], selfs)
wt('TABLE_CHANGES.tsv', ['action', 'symbol', 'target', 'witness', 'note'], tc)
wt('HAND_TABLE_CHANGES.tsv', ['action', 'symbol', 'target', 'witness', 'note'], hand)
os.makedirs(B + '/tests', exist_ok=True)
# NF484: tests/ carries only tests the batch changed (brief); unchanged landed tests are not copied
open(B + '/evidence/TABLE_OPEN.tsv', 'w').write('kind\tsymbol\ttarget\tnote\n' + '\n'.join(notes) + ('\n' if notes else ''))
print(b, collections.Counter(r[1] for r in res), 'table', collections.Counter(x[0] for x in tc), 'hand', collections.Counter(x[0] for x in hand), 'notes', len(notes))
