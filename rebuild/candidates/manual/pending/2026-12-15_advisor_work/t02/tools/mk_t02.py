#!/usr/bin/env python3
"""mk_t02.py <worktree> <cache> <NEVER_RECORDED.tsv> <table after t01> <objects.tsv> <outdir> : batch B of the never-recorded lines
(RULINGS A3.2): per-TU symbol classes whose one name at several retail addresses is legitimate, or stand-ins that feed the placeholder
queue. Every other line whose symbol is at another target goes to AUDIT.tsv (the t03 callee-identity audit). Classes:
  einit     `_$E<n>` (dynamic initializer / atexit thunk: the compiler's TU-local name), spelt through reloc_identity.binding_spelling
            exactly as record_bindings would (a registered compiler_locals pair gets its PDB name)
  static    a C / C++ symbol the witness object DEFINES with storage class 3 (static: internal linkage), proven from the compiled object
  anon      an anonymous-namespace symbol (`?A0x<hash>`: internal linkage by construction); the hash is retail's when the exe's RTTI
            carries one for that name, else a PDB set's, else the census build's (`rebuild hash` in the note)
  vft_standin  `??_7X@@6B@` whose class X is no PDB class (struct_layouts_egor) and whose spelling is in no PDB name set: a stand-in
            model class (single-letter, template arguments dropped, made-up)
  placeholder  the census classes the spelling as a placeholder, or its class is a single letter, or it carries an AutoTiny name
A line is taken only when its witness is proven by the census cache (as t01). Writes TABLE_CHANGES.tsv, WITNESS_PROOF.tsv,
LINKAGE.tsv (static lines: witness and the storage class the land check re-reads), CLASSES.tsv (every held line with its class) and
AUDIT.tsv."""
import sys, os, re, csv, hashlib, collections, subprocess
WT, CACHE, NEV, TB, OBJS, OUT = sys.argv[1:7]; os.makedirs(OUT, exist_ok=True)
sys.path.insert(0, WT + '/tools/decomp_pipeline'); import reloc_identity as R
AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)
ps = open(WT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
def cache(a):
    h = hashlib.sha1(open(WT + "/rebuild/src/compiled/" + ent[a]["Source"], 'rb').read()).hexdigest(); p = f"{CACHE}/{a}.{h}.tsv"
    if not os.path.exists(p): return h, None, None, set()
    L = open(p).read().splitlines(); _, st, kind, note = (L[0].split('\t') + ['', '', '', ''])[:4]
    return h, st, (kind, note), {tuple(l.split('\t')[:2]) for l in L[1:]}
nev = [l.split('\t') for l in open(NEV).read().splitlines()[1:]]
tb = collections.defaultdict(set); have = set(); whash = collections.defaultdict(set); haveN = set()
for l in open(TB).read().splitlines()[1:]:
    s, t, w = l.split('\t'); tb[s].add(t); have.add((s, t)); haveN.add((N(s), t))
    whash[w.lower()].update(AN.findall(s))   # the anonymous-namespace hash the landed tree's compile of witness w emits
ns = collections.defaultdict(set)
for x in nev: ns[x[1]].add(x[2])
nwcls = {}
for r in csv.DictReader(open(WT + '/rebuild/candidates/manual/pending/2026-12-14_full_census/NAMING_WORK.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    nwcls[(r['spelling'], r['address'])] = r['class']
pdbnames = set()
for f, c in (('egor_pdb_names.tsv', 1), ('fablewin_pdb_names.tsv', 1), ('egod_carved_names.tsv', 0)):
    for l in open(WT + '/ghidra_out/' + f, errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > c and not l.startswith('#'): pdbnames.add(q[c])
pdbn = {N(s): s for s in pdbnames if '?A0x' in s}
pdbcls = {l.split('\t')[0] for l in open(WT + '/ghidra_out/struct_layouts_egor.tsv', errors='replace')}
exe = open(os.environ['FABLE_EXE'], 'rb').read()
objs = {}
for l in open(OBJS):
    a, leaf, o = l.rstrip('\n').split('\t'); objs[a] = o
def linkage(o, sym):
    secs, syms = R.coff_read(o); out = set()
    for v in syms.values():
        if N(v['name']) == N(sym): out.add(('static' if v['cls'] == 3 else 'extern') + ('_def' if v['sec'] > 0 else '_undef'))
    return ','.join(sorted(out)) or 'absent'
def dem(s):
    r = subprocess.run(['llvm-undname', s], capture_output=True, text=True).stdout.strip().splitlines()
    return r[-1] if r else s
def anon_spelling(sym, wit):
    if N(sym) in pdbn: return pdbn[N(sym)], 'PDB hash'
    # retail RTTI: `.?AV<name>@?A0x<hash>@@` for the anonymous-namespace class the symbol names
    for m in re.finditer(r"([A-Za-z_]\w*)@\?A0x([0-9a-f]{8})@", sym):
        hits = set(re.findall(rb"\.\?A[UV]" + re.escape(m.group(1).encode()) + rb"@\?A0x([0-9a-f]{8})@@", exe))
        if len(hits) == 1:
            h = hits.pop().decode(); return sym.replace('?A0x' + m.group(2), '?A0x' + h), 'retail RTTI hash'
    # the ?A0x hash hashes the build path, so the census build's hash is one no landing emits (0 of 392 census lines of landed ?A0x
    # table lines carry the table's hash): take the hash the table's own lines of the same witness carry (same TU), else hold the line
    hs = whash.get(wit, set())
    if len(hs) == 1: return AN.sub(next(iter(hs)), sym), 'landed TU hash (the table\'s ?A0x lines of witness ' + wit + ')'
    return None, 'no retail RTTI, PDB or landed-TU hash'
def single_letter(sym):
    return re.search(r"(^\?\?[0-9_][0-9A-Z]?|@)([A-Z])@@", sym) is not None
def classify(cls, sym, tgt, wit, binders):
    if re.fullmatch(r"_\$E\d+", sym): return 'einit', ''
    if '?A0x' in sym: return 'anon', ''
    k = nwcls.get((sym, tgt), '?')
    if sym in pdbnames: return 'audit', 'a PDB-set name at two addresses (no stand-in: a template argument like `@G@@` is no single-letter class)'
    if k.startswith('placeholder') or single_letter(sym) or 'AutoTiny' in sym: return 'placeholder', k
    if sym.startswith('??_7'):
        c = dem(sym).replace('const ', '').replace("::`vftable'", '').strip()
        if c not in pdbcls and not k.startswith('pdb') and sym not in pdbnames: return 'vft_standin', f'class {c} is no PDB class'
        return 'audit', f'vftable of a PDB class ({c}) or a PDB spelling at two addresses'
    if wit in objs:
        lk = linkage(objs[wit], sym)
        if lk == 'static_def': return 'static', 'witness object defines it with storage class 3'
        return 'audit', f'linkage in the witness object: {lk} (a one-row TU declares a callee extern, so this does not prove external linkage)'
    return 'audit', 'no witness object read'
tc = ['action\tsymbol\ttarget\twitness\tnote']; wp = {}; lk = ['symbol\ttarget\twitness\texpect']; cl = ['class\tsymbol\ttarget\twitness\tbinders\twhy']
au = ['symbol\ttarget\twitness\tbinders\ttable_targets\tlist_targets\tcensus_class\twhy']
cnt = collections.Counter(); seen = set()
for kcls, sym, tgt, wit, binders, rem in nev:
    other = (tb.get(sym, set()) | ns[sym]) - {tgt}
    if not other and '?A0x' not in sym: continue   # batch A (t01)
    c, why = classify(kcls, sym, tgt, wit, binders)
    cl.append(f'{c}\t{sym}\t{tgt}\t{wit}\t{binders}\t{why}'); cnt[c] += 1
    if c == 'audit':
        au.append(f'{sym}\t{tgt}\t{wit}\t{binders}\t{",".join(sorted(tb.get(sym, [])))}\t{",".join(sorted(ns[sym] - {tgt}))}\t{nwcls.get((sym, tgt), "?")}\t{why}'); continue
    h, st, kn, pairs = cache(wit)
    if st not in ('MATCH', 'RELOCATION_MATCH') or kn[0] == 'F' or 'RELOC_' in kn[1] or (sym, tgt) not in pairs:
        au.append(f'{sym}\t{tgt}\t{wit}\t{binders}\t-\t-\t{nwcls.get((sym, tgt), "?")}\twitness not proven by the cache ({st})'); cnt['unproven'] += 1; continue
    spell, note = sym, c
    if c == 'einit':
        spell = R.binding_spelling(WT, wit, sym, int(tgt, 16))
        if spell != sym: note += ': compiler_locals PDB name'
    elif c == 'anon':
        if (N(sym), tgt) in haveN: cnt['already_in_table_as_anon_hash_variant'] += 1; continue
        spell, how = anon_spelling(sym, wit); note += ': ' + how
        if spell is None:
            au.append(f'{sym}\t{tgt}\t{wit}\t{binders}\t-\t-\t{nwcls.get((sym, tgt), "?")}\tanon held: {how}'); cnt['anon_held'] += 1; continue
    elif c == 'static':
        lk.append(f'{sym}\t{tgt}\t{wit}\tstatic_def')
    if (spell, tgt) in have: cnt['already_in_table_as_' + c] += 1; continue   # e.g. the registered compiler_locals pair, recorded under its PDB name
    if (spell, tgt) in seen: continue
    seen.add((spell, tgt))
    tc.append(f'add\t{spell}\t{tgt}\t{wit}\tt02 {note}'); wp[wit] = f'{wit}\t{h}\t{st}'
open(OUT + '/TABLE_CHANGES.tsv', 'w').write('\n'.join(tc) + '\n')
open(OUT + '/WITNESS_PROOF.tsv', 'w').write('\n'.join(['witness\tsource_sha1\tgrade'] + [wp[k] for k in sorted(wp)]) + '\n')
open(OUT + '/LINKAGE.tsv', 'w').write('\n'.join(lk) + '\n')
open(OUT + '/CLASSES.tsv', 'w').write('\n'.join(cl) + '\n')
open(OUT + '/AUDIT.tsv', 'w').write('\n'.join(au) + '\n')
print(dict(cnt), 'adds', len(tc) - 1)
