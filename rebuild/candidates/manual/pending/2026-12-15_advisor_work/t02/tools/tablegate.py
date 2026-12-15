#!/usr/bin/env python3
"""tablegate.py: the checks of a table-only reloc_bindings kit (advisor t01 / t02, 2026-12-15). Run from the repo root.

  tablegate.py proof <kit> <cache>        every TABLE_CHANGES add is proven by the census cache: WITNESS_PROOF.tsv's source sha1 is the
                                          witness's current source, its cache file grades as recorded, is no funclet row, carries no
                                          HARD reloc note and holds the (symbol, target) pair; the pair is not in the table yet.
                                          Then the grader's only table read (reloc_identity.check: RELOC_CONFLICT, symbol -> first
                                          table target) is evaluated over EVERY catalog row's cached pairs, with the table before and
                                          after the change; the two warning sets must be equal (a kit may list the expected new ones in
                                          CONFLICT_DELTA.tsv). Rows with no cache file at their current source sha1 stop the gate.
  tablegate.py sample <kit> <n> <extra..> a seeded sample of witness rows (sha1 of `kit:addr`, smallest first) plus the extra rows
  tablegate.py fidcmp <fidcache> <cache> <rows>   the sample's fresh census lines equal the census cache (?A0x hashes normalised:
                                          they hash the build directory)
  tablegate.py trk <base.json> <after.json> <kit> [--measure]   status moves == EXPECTED_MOVES.tsv and spelling-count changes ==
                                          SPELLING_MOVES.tsv, exactly (--measure writes both files instead)
  tablegate.py delta <before> <after> <expected_delta.tsv> [--measure]   line-set delta of two outputs (`+line` / `-line`) == file
  tablegate.py linkage <kit> <objects.tsv>  each LINKAGE.tsv line (symbol target witness expect): the freshly compiled witness object
                                          defines the symbol with the expected storage class (static_def = class 3: internal linkage)
"""
import sys, os, re, csv, json, hashlib, collections

AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)

def catalog():
    ps = open("rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if "Address" in kv: ent[kv["Address"].lower()] = kv
    return ent

def sha(p):
    try: return hashlib.sha1(open(p, 'rb').read()).hexdigest()
    except OSError: return None

def read_cache(path):
    L = open(path).read().splitlines(); h = (L[0].split('\t') + [''] * 5)[:5]
    return h[1], h[2], h[3], [tuple(l.split('\t')[:2]) for l in L[1:] if l]

def table_first(rows):
    """reloc_identity.bindings_table: symbol -> first listed target (setdefault)."""
    f = {}
    for s, t, w in rows: f.setdefault(s, t)
    return f

AN0 = re.compile(r'\?A0x[0-9a-f]{8}')
def proof(kit, cache, measure=False):
    ent = catalog(); bad = []
    tab = [l.split('\t')[:3] for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
    have = {(s, t) for s, t, w in tab}
    wp = {r['witness']: r for r in csv.DictReader(open(f'{kit}/WITNESS_PROOF.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
    adds = []; other = []
    for r in csv.DictReader(open(f'{kit}/TABLE_CHANGES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r['action'] == 'add': adds.append((r['symbol'], r['target'].lower(), r['witness'].lower()))
        else: other.append(r)
    if other: bad.append(f'{len(other)} non-add lines: this gate proves adds only')
    wc = {}
    for w, r in wp.items():
        if w not in ent: bad.append(f'witness {w} has no catalog row'); continue
        h = sha('rebuild/src/compiled/' + ent[w]['Source'])
        if h != r['source_sha1']: bad.append(f'witness {w} source changed since the kit was built ({r["source_sha1"][:10]} -> {(h or "-")[:10]}): regenerate'); continue
        p = f'{cache}/{w}.{h}.tsv'
        if not os.path.exists(p): bad.append(f'witness {w}: no census cache file {os.path.basename(p)}'); continue
        st, kind, note, pairs = read_cache(p)
        if st != r['grade'] or st not in ('MATCH', 'RELOCATION_MATCH'): bad.append(f'witness {w}: cache grade {st}, kit says {r["grade"]}')
        if kind == 'F': bad.append(f'witness {w} is a funclet row')
        if 'RELOC_' in note: bad.append(f'witness {w} carries a HARD reloc note: {note[:80]}')
        wc[w] = set(pairs)
    for s, t, w in adds:
        if w not in wc: bad.append(f'add {s[:60]} {t}: witness {w} not proven'); continue
        if (s, t) not in wc[w] and (AN0.sub('?A0x', s), t) not in {(AN0.sub('?A0x', x), y) for x, y in wc[w]}:   # t02: an `?A0x` line may carry retail's / a PDB's hash
            bad.append(f'add {s[:60]} {t}: witness {w} does not bind it')
        if (s, t) in have: bad.append(f'add {s[:60]} {t}: already in the table (regenerate)')
    # the grader's table read over every catalog row
    after = tab + [[s, t, w] for s, t, w in adds]
    f0, f1 = table_first(tab), table_first(after)
    missing = []; rows = 0; w0 = set(); w1 = set()
    for a, kv in ent.items():
        h = sha('rebuild/src/compiled/' + kv['Source']); p = f'{cache}/{a}.{h}.tsv'
        if not os.path.exists(p): missing.append(a); continue
        st, kind, note, pairs = read_cache(p); rows += 1
        if st not in ('MATCH', 'RELOCATION_MATCH') or kind == 'F' or 'RELOC_UNCHECKED' in note: continue   # check() never runs / reads no pairs
        sym2t = collections.defaultdict(set)
        for s, t in pairs: sym2t[s].add(t)
        for s, ts in sym2t.items():
            t = next(iter(sorted(ts)))
            if s.startswith('??_7'): continue
            if s in f0 and f0[s] != t: w0.add((a, s, t, f0[s]))
            if s in f1 and f1[s] != t: w1.add((a, s, t, f1[s]))
    if missing: bad.append(f'{len(missing)} catalog rows have no census cache file at their current source sha1 (first {missing[:5]}): regenerate')
    exp = set(); gained = w1 - w0
    if measure and gained:
        open(f'{kit}/CONFLICT_DELTA.tsv', 'w').write('row\tsymbol\ttarget_here\tfirst_table_target\n' + ''.join('\t'.join(x) + '\n' for x in sorted(gained)))
    if os.path.exists(f'{kit}/CONFLICT_DELTA.tsv'):
        for l in open(f'{kit}/CONFLICT_DELTA.tsv').read().splitlines()[1:]:
            q = l.split('\t'); exp.add((q[0], q[1], q[2], q[3]))
    gained = w1 - w0; lost = w0 - w1
    if gained != exp: bad.append(f'RELOC_CONFLICT warnings gained {len(gained)} (expected {len(exp)}): ' + '; '.join(f'{a} {s[:50]} {t}/{u}' for a, s, t, u in sorted(gained - exp)[:5]))
    if lost: bad.append(f'RELOC_CONFLICT warnings lost {len(lost)}: ' + '; '.join(f'{a} {s[:50]}' for a, s, t, u in sorted(lost)[:5]))
    print(f'proof: {len(adds)} adds, {len(wc)} witnesses proven from the cache; {rows} catalog rows read; RELOC_CONFLICT warnings '
          f'{len(w0)} before, {len(w1)} after, gained {len(gained)} (expected {len(exp)}), lost {len(lost)}')
    for b in bad[:40]: print('  BAD', b)
    return 1 if bad else 0

def sample(kit, n, extra):
    ws = sorted({r['witness'] for r in csv.DictReader(open(f'{kit}/TABLE_CHANGES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)})
    tag = os.path.basename(kit.rstrip('/'))
    pick = sorted(ws, key=lambda a: hashlib.sha1(f'{tag}:{a}'.encode()).hexdigest())[:n]
    for a in sorted(set(pick) | set(extra)): print(a)
    return 0

def fidcmp(fid, cache, rows):
    ent = catalog(); bad = []; n = 0
    for a in open(rows).read().split():
        h = sha('rebuild/src/compiled/' + ent[a]['Source']); p0 = f'{cache}/{a}.{h}.tsv'; p1 = f'{fid}/{a}.{h}.tsv'
        if not os.path.exists(p1): bad.append(f'{a}: no fresh line'); continue
        if not os.path.exists(p0): bad.append(f'{a}: no census line'); continue
        x0 = N(open(p0).read()); x1 = N(open(p1).read()); n += 1
        if x0 != x1: bad.append(f'{a}: fresh census line differs from the cache')
    print(f'fidelity: {n} sample rows recompiled; {len(bad)} differ from the census cache'); [print('  BAD', b) for b in bad[:20]]
    return 1 if bad or n == 0 else 0

def trk(b, a, kit, measure):
    b, a = json.load(open(b)), json.load(open(a)); st = lambda r: (r or {}).get('status') or '-'
    mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
    sp = {x: (st(a.get(x)), str(b[x].get('n_spellings')), str(a[x].get('n_spellings'))) for x in set(b) & set(a)
          if x not in mv and str(b[x].get('n_spellings')) != str(a[x].get('n_spellings'))}
    if measure:
        open(f'{kit}/EXPECTED_MOVES.tsv', 'w').write('address\tfrom\tto\tself_leaf\n' + ''.join(f'{x}\t{f}\t{t}\t{(a.get(x) or {}).get("self_leaf", "")}\n' for x, (f, t) in sorted(mv.items())))
        open(f'{kit}/SPELLING_MOVES.tsv', 'w').write('address\tstatus\tn_before\tn_after\n' + ''.join(f'{x}\t{s}\t{p}\t{q}\n' for x, (s, p, q) in sorted(sp.items())))
        print(f'measured: {len(mv)} status moves, {len(sp)} spelling-count changes'); return 0
    exp = {r['address'].lower(): (r['from'], r['to']) for r in csv.DictReader(open(f'{kit}/EXPECTED_MOVES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
    esp = {r['address'].lower(): (r['status'], r['n_before'], r['n_after']) for r in csv.DictReader(open(f'{kit}/SPELLING_MOVES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
    bad = [f'UNEXPECTED {x} {v}' for x, v in mv.items() if exp.get(x) != v] + [f'MISSING {x} {v}' for x, v in exp.items() if x not in mv]
    bad += [f'SPELLING {x} {v} expected {esp.get(x)}' for x, v in sp.items() if esp.get(x) != v] + [f'SPELLING_MISSING {x} {v}' for x, v in esp.items() if x not in sp]
    c = collections.Counter(mv.values())
    print(f'tracker: moves {len(mv)} expected {len(exp)}; spelling-count changes {len(sp)} expected {len(esp)}; mismatches {len(bad)}')
    for (f, t), k in c.most_common(): print(f'  {k}\t{f} -> {t}')
    for x in sorted(bad)[:40]: print('  BAD', x)
    return 1 if bad else 0

def delta(f0, f1, ef, measure):
    a = set(open(f0).read().splitlines()); b = set(open(f1).read().splitlines())
    d = sorted(['+' + l for l in b - a] + ['-' + l for l in a - b])
    if measure: open(ef, 'w').write(''.join(l + '\n' for l in d)); print(f'measured delta {len(d)} lines -> {ef}'); return 0
    e = sorted(l for l in open(ef).read().splitlines() if l) if os.path.exists(ef) else []
    print(f'delta {os.path.basename(ef)}: {len(d)} lines, expected {len(e)}: {"same" if d == e else "DIFFERENT"}')
    for l in sorted(set(d) ^ set(e))[:20]: print('  BAD', l)
    return 0 if d == e else 1

def linkage(kit, objs):
    sys.path.insert(0, 'tools/decomp_pipeline'); import reloc_identity as RI
    ob = {}
    for l in open(objs):
        a, leaf, o = l.rstrip('\n').split('\t'); ob[a] = o
    bad = []; n = 0
    for r in csv.DictReader(open(f'{kit}/LINKAGE.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        o = ob.get(r['witness'])
        if not o: bad.append(f"{r['witness']}: no fresh object"); continue
        secs, syms = RI.coff_read(o); got = set()
        for v in syms.values():
            if N(v['name']) == N(r['symbol']): got.add(('static' if v['cls'] == 3 else 'extern') + ('_def' if v['sec'] > 0 else '_undef'))
        got = ','.join(sorted(got)) or 'absent'; n += 1
        if got != r['expect']: bad.append(f"{r['symbol'][:60]} in {r['witness']}: {got}, expected {r['expect']}")
    print(f'linkage: {n} lines read from fresh witness objects; {len(bad)} differ'); [print('  BAD', b) for b in bad[:20]]
    return 1 if bad or n == 0 else 0

if __name__ == '__main__':
    c = sys.argv[1]; m = '--measure' in sys.argv; v = [x for x in sys.argv[2:] if x != '--measure']
    sys.exit({'proof': lambda: proof(*v[:2], m), 'sample': lambda: sample(v[0], int(v[1]), v[2:]), 'fidcmp': lambda: fidcmp(*v[:3]),
              'trk': lambda: trk(*v[:3], m), 'delta': lambda: delta(*v[:3], m), 'linkage': lambda: linkage(*v[:2])}[c]())
