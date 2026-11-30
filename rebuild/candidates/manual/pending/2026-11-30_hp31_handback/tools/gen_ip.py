#!/usr/bin/env python3
"""gen_ip.py <pairs.tsv> <outdir>: HP29 item 1 (CIntelligentPointer): one row source per pair (slot symbol, target, witness), the 0x004A9710
form (anonymous-namespace emission harness on engine/CIntelligentPointer.h, retail branch). Reads the repo (catalog source, PDB name sets,
rtti-vtables-full, auto-re-candidates size); writes only <outdir>. Run with python3 -I -B from anywhere."""
import sys, os, re, glob
R = '/home/user/FableDecomp'
pairs, out = sys.argv[1], sys.argv[2]
sets = {}
for f, tag in (('egor_pdb_names', 'Ego_r.pdb'), ('fablewin_pdb_names', 'FableWin.pdb'), ('egod_carved_names', 'Ego_d carved names')):
    sets[tag] = open(f'{R}/ghidra_out/{f}.tsv', encoding='utf-8', errors='replace').read()
vt = {}
for l in open(f'{R}/rebuild/manifest/rtti-vtables-full.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 5: vt[q[3]] = (q[1], q[5])
size = {}
for l in open(f'{R}/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace'):
    q = l.split('\t')
    if len(q) > 2: size[q[0]] = q[2]
def tparse(sym):
    # ??_E?$CIntelligentPointer@<targ>@@UAEPAXI@Z ; <targ> = V<name>@<ns>@@ or $$CBV<name>@@
    m = re.match(r'^\?\?_E\?\$CIntelligentPointer@(\$\$CB)?V(.+?)@@@@UAEPAXI@Z$', sym); assert m, sym
    const = bool(m.group(1)); parts = m.group(2).split('@'); name = parts[0]; ns = parts[1:][::-1]
    return const, name, ns
for l in open(pairs):
    s, t, w = l.rstrip('\n').split('\t')
    g = '??_G' + s[4:]
    gs = [k for k, v in sets.items() if g in v]; es = [k for k, v in sets.items() if s in v]
    const, name, ns = tparse(s)
    qual = '::'.join(ns + [name]); targ = ('const ' if const else '') + qual
    fwd = 'class %s;' % name
    for n in reversed(ns): fwd = 'namespace %s { %s }' % (n, fwd)
    head = open(glob.glob(f'{R}/rebuild/src/compiled/*/*/*_{t}.cpp')[0]).read()
    m = re.search(r'^void\* __fastcall (\w+)\(', head, re.M); old = m.group(1)
    oldsym = '?%s@@YIPAXPAXHI@Z' % old if 'void* pointer' in head else '?%s@@YIPAXPAUCIntelligentPointer@@HI@Z' % old
    opt = 'optimize("s"' in head
    v, td = vt[t]
    L = []
    L.append(f"// CIntelligentPointer<{targ}>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit")
    L.append(f"//   ~CIntelligentPointer<{targ}> expanded (a direct call to the out-of-line ~CBaseIntelligentPointer, no vptr store), then operator delete")
    L.append("//   when bit 0 of the flags is set; returns this")
    L.append(f"// Leaf: {g}")
    L.append(f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{t.upper()}, {size.get(t, '?')} bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x{v.upper()}, whose RTTI type")
    L.append(f"//   descriptor is {td} (rtti-vtables-full.tsv; its only slot).")
    L.append("// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (Ego_r.pdb / FableWin.pdb ??1CBaseIntelligentPointer@@UAE@XZ),")
    L.append("//   operator delete 0x00BFE9BC.")
    L.append(f"// Name (HP29, 2026-11-30, SLOT_PDB_CLASSES header_lane): {' + '.join(gs)} {g} (one PDB set: used as proven); {' + '.join(es)}")
    L.append(f"//   {s}, the vftable slot spelling (witness 0x{w.upper()}). Was the free __fastcall stand-in {oldsym}")
    L.append("//   on " + ("the shared header" if 'engine/CIntelligentPointer.h' in head else "a row-local model") + "; now the member VC7.1 emits for the shared header class (no header declaration needed: the")
    L.append("//   template's destructor is implicit and virtual through CBaseIntelligentPointer), the 0x004A9710 / 0x0065E3A3 form.")
    L.append("#define FABLE_RETAIL_CINTELLIGENTPOINTER")
    L.append('#include "engine/CIntelligentPointer.h"')
    if opt: L.append('#pragma optimize("s", on)   // size-optimised TU (the delete argument is cleaned with `pop ecx`), as the landed row had it')
    L.append(fwd)
    L.append("namespace {")
    L.append("// Fidelity: scaffolding, not retail: constructing one makes VC7.1 emit this instantiation's vftable and its scalar deleting destructor (the")
    L.append("// row's leaf). Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.")
    L.append("void EmitIntelligentPointerDeletingDestructor()")
    L.append("{")
    L.append(f"    delete new CIntelligentPointer<{targ}>;")
    L.append("}")
    L.append("}")
    open(f'{out}/{t}.cpp', 'w').write('\n'.join(L) + '\n')
    print(t, g, gs, es, old, opt)
