#!/usr/bin/env python3
"""gen_cscriptthing.py <addrs.txt> <outdir>: HP5 item 3 pilot (CScriptThing, package 3 self_madeup). For each address, the
engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT) slot declaration carrying that address, the landed row's forwarding shape checked
(the stand-in P* at +4, null -> 0, else the slot-N virtual of the pointee), and a new row on the real class: the NF320 form of
0x004AAF40 (CCountedPointer + NScript header; `imp = PImp.Data; if null return 0; return imp->Same(args)`). Prints one line per row
(address, slot, header slot from the HEAD body, verdict). Run from the repo root with python3 -I -B."""
import sys, re, csv, os
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
addrs = open(argv[0]).read().split(); out = argv[1]; ent = ns.landed_rows()
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
hdr = open('rebuild/include/engine/CScriptThing.h').read().split('#else // flattened')[0]
decl = {}
for m in re.finditer(r'^\s*(?:protected:\s*)?virtual\s+(.+?)\s+(\w+)\((.*?)\)\s*(const)?\s*;\s*(?:public:)?\s*//\s*(\d+)\s+0x([0-9A-F]{8})', hdr, re.M):
    decl[m.group(6).lower()] = dict(ret=m.group(1), name=m.group(2), params=m.group(3), const=bool(m.group(4)), slot=int(m.group(5)))
def pnames(params):
    ps = [p.strip() for p in params.split(',') if p.strip() and p.strip() != 'void']
    return [(p, f'arg{i}') for i, p in enumerate(ps)]
for a in addrs:
    d = decl.get(a); e = ent.get(a)
    if not d or not e: print(a, 'NO_DECL' if not d else 'NOT_LANDED'); continue
    src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read()
    m = re.search(r'struct P \{(.*?)virtual \w+ tgt\(', src, re.S)
    if m: hslot = len(re.findall(r'virtual', m.group(1)))
    else:
        m2 = re.search(r'v\[0x([0-9a-f]+)/4\]', src); hslot = int(m2.group(1), 16) // 4 if m2 else None
    shape = bool(re.search(r'P\* p=this->f4; if\(!p\) return 0; return p->', src))
    ok = shape and hslot == d['slot']
    leaf = scr[a]['target_symbol'] if a in scr else '?'
    print(a, d['slot'], hslot, 'OK' if ok else 'SHAPE_MISMATCH', d['name'], leaf)
    if not ok: continue
    ps = pnames(d['params']); sig = ', '.join(f'{t} {n}' if not t.endswith('&') else f'{t} {n}' for t, n in ps)
    args = ', '.join(n for _, n in ps); cst = ' const' if d['const'] else ''
    zero = 'false' if d['ret'] == 'bool' else '0'
    old = scr[a]['self_spelling'] if a in scr else '?'
    imp = 'const CScriptThing*' if d['const'] else 'CScriptThing*'
    body = f'''// CScriptThing::{d['name']} -- forwards to the implementation object through the private PImp (null -> {zero})
// Leaf: {leaf}
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot {d['slot']}, `// {d['slot']} 0x{a.upper()}`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was {old} (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-{d['slot']} virtual). Leaf raw-equal HEAD v new.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

{d['ret']} CScriptThing::{d['name']}({sig}){cst}
{{
    {imp} imp = PImp.Data;
    if (imp == 0)
        return {zero};
    return imp->{d['name']}({args});
}}
'''
    open(f'{out}/{a}.cpp', 'w').write(body)
