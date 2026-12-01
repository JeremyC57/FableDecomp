#!/usr/bin/env python3
"""trk_sandbox25.py <sandbox dir> [spec.json] (HP25: + spec key table_add_file): tracker dry run in a shadow repo (C31L; after nf490/sandbox482.py).
Top-level repo entries are symlinks except rebuild/ and tools/ (dirs of symlinks). Real copies: rebuild/build_candidates.ps1,
rebuild/oracles/{reloc_bindings,self_symbols,auto-re-candidates,descriptive_names}.tsv, tools/decomp_pipeline/naming_status.py
(its ROOT is two levels up), and every rebuild/src/compiled shard that receives a file. The repo is never opened for writing.
spec.json: {"rows": [{"addr","module","name","base","src","test","pass","catalog_name","length","self_symbol","relpairs":[[sym,hex]]}],
            "units": [{"addr","src","relpairs_old":[[sym,hex]],"relpairs_new":[[sym,hex]]}],
            "descriptive": [[addr, symbol, basis]], "descriptive_remove": [addr] (HP12)}
Rows are added as landing would add them (catalog entry, source, self_symbols line, catalog oracle line without bytes, record_bindings
of the row's relocation pairs). Units replace the landed source; table lines witnessed by the unit address whose symbol the unit no
longer binds are removed, the new symbols recorded. Then runs naming_status.py --out <sb>/status --dump-rec <sb>/status/rec.json."""
import os, sys, json, shutil, subprocess, csv
R = '/home/user/FableDecomp'
sb = os.path.abspath(sys.argv[1]); spec = json.load(open(sys.argv[2])) if len(sys.argv) > 2 else {}
sys.path.insert(0, R + '/tools/decomp_pipeline'); argv0 = sys.argv; sys.argv = ['x']
import naming_status as ns
import verify_and_land as V
import reloc_identity as RI
sys.argv = argv0
assert not os.path.exists(sb), 'sandbox exists: ' + sb
def mirror(src, dst, keep=()):
    os.makedirs(dst, exist_ok=True)
    srcs = [src + '/' + e for e in os.listdir(src) if e not in keep]
    for i in range(0, len(srcs), 500):   # HP16: every symlink via `ln -sfn` (brief rule)
        subprocess.run(['ln', '-sfn', '-t', dst] + srcs[i:i + 500], check=True)
mirror(R, sb, keep=('rebuild', 'tools'))
mirror(R + '/rebuild', sb + '/rebuild', keep=('src', 'oracles', 'build_candidates.ps1'))
_NEEDCAT = bool(spec.get('rows'))   # WN2D r26 (disk): copy the 18 MB catalog script only when rows are added, else symlink
(shutil.copy if _NEEDCAT else (lambda a, b: subprocess.run(['ln', '-sfn', a, b], check=True)))(R + '/rebuild/build_candidates.ps1', sb + '/rebuild/build_candidates.ps1')
mirror(R + '/rebuild/src', sb + '/rebuild/src', keep=('compiled',))
mirror(R + '/tools', sb + '/tools', keep=('decomp_pipeline',))
mirror(R + '/tools/decomp_pipeline', sb + '/tools/decomp_pipeline', keep=('naming_status.py',))
_ns = open(R + '/tools/decomp_pipeline/naming_status.py', encoding='utf-8').read()
_old = 'def git(*a):\n    return subprocess.run(["git", "-C", ROOT] + list(a), capture_output=True, text=True, errors="replace").stdout'
assert _ns.count(_old) == 1, 'naming_status git() changed'
_ns = _ns.replace(_old, 'def git(*a):\n    return "nogit"   # C31L sandbox copy: never runs git (SUMMARY.md commit line only; --history is never passed)')
assert '"git", "-C"' not in _ns
_dold = 'with open(a.dump_rec, "w") as _f: _json.dump(rec, _f)'
assert _ns.count(_dold) == 1, 'naming_status dump-rec changed'
_ns = _ns.replace(_dold, 'with open(a.dump_rec, "w") as _f: _json.dump({_k: {_x: _v.get(_x) for _x in ("status", "n_spellings", "spellings", "self_leaf", "pdb_spelling")} for _k, _v in rec.items()}, _f)   # WN2D r26 (disk): slim record dump')
open(sb + '/tools/decomp_pipeline/naming_status.py', 'w', encoding='utf-8').write(_ns)
OR = ('reloc_bindings.tsv', 'self_symbols.tsv', 'auto-re-candidates.tsv', 'descriptive_names.tsv')
mirror(R + '/rebuild/oracles', sb + '/rebuild/oracles', keep=OR)
for f in OR:
    if not os.path.exists(R + '/rebuild/oracles/' + f): continue
    if f == 'auto-re-candidates.tsv' and not (spec.get('rows') or spec.get('catalog') or spec.get('relabel')):   # WN2D r26 (disk): untouched -> symlink
        subprocess.run(['ln', '-sfn', R + '/rebuild/oracles/' + f, sb + '/rebuild/oracles/' + f], check=True); continue
    shutil.copy(R + '/rebuild/oracles/' + f, sb + '/rebuild/oracles/' + f)
ent = ns.landed_rows()
files = {}                                   # rel path under src/compiled -> local file
for r in spec.get('rows', []):
    files[f"{r['addr'][:2]}/{r['addr'][2:4]}/{r['base']}.cpp"] = r['src']
for u in spec.get('units', []):
    files[ent[u['addr']]['Source']] = u['src']
tops = {}
for rel in files: tops.setdefault(rel.split('/')[0], {}).setdefault(rel.split('/')[1], []).append(rel)
mirror(R + '/rebuild/src/compiled', sb + '/rebuild/src/compiled', keep=tuple(tops))
for t, subs in tops.items():
    mirror(R + '/rebuild/src/compiled/' + t, sb + '/rebuild/src/compiled/' + t, keep=tuple(subs))
    for s, rels in subs.items():
        d = R + '/rebuild/src/compiled/' + t + '/' + s
        mirror(d, sb + '/rebuild/src/compiled/' + t + '/' + s, keep=tuple(os.path.basename(x) for x in rels)) if os.path.isdir(d) else os.makedirs(sb + '/rebuild/src/compiled/' + t + '/' + s, exist_ok=True)
        for x in rels: shutil.copy(files[x], sb + '/rebuild/src/compiled/' + x)
# catalog entries
entries = []
for r in spec.get('rows', []):
    if r['addr'] in ent: continue
    a = r['addr']
    entries.append("    [pscustomobject]@{\n"
                   f"        Address = '{a}'\n        Module = '{r['module']}'\n"
                   f"        Source = '{a[:2]}/{a[2:4]}/{r['base']}.cpp'\n        TestSource = '{a[:2]}/{a[2:4]}/{r['base']}_test.cpp'\n"
                   f"        PassPattern = '{r['pass']}'\n    }}")
if entries:
    p = sb + '/rebuild/build_candidates.ps1'; t = open(p, encoding='utf-8').read()
    open(p, 'w', encoding='utf-8').write(V.insert_catalog_entries(t, entries))
# catalog oracle lines (name + length only: the tracker reads the name; bytes are not needed and never copied)
co = sb + '/rebuild/oracles/auto-re-candidates.tsv'
have = set() if os.path.islink(co) else {l.split('\t')[0].lower() for l in open(co, encoding='utf-8', errors='replace').read().splitlines()[1:]}
assert spec.get('rows') or os.path.islink(co) or True
with (open(co, 'a', encoding='utf-8') if spec.get('rows') else open(os.devnull, 'w')) as f:   # WN2D r26: never open a symlinked repo catalog for writing
    for r in spec.get('rows', []):
        if r['addr'] not in have: f.write(f"{r['addr']}\t{r['catalog_name']}\t{r['length']}\t\n")
if spec.get('catalog'):   # HP14: CATALOG.tsv `auto-re-candidates name` lines applied before the compare (RHP7-7 / RHP8-7): [[addr, new name]]
    L = open(co, encoding='utf-8', errors='replace').read().split('\n'); cm = {a.lower(): n for a, n in spec['catalog']}; k = 0
    for i, l in enumerate(L):
        q = l.split('\t')
        if q and q[0].lower() in cm: q[1] = cm[q[0].lower()]; L[i] = '\t'.join(q); k += 1
    open(co, 'w', encoding='utf-8').write('\n'.join(L)); print('catalog names replaced', k)
# self symbols
ss = sb + '/rebuild/oracles/self_symbols.tsv'
with open(ss, 'a', encoding='utf-8') as f:
    for r in spec.get('rows', []):
        if r.get('self_symbol'): f.write(f"{r['addr']}\t{r['self_symbol']}\tRELOCATION_MATCH\t{r['self_symbol']}\n")
# units: drop table lines the unit no longer witnesses
tb = sb + '/rebuild/oracles/reloc_bindings.tsv'; removed = []
L = open(tb, encoding='utf-8').read().split('\n')
for u in spec.get('units', []):
    newsyms = {s for s, _ in u['relpairs_new']}
    keep = []
    for l in L:
        q = l.split('\t')
        if len(q) == 3 and q[2] == u['addr'] and q[0] not in newsyms: removed.append(l); continue
        keep.append(l)
    L = keep
open(tb, 'w', encoding='utf-8').write('\n'.join(L))
for r in spec.get('rows', []):
    RI.record_bindings(sb, r['addr'], [(s, int(t, 16)) for s, t in r['relpairs']])
for u in spec.get('units', []):
    RI.record_bindings(sb, u['addr'], [(s, int(t, 16)) for s, t in u['relpairs_new']])
# HP2: a unit whose self symbol changes gets its new self_symbols line (last line per address wins), and catalog relabels
with open(ss, 'a', encoding='utf-8') as f:
    for u in spec.get('units', []):
        if u.get('new_symbol') and u['new_symbol'] != u.get('head_symbol'): f.write(f"{u['addr']}\t{u['new_symbol']}\tRELOCATION_MATCH\t{u['new_symbol']}\n")
if spec.get('relabel'):
    rl = dict(spec['relabel']); Lc = open(co, encoding='utf-8', errors='replace').read().split('\n')
    for i, l in enumerate(Lc):
        q = l.split('\t')
        if len(q) > 2 and q[0].lower() in rl: q[1] = rl[q[0].lower()]; Lc[i] = '\t'.join(q)
    open(co, 'w', encoding='utf-8').write('\n'.join(Lc))
if spec.get('descriptive'):
    dp = sb + '/rebuild/oracles/descriptive_names.tsv'
    with open(dp, 'a', encoding='utf-8') as f:
        for a, s, b in spec['descriptive']: f.write(f"{a}\t{s}\t{b}\n")
if spec.get('descriptive_remove'):   # HP12: drop descriptive_names.tsv lines by address (a REMOVE line of a hand-back DESCRIPTIVE.tsv)
    dp = sb + '/rebuild/oracles/descriptive_names.tsv'; rm = set(a.lower() for a in spec['descriptive_remove'])
    Ld = open(dp, encoding='utf-8').read().split('\n'); keep = [l for l in Ld if l.split('\t')[0].lower() not in rm]
    print('descriptive removed', len(Ld) - len(keep)); open(dp, 'w', encoding='utf-8').write('\n'.join(keep))
if spec.get('table_add_file'):   # HP25 item 3: extra (symbol, target, witness) lines appended to the sandbox table, keyed (symbol, target) as apply_table
    tb = sb + '/rebuild/oracles/reloc_bindings.tsv'; T = open(tb, encoding='utf-8').read()
    have = set(tuple(l.split('\t')[:2]) for l in T.split('\n') if l.count('\t') >= 2); n_add = 0; extra = []
    for l in open(spec['table_add_file'], encoding='utf-8').read().split('\n')[1:]:
        q = l.split('\t')
        if len(q) < 3 or (q[0], q[1]) in have: continue
        have.add((q[0], q[1])); extra.append('\t'.join(q[:3])); n_add += 1
    open(tb, 'w', encoding='utf-8').write(T.rstrip('\n') + '\n' + '\n'.join(extra) + ('\n' if extra else ''))
    print('table_add lines', n_add)
open(sb + '/TABLE_REMOVED.tsv', 'w').write('\n'.join(removed) + '\n')
os.makedirs(sb + '/status', exist_ok=True)
r = subprocess.run([sys.executable, '-I', '-B', sb + '/tools/decomp_pipeline/naming_status.py', '--out', sb + '/status', '--dump-rec', sb + '/status/rec.json'],
                   capture_output=True, text=True, cwd=sb)
print(r.stdout[-800:], r.stderr[-800:])
print('rows', len(spec.get('rows', [])), 'units', len(spec.get('units', [])), 'table lines removed', len(removed))
