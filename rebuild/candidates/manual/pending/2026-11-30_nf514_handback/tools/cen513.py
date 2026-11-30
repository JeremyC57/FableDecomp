#!/usr/bin/env python3
"""cen513.py <objdir> <rec.json> <addrs.txt> <out.tsv>: NF514 item 1 symbol census of compiled HEAD objects (objdir/<a>.obj, or the vland
wd tree). Per object: every `??_7` / `??0` / `??1` / `??_G` / `??_E` symbol, defined (section kind: pickany / strong / static) or UND, under
any class spelling, and, where the row's leaf relocates to it, the retail target reloc_identity.check maps it to (leaf from the row's
`// Leaf:` line, else the rec dump's self_leaf; never self_symbols.tsv). Columns: address leaf_src leaf def/und kind symbol retail_target.
Run with python3 -I -B. Reads Fable.exe; imports pk_all / verify_and_land / reloc_identity read-only."""
import os, sys, re, json, glob, contextlib, io
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'hp18tools'))
import pk_all as K
V, R = K.V, K.R
ROOT = K.ROOT
objdir, recp, addrs, outp = sys.argv[1:5]
rec = json.load(open(recp))
txt = open(ROOT + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
src = {m.group(1): m.group(2) for m in re.finditer(r"Address = '([0-9a-f]{8})'\s*\n\s*Module = '[^']*'\s*\n\s*Source = '([^']*)'", txt)}
PAT = re.compile(r'^\?\?(_7|0|1|_G|_E)')
def leaf_of(a):
    p = ROOT + '/rebuild/src/compiled/' + src[a]
    for l in open(p, encoding='utf-8', errors='replace'):
        if l.startswith('// Leaf:'):
            s = l[len('// Leaf:'):].strip().split()[0]
            if s.startswith('?'): return s, 'leaf_line'
    return rec.get(a, {}).get('self_leaf', ''), 'rec'
def find_obj(a):
    for p in (f'{objdir}/{a}.obj', f'{objdir}/{a[0:2]}/{a[2:4]}/{a}/{a}.obj'):
        if os.path.exists(p): return p
    g = glob.glob(f'{objdir}/**/{a}.obj', recursive=True)
    return g[0] if g else None
out = open(outp, 'w')
out.write('address\tleaf_src\tleaf\tdef\tkind\tsymbol\tretail_target\n')
for a in open(addrs).read().split():
    o = find_obj(a)
    leaf, ls = leaf_of(a)
    if not o: out.write(f'{a}\t{ls}\t{leaf}\tNO_OBJ\t-\t-\t-\n'); continue
    syms, secs, raw, relocs = K.coff(o)
    fns = K.functions(syms, secs)
    tmap = {}
    try:
        with contextlib.redirect_stderr(io.StringIO()):
            built, _, lsym = V.obj_text(o, leaf or None)
        n = K.tables()[2].get(a)
        if n:
            retail = K.rd(int(a, 16), n)
            hard, warn, pairs = R.check(ROOT, V.OBJDUMP, o, lsym, a, retail, built=built)
            for off, k, s, t in pairs: tmap.setdefault(s, set()).add(f'{t:08x}' if isinstance(t, int) else str(t))
    except Exception as ex:
        lsym = f'ERR:{type(ex).__name__}'
    by = {}
    for e in syms.values():
        if not PAT.match(e['name']): continue
        if e['sec'] > 0: by[e['name']] = ('def', K.kind_of(secs, e['sec'], e['cls']))
        else: by.setdefault(e['name'], ('und', '-'))
    if not by: out.write(f'{a}\t{ls}\t{leaf}\tNONE\t-\t-\t-\n')
    for name in sorted(by):
        d, kind = by[name]
        out.write(f'{a}\t{ls}\t{leaf}\t{d}\t{kind}\t{name}\t{",".join(sorted(tmap.get(name, ()))) or "-"}\n')
out.close()
