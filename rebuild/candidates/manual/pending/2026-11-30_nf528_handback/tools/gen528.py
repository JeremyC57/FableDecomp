#!/usr/bin/env python3
"""gen528.py <outdir> [addr...]: NF528 item 2 (from NF526 gen526.py; adds the `copy` harness, ruling NF526-1). One row source per HP30 "yes" deleting-destructor pair: the header class under the screen's
config, then an anonymous-namespace emission harness (HP29's 0x004A9710 form: `delete new T` when the class has an implicit or inline
accessible constructor; otherwise a qualified non-virtual `p->T::~T()`, whose implicit body stores the vfptr and so needs the vftable).
Reads the repo and HP30's screen; writes only <outdir> (+ <outdir>/META.tsv). Run with python3 -I -B."""
import sys, os, re, glob
R = '/home/user/FableDecomp'
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
DECL = os.environ.get('GEN_DECLARED', 'yes')   # 'yes' (item 2) or 'opt-in' (item 3)
out = sys.argv[1]; only = set(a.lower() for a in sys.argv[2:])
os.makedirs(out, exist_ok=True)
HARNESS = {}   # addr -> 'new' | 'dtor' | 'new:<args>' overrides
for l in open(f'{S}/w22/agentNF528/work/harness.tsv') if os.path.exists(f'{S}/w22/agentNF528/work/harness.tsv') else []:
    q = l.rstrip('\n').split('\t')
    if len(q) >= 2: HARNESS[q[0]] = q[1]
sets = {}
for f, tag in (('egor_pdb_names', 'Ego_r.pdb'), ('fablewin_pdb_names', 'FableWin.pdb'), ('egod_carved_names', 'Ego_d carved names')):
    s = set()
    for l in open(f'{R}/ghidra_out/{f}.tsv', encoding='utf-8', errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'): s.add(x)
    sets[tag] = s
vt = {}
for l in open(f'{R}/rebuild/manifest/rtti-vtables-full.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 5 and q[2] == '0': vt[q[3]] = (q[1], q[5])
size = {}
for l in open(f'{R}/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace'):
    q = l.split('\t')
    if len(q) > 2: size[q[0]] = q[2]
selfs = {}
for l in open(f'{R}/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: selfs[q[0]] = q[1]
meta = open(f'{out}/META.tsv', 'a')
for l in open(f'{S}/r29/HEADER_LANE_SCREEN_hp30.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) < 8 or q[3] != DECL or q[2] == 'CIntelligentPointer.h' or not q[0].startswith('??_E'): continue
    sym, t, hdr, ev = q[0], q[1], q[2], q[5]
    if only and t not in only: continue
    m = re.match(r'^\?\?_E(.+?)@@UAEPAXI@Z$', sym); assert m, sym
    parts = m.group(1).split('@'); cls = parts[0]; ns = parts[1:][::-1]
    qual = '::'.join(ns + [cls])
    g = '??_G' + sym[4:]
    gs = [k for k, v in sets.items() if g in v]; es = [k for k, v in sets.items() if sym in v]
    d1 = '??1' + sym[4:].replace('UAEPAXI@Z', 'UAE@XZ'); ds = [k for k, v in sets.items() if d1 in v]
    mm = re.match(r'macros (\S+) \(header #error prerequisites only\)(?: after (.+?))?: object', ev)
    if mm:
        macros = [] if mm.group(1) == 'none' else mm.group(1).split('+')
        pre = re.findall(r'"([^"]+)"', mm.group(2) or '')
    else:
        mm = re.match(r'with (\S+) \(opt-in (\S+)\)(?: after (.+?))?: object', ev); assert mm, ev
        macros = mm.group(1).split('+'); pre = re.findall(r'"([^"]+)"', mm.group(3) or '')
    src = glob.glob(f'{R}/rebuild/src/compiled/*/*/*_{t}.cpp')[0]
    head = open(src, encoding='utf-8', errors='replace').read()
    opt = re.search(r'#pragma\s+optimize\(\s*"s"\s*,\s*on\s*\)', head) is not None
    htext = open(f'{R}/rebuild/include/engine/{hdr}', encoding='utf-8', errors='replace').read()
    # constructors of the class in its header
    ctors = re.findall(r'^\s*(?:explicit\s+)?' + cls + r'\s*\(([^)]*)\)\s*([^;\n]*)', htext, re.M)
    hk = HARNESS.get(t)
    if hk is None:
        if not ctors: hk = 'new'
        else:
            inl = [c for c in ctors if '{' in c[1] or c[1].strip().startswith(':') or c[1].strip() == '']
            inl = [c for c in inl if not c[1].strip() == '' or '{' in c[1]]
            hk = 'new' if any(c[0].strip() in ('', 'void') for c in inl) else 'dtor'
            if hk == 'dtor' and any('{' in c[1] or ':' in c[1] for c in ctors):
                c = [c for c in ctors if '{' in c[1] or ':' in c[1]][0]
                if c[0].strip() == 'bool accepted': hk = 'new:false'
    v, td = vt.get(t, ('?', '?'))
    L = []
    L.append(f"// {qual}::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit")
    L.append(f"//   ~{cls}, then operator delete when bit 0 of the flags is set; returns this")
    L.append(f"// Leaf: {g}")
    L.append(f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{t.upper()}, {size.get(t, '?')} bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x{v.upper()}, whose RTTI type")
    L.append(f"//   descriptor is {td} (rtti-vtables-full.tsv; its only slot).")
    nm = (' + '.join(gs) + ' ' + g) if gs else ('(no PDB set holds ' + g + ')')
    L.append(f"// Name (NF528, 2026-11-30, HP30 header_lane screen \"{DECL}\"): {nm}; {' + '.join(es) or 'no PDB set'} {sym}, the vftable slot spelling.")
    L.append(f"//   Was {selfs.get(t, '(no self line)')} on {'the shared header' if 'engine/' + hdr in head else 'a row-local model'}; now the member VC7.1 emits for the shared")
    if DECL == 'yes':
        L.append(f"//   header class (engine/{hdr}; no header declaration needed: the destructor is implicit and virtual through the base).")
    else:
        L.append(f"//   header class (engine/{hdr} under the existing opt-in(s) {'+'.join(macros)}, defined row-side (R522-1; HP30 header_lane screen \"opt-in\")).")
    for x in macros: L.append(f"#define {x}")
    for x in pre: L.append(f'#include "{x}"')
    L.append(f'#include "engine/{hdr}"')
    if opt: L.append('#pragma optimize("s", on)   // size-optimised TU, as the landed row had it')
    L.append("namespace {")
    L.append("// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).")
    L.append("// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.")
    fn = f"Emit{cls}DeletingDestructor"
    if hk == 'copy':
        L.append(f"void {fn}(const {qual}* p)"); L.append("{"); L.append(f"    delete new {qual}(*p);   // implicit copy constructor (ruling NF526-1)"); L.append("}")
    elif hk.startswith('new'):
        args = hk[4:] if ':' in hk else ''
        L.append(f"void {fn}()"); L.append("{"); L.append(f"    delete new {qual}({args});" if args else f"    delete new {qual};"); L.append("}")
    else:
        L.append(f"void {fn}({qual}* p)"); L.append("{"); L.append(f"    p->{qual}::~{cls}();"); L.append("}")
    L.append("}")
    open(f'{out}/{t}.cpp', 'w').write('\n'.join(L) + '\n')
    meta.write('\t'.join([t, sym, g, '+'.join(gs) or '-', '+'.join(es) or '-', d1, '+'.join(ds) or '-', hk, 'opt' if opt else '-', src, selfs.get(t, '-')]) + '\n')
