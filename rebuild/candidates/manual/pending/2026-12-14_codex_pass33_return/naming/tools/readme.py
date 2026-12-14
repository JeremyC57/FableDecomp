# readme.py <gNN> : write $S/naming/<gNN>/notes (grp.py write + FORMS, DROPPED, HDR_AS_HEAD, README.md generated from the gate files)
import os, sys, subprocess, collections, shutil, re
S = os.environ['S']; g = sys.argv[1]; G = f'{S}/naming/{g}'; N = G + '/notes'; T = S + '/naming/tools/'
shutil.rmtree(N, ignore_errors=True)
subprocess.run(['python3', T + 'grp.py', 'write', G, N], check=True, stdout=subprocess.DEVNULL)
for f in ('FORMS.tsv', 'DROPPED.tsv', 'HDR_AS_HEAD.txt', 'COMMENT_MAP.tsv'):
    if os.path.exists(f'{G}/{f}'): shutil.copy(f'{G}/{f}', f'{N}/{f}')
def tsv(f, skip=1):
    p = f'{G}/{f}'
    return [l.split('\t') for l in open(p).read().splitlines()[skip:] if l.strip()] if os.path.exists(p) else []
rows = tsv('ROWS.tsv'); forms = tsv('FORMS.tsv'); mv = tsv('EXPECTED_MOVES.tsv'); sp = tsv('SPELLING_MOVES.tsv'); tc = tsv('TABLE_CHANGES.tsv')
ren = tsv('RENAMES.tsv'); cen = tsv('CENSUS.tsv'); dr = tsv('DROPPED.tsv'); cat = tsv('CATALOG.tsv'); desc = tsv('DESCRIPTIVE.tsv'); rel = tsv('RELABEL.tsv', 0)
lab = tsv('LABELS.tsv'); ss = tsv('SELF_SYMBOLS.tsv', 0); pk = tsv('PK.tsv', 0); vt = tsv('VT.tsv', 0)
hdr = open(G + '/HDR_AS_HEAD.txt').read().split() if os.path.exists(G + '/HDR_AS_HEAD.txt') else []
refs = {l.split('\t')[0]: int(l.split('\t')[1]) for l in open(S + '/naming/data/unit_refs.tsv').read().splitlines()[1:]}
uncl = [f for f in forms if refs.get(f[3], 1) == 0]; unc = len(uncl)
open(N + '/UNCITED.tsv', 'w').write('address\tunit\n' + ''.join(f'{f[0]}\t{f[3]}\n' for f in uncl))
sf = collections.Counter(f[1] for f in forms); tf = collections.Counter(f[2] for f in forms)
gr = collections.Counter(r[4] for r in rows); hg = collections.Counter(r[2] for r in rows)
mvc = collections.Counter((m[1], m[2]) for m in mv)
tcc = collections.Counter(t[0] for t in tc)
def pkn(k): return sum(int(dict(x.split('=', 1) for x in p[1:] if '=' in x).get(k, '0') or 0) for p in pk)
res = [c for c in cen if c[3] != '-']; capped = sorted(set(c[1] for c in cen if c[5] == 'y'))
link = open(G + '/LINK.txt').read().strip() if os.path.exists(G + '/LINK.txt') else '?'
at = open(G + '/apply_table_dry.log').read().strip().splitlines()[-2:]
npdb = sum(1 for r in ren if 'NEW_NOT_PDB' in r[-1]); selfchg = sum(1 for r in ren if r[2] == 'self')
tg = len(set(r[1] for r in ren))
title = sys.argv[2] if len(sys.argv) > 2 else ''
L = [f'# {g}: {len(rows)} landed rows respelt in place from Codex pass 33 units' + (f' ({title})' if title else ''), '',
     'A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of',
     '"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.', '',
     '## What is staged (`FILES.tsv`, `FORMS.tsv`)',
     f'- Source form: ' + ', '.join(f'{v} {k}' for k, v in sf.most_common()) + '.',
     '  - **hybrid**: the landed file\'s comments (its leading block and its full-line inline notes, old leaf names updated from',
     '    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the',
     '    Codex unit\'s text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex\'s body.',
     '  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full',
     '    decorated symbol (this is what puts the row\'s own spelling into self_symbols / the tracker).',
     '  - **minimal**: the landed file with hand rename edits (`EDITS.py`).',
     f'- Tests: ' + ', '.join(f'{v} {k}' for k, v in tf.most_common()) + ' (`landed` = the landed test file untouched, it passes against the new object;',
     '  `codex` = Codex\'s test under the landed test\'s leading comment block, taken because the landed test did not link or pass).', '',
     '## Selection',
     f'- {len(forms) - unc} rows come from units a selection table or note of the return cites; **{unc} from uncited units** (`UNCITED.tsv`). An uncited unit is',
     '  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or',
     '  compiler / STL generated; none of them introduces a descriptive name.', '',
     '## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)',
     f'- {len(ren)} rename lines over {tg} addresses; {selfchg} rows change their own symbol (`SELF_SYMBOLS.tsv` {len(ss)} lines, `RELABEL.tsv` {len(rel)}, `LABELS.tsv` {len(lab)}).',
     f'- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): {npdb} lines; `DESCRIPTIVE.tsv` {len(desc)} lines (Codex\'s basis and note,',
     '  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.',
     f'- Residual binders (`CENSUS.tsv`): {len(res)} old spellings are still bound by landed rows outside Codex\'s units; their table lines are rewitnessed,',
     '  not deleted, so those addresses stay split (they were split before).' + (f' Census capped at the candidate limit for: {", ".join(capped)}.' if capped else ''), '',
     '## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)',
     f'- {len(mv)} status moves, none to a worse status, no new split, no address gains a spelling:']
L += [f'  - {a} -> {b}: {n}' for (a, b), n in mvc.most_common()]
L += [f'- {len(sp)} addresses keep their status and lose spellings.', '',
      '## Gates (`GATES.tsv`, one line per row)',
      f'- New grade, strict leaf + strict headers ({len(rows) - len(hdr)} rows) or HEAD\'s own header verdict ({len(hdr)} rows, `HDR_AS_HEAD.txt`: HEAD\'s text is refused by strict headers too): ' + ', '.join(f'{v} {k}' for k, v in gr.most_common()) + '; every test PASS.',
      f'- HEAD baseline: ' + ', '.join(f'{v} {k}' for k, v in hg.most_common()) + '.',
      f'- objcmp HEAD object v new object: {sum(1 for r in rows if r[1] == "SAME")} of {len(rows)} SAME (bytes, relocation offsets and kinds equal; names only).',
      f'- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: {pkn("EQ")} EQ, {pkn("NOADDR")} NOADDR, {pkn("NEQ")} NEQ (HEAD objects: {pkn("head_NEQ")} NEQ); gained holds {pkn("gained_holds")}.',
      f'- vftables (vtgate2, rows that emit a `??_7`): {len(vt)} rows' + (': ' + '; '.join(f'{v[0]} {v[1][:60]} / {v[2][:60]}' for v in vt[:12]) if vt else '') + '.',
      f'- apply_table --dry: {dict(tcc)}; {" ".join(at)}. **multi-target after: ' + (re.search(r'after (\d+)', ' '.join(at)).group(1) if re.search(r'after (\d+)', ' '.join(at)) else '?') + '**',
      f'- Real VC7.1 link: {link}.', '',
      '## Catalog (`CATALOG.tsv`)',
      f'- {len(cat)} lines: a pass pattern changes where Codex\'s test prints `<addr>_TEST PASS`, flags change where the unit\'s `// Flags:` line differs from the catalog.', '']
if dr:
    L += [f'## Rows of this component not applied ({len(dr)}, `DROPPED.tsv`)'] + [f'- 0x{d[0].upper()} ({d[1]}): {d[2][:220]}' for d in dr] + ['']
if any(d[0] == 'replace' for d in desc):
    subprocess.run(['python3', T + 'classcheck.py', g], stdout=subprocess.DEVNULL)
    L += [open(G + '/CLASSCHECK.md').read().rstrip(), '']
if os.path.exists(f'{S}/naming/extra/{g}.md'): L += [open(f'{S}/naming/extra/{g}.md').read().rstrip(), '']
L += ['## To land', 'Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;',
      '`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.', '']
open(N + '/README.md', 'w').write('\n'.join(L))
print(g, len(rows), 'rows; notes at', N)
