#!/usr/bin/env python3
"""gen_cst_pickany.py <outdir> <addr...>: RHP5-9 / RHP6-1 self rows for the held CScriptThing slots, in the form HP6 landed for
0x004AABD0 (the NF326 CScriptThing pick-any form of 0x004AA8D0): an `inline` definition of the slot on the real class of
engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT), forwarding through the private PImp (null -> false), and an anonymous-namespace
scaffolding helper that makes the TU emit it as a pick-any COMDAT. The signature comes from the header's own slot declaration
(`// <slot> 0x<ADDR>`); the old self from rebuild/oracles/self_symbols.tsv (last line per address). Run from the repo root."""
import sys, re, os
out = sys.argv[1]; addrs = sys.argv[2:]; os.makedirs(out, exist_ok=True)
hdr = open('rebuild/include/engine/CScriptThing.h').read().split('#else // flattened')[0]
ss = {}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: ss[q[0].lower()] = q[1]
def mangle_params(ps):
    m = {'const CCharString&': 'ABVCCharString@@', 'CCharString&': 'AAVCCharString@@', 'float&': 'AAM'}
    return ''.join(m[p] for p in ps)
for a in addrs:
    m = re.search(r'^\s*virtual\s+bool\s+(\w+)\((.*?)\)\s*const\s*;\s*//\s*(\d+)\s+0x' + a.upper() + r'\b', hdr, re.M)
    name, params, slot = m.group(1), [p.strip() for p in m.group(2).split(',') if p.strip()], int(m.group(3))
    sym = f'?{name}@CScriptThing@@UBE_N{mangle_params(params)}@Z'
    sig = ', '.join(f'{p} arg{i}' for i, p in enumerate(params)); args = ', '.join(f'arg{i}' for i in range(len(params)))
    hs = ', '.join(f'{"const CScriptThing&" if False else p} {n}' for p, n in zip(params, ['who', 'value'][:len(params)]))
    body = f'''// CScriptThing::{name} -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: {sym}
// Header port (HP7, 2026-11-29; package 3 self_madeup, the made-up class S, RHP6-1 / RHP5-9): defined on the real class of
//   engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot {slot}, `// {slot} 0x{a.upper()}`, the FableWin.pdb / Ego_r.pdb
//   spelling), in the NF320 form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was {ss.get(a, '?')} (a local
//   P / S model: the pointee at +4, null -> 0, else its own slot-{slot} virtual).
// One definition (HP7, 2026-11-29, RHP5-9): landed NScript rows also emit this member as a pick-any copy (their in-TU inline wrappers,
//   respelled to the `PImp->` form in the same unit), and every such copy is EQ at 0x{a.upper()} (fncmp, relocations masked), so the self
//   is the same body as a pick-any COMDAT in the NF326 CScriptThing pick-any form (0x004AA8D0, 0x004AABD0), not a strong definition
//   over it (R493-1).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::{name}({sig}) const
{{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->{name}({args});
}}

namespace {{
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the inline {name} above with inline expansion switched
// off for this one function, so this object emits the body out of line as a pick-any COMDAT (retail's 0x{a.upper()}, the vftable's copy;
// the nf86 / nf88 / NF326 pattern, as 0x004AA8D0 / 0x004AABD0). The address of a virtual member is a vcall thunk and would not reference
// the body. Internal to this TU; never called.
#pragma inline_depth(0)
bool ReferenceScriptThing{name}(const CScriptThing& thing, {', '.join(f'{p} a{i}' for i, p in enumerate(params))})
{{
    return thing.CScriptThing::{name}({', '.join(f'a{i}' for i in range(len(params)))});
}}
#pragma inline_depth()
}}
'''
    open(f'{out}/{a}.cpp', 'w').write(body); print(a, name, slot, sym)
