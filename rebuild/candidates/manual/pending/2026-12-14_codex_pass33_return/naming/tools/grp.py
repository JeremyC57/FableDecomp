# grp.py <stage> <groupdir> : one naming group (in-place respells of landed rows from Codex pass 33 units). Never runs package code.
#   units.tsv   addr <TAB> unit dir   (ovr/<addr>.cpp, ovr/<addr>_test.cpp override the unit text; keeptest/<addr> keeps HEAD's test)
# stages: prep (stage files + payloads) | derive (after grades + cmp + pairs: tables) | write <notes dir> (hand-back files)
import sys, os, re, json, csv, hashlib, shutil, subprocess, collections
R = '/home/user/FableDecomp'; S = os.environ['S']; LT = R + '/tools/decomp_pipeline/linux_lane/lane_tools'
stage, G = sys.argv[1:3]
ANON = re.compile(r'\?A0x[0-9a-f]{8}')
STANDIN_RE = re.compile(r"(?:_[0-9a-fA-F]{8}(?![0-9a-fA-F])|@T@@|^\?\w+@T@@|@S@@|^\?\?_?[0-9A-Z][TS]@@|DAT_|FUN_|_vtbl|Unproven|@Native@@|ForwardTarget_|g_obj_|_Retail@@|Methods@@|\bv\d\d@|Virtual\d+@|LAB_|thunk_)")
def rd(p): return open(p, encoding='utf-8', errors='replace').read()
def catalog():
    ps = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' in kv: ent[kv['Address'].lower()] = kv
    return ent
def units(): return [l.split('\t')[:2] for l in rd(G + '/units.tsv').splitlines() if l.strip() and not l.startswith('#')]
def nameset(f): return set(x for l in open(R + '/ghidra_out/' + f, errors='replace') if not l.startswith('#') for x in l.rstrip('\n').split('\t')[:2])
def pdbsets():
    d = {'E': nameset('egor_pdb_names.tsv'), 'F': nameset('fablewin_pdb_names.tsv')}
    dd = set()
    for l in open(R + '/ghidra_out/egod_carved_names.tsv', errors='replace'):
        if l.startswith('#'): continue
        q = l.rstrip('\n').split('\t')
        if len(q) > 2 and q[2] == '1' and '@std@@' not in q[0]: dd.add(q[0])
    d['D'] = dd; return d
def table():
    t = collections.defaultdict(dict)   # target -> {symbol: witness}
    for l in rd(R + '/rebuild/oracles/reloc_bindings.tsv').splitlines()[1:]:
        q = l.split('\t')
        if len(q) >= 3: t[q[1]][q[0]] = q[2]
    return t
def selfsyms():
    s = {}
    for l in rd(R + '/rebuild/oracles/self_symbols.tsv').splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1: s[q[0]] = q
    return s

if stage == 'prep':
    ent = catalog(); os.makedirs(G + '/stage', exist_ok=True); us = units()
    subprocess.run(['python3', LT + '/recheck.py', G + '/head'] + [a for a, _ in us], cwd=R, check=True, stdout=open(G + '/recheck.log', 'w')) if os.makedirs(G + '/head', exist_ok=True) is None else None
    subprocess.run(['python3', S + '/naming/tools/mkpay.py', G], check=True)
    newp = {e['address']: e for e in json.load(open(G + '/new/payload.json'))['result']['authored']}
    files = []
    for a, u in us:
        kv = ent[a]; e = newp[a]
        p = f"{G}/stage/rebuild/src/compiled/{kv['Source']}"; os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf-8', newline='').write(e['source_cpp']); files.append(p)
        hp = rd(f"{R}/rebuild/tests/{kv['TestSource']}") if kv.get('TestSource') else ''
        if kv.get('TestSource') and e['test_cpp'] != hp:
            p = f"{G}/stage/rebuild/tests/{kv['TestSource']}"; os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf-8', newline='').write(e['test_cpp']); files.append(p)
    print(len(us), 'rows staged,', len(files), 'files')

elif stage == 'derive':
    ent = catalog(); us = units(); PD = pdbsets(); tab = table(); ss = selfsyms()
    hp = {e['address']: e for e in json.load(open(G + '/head/payload.json'))['result']['authored']}
    np_ = {e['address']: e for e in json.load(open(G + '/new/payload.json'))['result']['authored']}
    def pairs(w):
        d = collections.defaultdict(set)
        for l in rd(f'{G}/PAIRS_{w}.tsv').splitlines()[1:]:
            a, s, t = l.split('\t'); d[a].add((s, t))
        return d
    H, N = pairs('head'), pairs('new')
    oc = {l.split('\t')[0]: l.split('\t') for l in rd(G + '/OBJCMP.tsv').splitlines()[1:]}
    def grades(w):
        g = {}
        for l in rd(f'{G}/{w}/grade.log').splitlines():
            m = re.match(r'^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s', l)
            if m and m.group(2) not in ('WARN',): g[m.group(1)] = (m.group(2), m.group(3))
        return g
    gh, gn = grades('head'), grades('new')
    rows = [a for a, _ in us]; inG = set(rows)
    def an(s): return ANON.sub('?A0x', s)
    PDA = {k: set(an(x) for x in PD[k] if '?A0x' in x) for k in PD}
    def pdb(s): return ''.join(k for k in 'EFD' if s in PD[k] or ('?A0x' in s and an(s) in PDA[k])) or '-'
    amap = {}
    if os.path.exists(S + '/naming/data/anon_map.tsv'):
        for l in rd(S + '/naming/data/anon_map.tsv').splitlines():
            q = l.split('\t'); amap[(q[0], q[1])] = q[2]
    unproven = set()
    def rh(sym, t, row=None):
        """an anonymous-namespace symbol with retail's hash (PDB / table spelling); unknown -> the row is marked"""
        if '?A0x' not in sym: return sym
        r = amap.get((t, an(sym)))
        if r: return r
        c = [s for s in tab[t] if an(s) == an(sym)]
        if len(c) == 1: return c[0]
        if row: unproven.add((row, t, sym))
        return sym
    def generated(s): return s.startswith(('$', '__', '??_C', '_')) or '@std@@' in s or s.startswith(('??_G', '??_E', '??_7', '??_8', '??_R', '??2@', '??3@', '??_U@', '??_V@', '??_H@', '??_I@', '??_L@', '??_M@'))
    Pd = R + '/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
    havedesc = set(tuple(l.split('\t')[:2]) for f in ('desc_extra.tsv', 'desc_manual.tsv') if os.path.exists(S + '/naming/data/' + f) for l in rd(S + '/naming/data/' + f).splitlines() if l.strip())
    havedesc |= set((l.split('\t')[0].lower(), l.split('\t')[1]) for l in rd(Pd + 'DESCRIPTIVE.tsv').splitlines()[1:]) | set((l.split('\t')[0], l.split('\t')[1]) for l in rd(R + '/rebuild/oracles/descriptive_names.tsv').splitlines()[1:] if '\t' in l)
    # ---- self changes
    selfchg = {}; ssl = []; relabel = []; labels = []
    cat = {}
    for l in rd(R + '/rebuild/oracles/auto-re-candidates.tsv').splitlines()[1:]:
        q = l.split('\t'); cat[q[0]] = q[1]
    for a in rows:
        if a not in oc or oc[a][1] != 'SAME': continue
        old, new = oc[a][2], oc[a][3]
        st = gn[a][0] if a in gn else '?'
        cur = ss.get(a)
        if an(old) == an(new):
            # same name (only the scratch hash could differ): a self line is added only when the row has none, with retail's hash
            if not cur or not cur[1]:
                n2 = rh(new, a)
                if '?A0x' not in n2 or n2 != new or (a, an(new)) in amap: ssl.append(f'{a}\t{n2}\t{st}\t{n2}')
            continue
        n2 = rh(new, a, a); ssl.append(f'{a}\t{n2}\t{st}\t{n2}'); selfchg[a] = (old, n2)
    # ---- table changes
    tc = []; notes = []; adds = set(); dels = set()
    newbind = collections.defaultdict(set)   # (sym,target) -> rows in the group that bind it after
    for a in rows:
        for p in N[a]: newbind[p].add(a)
    for a in rows:
        if a not in oc or oc[a][1] != 'SAME': continue
        for (s, t) in sorted(H[a] - N[a]):
            if tab[t].get(s) == a:
                # the row was the table witness of a spelling it no longer binds
                dels.add((s, t, a))
        hn = set((an(s), t) for s, t in H[a])
        for (s, t) in sorted(N[a] - H[a]):
            if (an(s), t) in hn and '?A0x' in s: continue          # the same anonymous name, hash of another compile
            s2 = rh(s, t, a)
            if s2 not in tab[t] and (s2, t) not in adds: adds.add((s2, t)); tc.append(('add', s2, t, a))
    # self lines: the table also holds (self symbol, self address, witness) pairs from callers; old self spelling is handled by callers' own diff
    tcl = [('delete', s, t, a) for (s, t, a) in sorted(dels)] + tc
    open(G + '/TABLE_CHANGES.raw.tsv', 'w').write('action\tsymbol\ttarget\twitness\tnote\n' + ''.join(f'{x[0]}\t{x[1]}\t{x[2]}\t{x[3]}\t\n' for x in tcl))
    open(G + '/SELF_SYMBOLS.tsv', 'w').write(''.join(x + '\n' for x in ssl))
    # ---- renames (per row: target old -> new) and the name gate
    ren = []; gate = []
    for a in rows:
        if a not in oc: continue
        if a in selfchg: ren.append((a, a, 'self') + selfchg[a])
        ht = collections.defaultdict(set); nt = collections.defaultdict(set)
        for s, t in H[a]: ht[t].add(s)
        for s, t in N[a]: nt[t].add(s)
        for t in sorted(set(ht) | set(nt)):
            if set(map(an, ht[t])) != set(map(an, nt[t])):
                ren.append((a, t, 'callee', ' | '.join(sorted(ht[t] - nt[t])), ' | '.join(sorted(rh(x, t) for x in nt[t] - ht[t]))))
    out = ['row\ttarget\tkind\told\tnew\told_pdb\tnew_pdb\ttarget_self\ttable_spellings\tverdict']
    for a, t, k, old, new in ren:
        v = []
        news = [x for x in new.split(' | ') if x]; olds = [x for x in old.split(' | ') if x]
        tself = (np_[t]['leaf'] if t in np_ and oc.get(t, ['', ''])[1] == 'SAME' else (ss.get(t) or ['', ''])[1])
        if t in np_ and oc.get(t, ['', ''])[1] == 'SAME': tself = oc[t][3]
        for n in news:
            if any(pdb(o) != '-' for o in olds) and pdb(n) == '-': v.append('OLD_PDB_NEW_NOT')
            if pdb(n) == '-' and not generated(n):
                v.append('NEW_NOT_PDB')
                if (t, n) not in havedesc: v.append('NO_DESCRIPTIVE')
                elif k == 'self' and '// Descriptive:' not in np_[a]['source_cpp']: v.append('NO_DESCRIPTIVE_MARK')
            if any(u[0] == a and u[1] == t for u in unproven): v.append('ANON_HASH_UNPROVEN')
            if STANDIN_RE.search(n): v.append('NEW_IS_STANDIN')   # a placeholder spelling (the tracker's stand-in markers) is not a name
            if tself and ANON.sub('?A0x', tself) != ANON.sub('?A0x', n) and k == 'callee': v.append('SELF_DIFFERS')
            # the new symbol already bound at another address
            others = [x for x in tab if x != t and n in tab[x]]
            if others: v.append('MULTI_TARGET:' + ','.join(others[:4]))
        out.append('\t'.join([a, t, k, old, new, ','.join(pdb(o) for o in olds), ','.join(pdb(n) for n in news), tself, ' | '.join(sorted(tab[t])), ';'.join(sorted(set(v))) or 'OK']))
    open(G + '/RENAMES.tsv', 'w').write('\n'.join(out) + '\n')
    # ---- per-row summary
    g = ['address\tobjcmp\thead_grade\thead_test\tnew_grade\tnew_test\told_self\tnew_self\tself_pdb']
    for a in rows:
        o = oc.get(a, [a, 'NO_CMP', '', '']); g.append('\t'.join([a, o[1], *gh.get(a, ('?', '?')), *gn.get(a, ('?', '?')), o[2], o[3], pdb(o[3]) if o[3] else '']))
    open(G + '/ROWS.tsv', 'w').write('\n'.join(g) + '\n')
    bad = [x for x in g[1:] if x.split('\t')[1] != 'SAME' or 'MATCH' not in x.split('\t')[4] or x.split('\t')[5] != 'PASS']
    print(len(rows), 'rows;', len(rows) - len(bad), 'clean;', len(tcl), 'table changes;', len(ssl), 'self lines;', len(ren), 'renames')
    for x in bad: print('  NOT CLEAN', x[:150])
    c = collections.Counter(v for l in out[1:] for v in l.split('\t')[-1].split(';')); print(dict(c))

if stage == 'meta':
    # after derive: RELABEL.tsv, LABELS.tsv, DESCRIPTIVE.tsv, CATALOG.tsv (inputs to the tracker sim)
    ent = catalog(); us = units(); PD = pdbsets()
    def pdb(s): return ''.join(k for k in 'EFD' if s in PD[k]) or '-'
    hp = {e['address']: e for e in json.load(open(G + '/head/payload.json'))['result']['authored']}
    np_ = {e['address']: e for e in json.load(open(G + '/new/payload.json'))['result']['authored']}
    rows = [l.split('\t') for l in rd(G + '/ROWS.tsv').splitlines()[1:]]
    cat = {}
    for l in rd(R + '/rebuild/oracles/auto-re-candidates.tsv').splitlines()[1:]:
        q = l.split('\t'); cat[q[0]] = q[1]
    P = R + '/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
    cdesc = {}
    for l in rd(P + 'DESCRIPTIVE.tsv').splitlines()[1:]:
        q = l.split('\t'); cdesc[(q[0].lower(), q[1])] = q
    xdesc = {tuple(l.split('\t')[:2]): l for f in ('desc_extra.tsv', 'desc_manual.tsv') if os.path.exists(S + '/naming/data/' + f) for l in rd(S + '/naming/data/' + f).splitlines() if l.strip()}
    rdesc = collections.defaultdict(list)
    for l in rd(R + '/rebuild/oracles/descriptive_names.tsv').splitlines()[1:]:
        q = l.split('\t'); rdesc[q[0]].append(q)
    rel = []; lab = ['address\tname\tevidence']; desc = ['action\taddress\tsymbol\tbasis\tnote']; catl = ['address\tsource\ttest\tpass\tflags\tmodule']
    chg = [r for r in rows if r[1] == 'SAME' and r[6] != r[7]]
    if chg:
        q = subprocess.run(['python3', LT + '/c32x/tools/qname.py'] + [r[7] for r in chg], capture_output=True, text=True).stdout.splitlines()
        for r, l in zip(chg, q):
            mod, name = (l.split('\t') + [''])[:2]
            g = re.match(r'\?\?_([GE])(.+?)@@[A-Z]', r[7])
            if g:   # deleting destructors: llvm-undname's quoted name does not survive qname's split
                cls = subprocess.run(['python3', LT + '/c32x/tools/qname.py', '??1' + g.group(2) + '@@QAE@XZ'], capture_output=True, text=True).stdout.split('\t')[0].strip()
                mod, name = cls, "`scalar_deleting_destructor'" if g.group(1) == 'G' else "`vector_deleting_destructor'"
            elif "'" in name or '`' in name: continue
            mod = mod.replace(' ', '_'); name = name.replace(' ', '_')
            if not name or not mod: continue
            if cat.get(r[0]) != f'{mod}::{name}' and not ANON.search(r[7]): rel.append(f'{r[0]}\t{mod}\t{name}')
            lab.append(f'{r[0]}\t{mod}::{name}\tCodex pass 33 naming: {r[7]} (PDB sets: {pdb(r[7])}); object equal to HEAD apart from names')
    # descriptive: every renamed address whose new spelling is in no PDB set
    seen = set()
    for l in rd(G + '/RENAMES.tsv').splitlines()[1:]:
        q = l.split('\t'); t = q[1]
        for n in q[4].split(' | '):
            if not n or pdb(n) != '-' or (t, n) in seen: continue
            seen.add((t, n))
            have = [x for x in rdesc.get(t, []) if x[1] == n]
            if have: continue
            c = cdesc.get((t, n)); line = ''
            if c: line = f'{t}\t{n}\t{c[2]}\t{c[3]} (Codex pass 33 DESCRIPTIVE.tsv)'
            elif (t, n) in xdesc: line = xdesc[(t, n)]
            # one address, one registry line: an address that already has a line for another spelling takes a replace
            if line: desc.append(('replace\t' if rdesc.get(t) else 'add\t') + line)
            elif q[2] == 'self':
                for x in rdesc.get(t, []): desc.append('remove\t' + '\t'.join(x[:4]))
    for r in rows:
        a = r[0]
        if r[7] and pdb(r[7]) != '-' and r[6] != r[7]:
            for x in rdesc.get(a, []): desc.append('remove\t' + '\t'.join(x[:4]))
    for a, _ in us:
        kv = ent[a]; h, n = hp[a], np_[a]
        hf = ' '.join(h.get('flags', [])); nf = ' '.join(n.get('flags', []))
        if h['pass_pattern'] != n['pass_pattern'] or hf != nf:
            fl = ('/O2 /Oy /W3 ' + nf).strip()
            catl.append(f"{a}\t\t\t{n['pass_pattern'] if h['pass_pattern'] != n['pass_pattern'] else ''}\t{fl if hf != nf else ''}\t")
    open(G + '/RELABEL.tsv', 'w').write(''.join(x + '\n' for x in rel)); open(G + '/LABELS.tsv', 'w').write('\n'.join(lab) + '\n')
    open(G + '/DESCRIPTIVE.tsv', 'w').write('\n'.join(dict.fromkeys(desc)) + '\n'); open(G + '/CATALOG.tsv', 'w').write('\n'.join(catl) + '\n')
    print('relabel', len(rel), 'labels', len(lab) - 1, 'descriptive', len(desc) - 1, 'catalog', len(catl) - 1)

if stage == 'write':
    D = sys.argv[3]; os.makedirs(D, exist_ok=True)
    fl = ['staged_path\tsha1\tlines\tscratch_location']
    for d, _, fs in sorted(os.walk(G + '/stage')):
        for f in sorted(fs):
            p = d + '/' + f; b = open(p, 'rb').read(); fl.append(f"{os.path.relpath(p, G + '/stage')}\t{hashlib.sha1(b).hexdigest()}\t{b.count(10)}\t{p.replace(S, '$S')}")
    open(D + '/FILES.tsv', 'w').write('\n'.join(fl) + '\n')
    for f in ('TABLE_CHANGES.tsv', 'SELF_SYMBOLS.tsv', 'RELABEL.tsv', 'LABELS.tsv', 'DESCRIPTIVE.tsv', 'CATALOG.tsv', 'EXPECTED_MOVES.tsv', 'SPELLING_MOVES.tsv', 'RENAMES.tsv', 'CENSUS.tsv'):
        if os.path.exists(G + '/' + f): shutil.copy(G + '/' + f, D + '/' + f)
    rows = [l.split('\t') for l in rd(G + '/ROWS.tsv').splitlines()[1:]]
    pk = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:6] for l in rd(G + '/PK.tsv').splitlines()}
    vt = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:] for l in rd(G + '/VT.tsv').splitlines()} if os.path.exists(G + '/VT.tsv') else {}
    inc = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1] for l in rd(G + '/INCLUDERS.tsv').splitlines()} if os.path.exists(G + '/INCLUDERS.tsv') else {}
    g = ['address\tnew_grade_strict\tnew_test\thead_grade\thead_test\tobjcmp_vs_head\tpk_all_new\thead_NEQ\tgained_holds\tvftables\tincluders\told_self\tnew_self']
    for r in rows:
        p = pk.get(r[0], ['?'] * 5)
        g.append('\t'.join([r[0], r[4], r[5], r[2], r[3], r[1], ' '.join(p[:3]), p[3].replace('head_NEQ=', ''), p[4].replace('gained_holds=', ''), ' | '.join(vt.get(r[0], ['-'])), inc.get(r[0], '-'), r[6], r[7]]))
    open(D + '/GATES.tsv', 'w').write('\n'.join(g) + '\n')
    print('wrote', D, len(rows), 'rows', len(fl) - 1, 'files')
