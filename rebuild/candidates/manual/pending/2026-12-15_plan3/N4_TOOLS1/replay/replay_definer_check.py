#!/usr/bin/env python3
"""replay_definer_check.py OUT KIT_DIR... : (N4_TOOLS1 replay) run the patched respell_batch.definer_check on each committed kit's TABLE_CHANGES
deletes, in the current worktree (cwd, patches applied). A delete the kit already landed is no longer in reloc_bindings.tsv, so its line is put
back for the run (definer_check then removes it again, as at build time) and the table is restored byte for byte afterwards. Kit rows = the
kit's OWNERS.tsv addresses. Prints per kit: deletes, kept (a landed row outside the kit still defines / references the spelling), and the
kept lines; writes OUT/<kit>/DEFINER_KEPT.tsv."""
import sys, os, csv, importlib.util, io, contextlib
out = sys.argv[1]; kits = sys.argv[2:]
sp = importlib.util.spec_from_file_location('rb', 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py')
rb = importlib.util.module_from_spec(sp); sp.loader.exec_module(rb)
P = 'rebuild/oracles/reloc_bindings.tsv'; orig = open(P, 'rb').read()
for k in kits:
    name = os.path.basename(k.rstrip('/')); o = os.path.join(out, name); os.makedirs(os.path.join(o, '_work'), exist_ok=True)
    tch = []
    for r in csv.reader(open(os.path.join(k, 'TABLE_CHANGES.tsv'), encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r and r[0] in ('delete', 'add', 'rewitness', 'replace') and len(r) >= 4: tch.append(tuple((r + [''])[:5]))
    dels = [c for c in tch if c[0] == 'delete']
    ok = set()
    if os.path.exists(os.path.join(k, 'OWNERS.tsv')):
        ok = {l.split('\t')[0].lower() for l in open(os.path.join(k, 'OWNERS.tsv')).read().splitlines()[1:] if l.strip()}
    have = {tuple(l.split('\t')[:2]) for l in orig.decode('utf-8', 'replace').splitlines()[1:]}
    back = [f'{c[1]}\t{c[2].lower()}\t{c[3].lower()}' for c in dels if (c[1], c[2].lower()) not in have]
    try:
        if back: open(P, 'wb').write(orig.rstrip(b'\n') + b'\n' + ('\n'.join(back) + '\n').encode())
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf): new = rb.definer_check(tch, ok, o)
    finally:
        open(P, 'wb').write(orig)
    kept = [c for c in dels if c not in new]
    print(f'{name}\tdeletes {len(dels)} (re-added for the run: {len(back)})\towners {len(ok)}\tkept {len(kept)}')
    for c in kept: print(f'  kept\t{c[1]}\t{c[2]}\twitness {c[3]}\t-> ' + '; '.join(f'{x[0]} {x[3]}' for x in new if x[1] == c[1] and x[2] == c[2]))
