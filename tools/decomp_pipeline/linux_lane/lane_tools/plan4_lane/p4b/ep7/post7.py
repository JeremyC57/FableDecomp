#!/usr/bin/env python3
# post7.py KIT : EP7 after ep_build7 (run from a clean worktree root at the tip, lane env). Per pair: compile the staged thin thunk (cc.py)
# and read the data symbol its _$E2 relocates to (its own ?A0x hash) -> TABLE_CHANGES add at the datum, witnessed by the thunk (SClockTurnAnim:
# a replace of the thunk's older anonymous variant); the datum's descriptive_names line -> DESCRIPTIVE.tsv delete; EINIT_ANCHORS.tsv = the
# generator's lines (einit_proc/lines.py at the tip). The tree is restored after.
import os, sys, subprocess, shutil, csv
S = os.environ['S']; KIT = sys.argv[1]; KD = f'{S}/p4b/kits/{KIT}'
sys.path.insert(0, 'tools/decomp_pipeline'); sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); sys.dont_write_bytecode = True
import naming_status as NS, pk_all as PK
pairs = [l.split('\t') for l in open(f'{KD}/logs/pairs.tsv').read().splitlines()[1:] if l.strip()]
files = [l.split('\t') for l in open(f'{KD}/FILES.tsv').read().splitlines()[1:]]
keep = {}
for f in files:
    keep[f[0]] = open(f[0], 'rb').read(); shutil.copy(f'{KD}/stage/{f[0]}', f[0])
ent = NS.landed_rows()
tab = [l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]]
de = {l.split('\t')[0].strip().lower().replace('0x', '').zfill(8): l.split('\t') for l in open('rebuild/oracles/descriptive_names.tsv', encoding='utf-8').read().splitlines()[1:] if l.strip()}
adds, dels, log = [], [], []
try:
    for d, ini, thk, dsym, dtor, nm, X in pairs:
        o = f'{S}/p4b/ep7/thin/{thk}.obj'; os.makedirs(os.path.dirname(o), exist_ok=True)
        r = subprocess.run([sys.executable, '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', 'rebuild/src/compiled/' + ent[thk]['Source'], o], capture_output=True, text=True)
        assert r.returncode == 0, (thk, r.stdout[-500:])
        syms, secs, raw, relocs = PK.coff(o); fns = PK.functions(syms, secs); sec, a0, a1, cls = fns['_$E2']
        ds = sorted({n for off, n, ty in relocs(sec) if a0 <= off < a1 and NS._DATA_SYM.match(n)})
        assert len(ds) == 1 and NS.anon_strip(ds[0]) == NS.anon_strip(dsym), (thk, ds)
        old = [q for q in tab if len(q) > 2 and q[2] == thk and q[1] == d and NS.anon_strip(q[0]) == NS.anon_strip(dsym)]
        if old:
            adds.append(('replace', f'{old[0][0]} -> {ds[0]}', d, thk, f'{KIT}: the thin row 0x{thk.upper()} binds the static under its own TU hash (was the stand-in thunk\'s anonymous variant)'))
        else:
            adds.append(('add', ds[0], d, thk, f'{KIT}: the thin row 0x{thk.upper()} (Option S on 0x{ini.upper()}) binds the static {X} under its own TU hash (measured from its object); the hash follows the build path'))
        if d in de:
            q = de[d]
            dels.append(('delete', d, q[1], '-', f'was:{q[1]} {KIT}: retired; the name is proven by both PDBs (R10: `anonymous namespace\'::`dynamic initializer for \'{X}\'\' in one object of each PDB list, placed by order with the row\'s own name withheld; einit_anchors P line, agree_proc)'))
        log.append(f'{thk}\t{d}\t{ds[0]}\t{"replace" if old else "add"}\t{"descriptive retired" if d in de else "no descriptive line"}')
finally:
    for p, b in keep.items(): open(p, 'wb').write(b)
with open(f'{KD}/TABLE_CHANGES.tsv', 'a') as f:
    for a in adds: f.write('\t'.join(a) + '\n')
open(f'{KD}/DESCRIPTIVE.tsv', 'w').write('action\taddress\tsymbol\tbasis\tnote\n' + ''.join('\t'.join(x) + '\n' for x in dels))
shutil.copy(f'{S}/p4b/ep7/gen/EINIT_ANCHORS.tsv', f'{KD}/EINIT_ANCHORS.tsv')
open(f'{KD}/logs/post7.tsv', 'w').write('thunk\tdatum\tthin_datum_symbol\ttable\tdescriptive\n' + '\n'.join(log) + '\n')
print('table adds/replaces', len(adds), 'descriptive deletes', len(dels)); print(*log, sep='\n')
