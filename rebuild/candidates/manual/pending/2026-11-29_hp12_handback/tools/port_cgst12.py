#!/usr/bin/env python3
"""port_cgst12.py (HP12: include tests match `#include` lines only, not comments; optional per-row
`=retype:OLD>NEW` parameter retype of the self, R489-3) -- was port_cgst.py <gen_report.tsv> <class> <outdir> <addr:src>...: HP11 item 1 row generator (RHP10-2). Ports a row whose self is a member
of the flat-model stand-in `struct <Class>Methods : <Class>` onto engine/<Class>.h's retail branch with FABLE_RETAIL_<CLASS>_VIRTUALS:
  - the stand-in struct is replaced, at its own position, by the branch macros, the prerequisites the row does not already supply
    (CCountedPointer, NSCRIPT CScriptThing, CCharString from fable_string.h when the row has no CCharString model, C3DVector,
    the retail CIntelligentPointer) and the header include; the row's earlier include of the header is dropped;
  - `<Class>Methods::` -> `<Class>::`; `reinterpret_cast<...>(PThing)` -> `(&PThing)` (the flat byte array is the retail member);
  - the `// Leaf:` line becomes the PDB override symbol (gen_virtuals report), plus one provenance comment line.
Two placeholder rows (`struct C_<addr> { char pad[N]; char sub; void* M(); }` returning &sub) are written from the landed IsNull form as
the accessor of the member at +N. Prints one line per row: address shape. Writes <outdir>/<addr>.cpp. Repo root."""
import sys, re, os
rep, cls, outd = sys.argv[1:4]; rows = sys.argv[4:]
SYM = {}
for l in open(rep).read().splitlines()[1:]:
    q = l.split('\t')
    if q[2] == 'override': SYM[q[1]] = q[3]
U = cls.upper(); M = f'FABLE_RETAIL_{U}'
ACCESSOR = {0x20: ('const CCharString&', 'GetName', 'Name'), 0x28: ('const C3DVector&', 'GetPos', 'Pos')}
def has_inc(t, h): return re.search(r'^\s*#\s*include\s+"' + re.escape(h) + '"', t, re.M) is not None
def prereqs(t):
    p = []
    if not has_inc(t, 'engine/CCountedPointer.h'): p.append('#include "engine/CCountedPointer.h"')
    if not has_inc(t, 'engine/CScriptThing.h'): p += ['#define FABLE_RETAIL_NSCRIPT', '#include "engine/CScriptThing.h"']
    if not re.search(r'\b(class|struct)\s+CCharString\b', t) and not has_inc(t, 'fable_string.h'):
        p = ['#define FABLE_RETAIL_CCHARSTRING', '#include "fable_string.h"'] + p
    if not has_inc(t, 'engine/C3DVector.h') and not re.search(r'\b(class|struct)\s+C3DVector\s*\{', t): p.append('#include "engine/C3DVector.h"')
    if not has_inc(t, 'engine/CIntelligentPointer.h'): p += ['#define FABLE_RETAIL_CINTELLIGENTPOINTER', '#include "engine/CIntelligentPointer.h"']
    return p
for r in rows:
    rt = None
    if '=retype:' in r: r, rt = r.split('=retype:', 1); rt = rt.split('>', 1)
    a, src = r.split(':', 1); t = open(src).read(); shape = []
    if re.search(r'^\s*(class|struct)\s+CScriptThing\s*(:[^{;]*)?\{', t, re.M): shape.append('local_cscriptthing')
    sym = SYM.get(a)
    m = re.match(r'struct C_' + a + r' \{ char pad\[0x([0-9a-f]+)\]; char sub; void\* M\(\); \};', t)
    if m:
        off = int(m.group(1), 16); ret, name, mem = ACCESSOR[off]
        body = (f'// {cls}::{name}() const -- the script thing\'s {mem} member (+0x{off:02X}), returned by reference\n'
                f'// Leaf: {sym}\n'
                f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, `lea eax,[ecx+{off:02X}h] ; ret` (vtable 0x012852CC override of CScriptThing::{name}).\n'
                f'// HP11 (RHP10-2): the placeholder row (struct C_{a}, member function M returning &pad[0x{off:x}]) re-authored as the PDB\n'
                f'//   override on engine/{cls}.h\'s retail branch with {M}_VIRTUALS (the landed 0x008D0110 IsNull form).\n'
                '#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_NSCRIPT\n'
                f'#define {M}\n#define {M}_VIRTUALS\n'
                '#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n'
                '#include "engine/C3DVector.h"\n#include "engine/CIntelligentPointer.h"\n'
                f'#include "engine/{cls}.h"\n\n{ret} {cls}::{name}() const\n{{\n    return {mem};\n}}\n')
        open(f'{outd}/{a}.cpp', 'w').write(body); print(a, 'placeholder_accessor'); continue
    sm = re.search(r'struct\s+' + cls + r'Methods\s*:\s*(public\s+)?' + cls + r'\s*\{[^{}]*\};[^\n]*\n', t)
    if not sm: print(a, 'NO_STANDIN_STRUCT'); continue
    inc = re.search(r'#include\s+"engine/' + cls + r'\.h"[^\n]*\n', t)
    if not inc: shape.append('no_header_include')
    pre = prereqs(t[:sm.start()])
    if has_inc(t, 'engine/CScriptThing.h') and not re.search(r'#define\s+FABLE_RETAIL_NSCRIPT\b', t): shape.append('flat_cscriptthing')
    if has_inc(t, 'engine/CIntelligentPointer.h') and not re.search(r'#define\s+FABLE_RETAIL_CINTELLIGENTPOINTER\b', t): shape.append('flat_cip')
    blk = '\n'.join([f'// HP12 (RHP10-2, HP11 generator port_cgst12.py): the stand-in {cls}Methods (flat {cls}) replaced by engine/{cls}.h\'s retail branch with the override list.',
                     f'#define {M}', f'#define {M}_VIRTUALS'] + pre + [f'#include "engine/{cls}.h"']) + '\n'
    t2 = t[:sm.start()] + blk + t[sm.end():]
    if inc: t2 = t2.replace(inc.group(0), '', 1)
    t2 = t2.replace(cls + 'Methods::', cls + '::').replace(cls + 'Methods', cls)
    n0 = len(re.findall(r'\bPThing\b', t2))
    t2, k = re.subn(r'(reinterpret_cast<[^<>]*(?:<[^<>]*>[^<>]*)?>)\(PThing\)', r'\1(&PThing)', t2)
    if n0 - k: shape.append(f'other_pthing_uses:{n0 - k}')
    if sym:
        t2, kl = re.subn(r'^// Leaf:[^\n]*$', '// Leaf: ' + sym, t2, count=1, flags=re.M)
        if not kl: shape.append('no_leaf_line')
    else: shape.append('no_symbol')
    if rt:
        old, new = rt; n = 0
        for pat in (r'(\b' + a_m + r'\s*\()' + re.escape(old) + r'(\b)' for a_m in set(re.findall(r'\b(Msg\w+|Is\w+|Get\w+)\s*\(' + re.escape(old) + r'\b', t2))):
            t2, k = re.subn(pat, r'\1' + new + r'\2', t2); n += k
        shape.append(f'retype:{old}>{new}:{n}')
        if not has_inc(t2, 'engine/' + new + '.h') and 'fable_nscript_forward' not in t2: pass
    if 'ScriptMethods' in t2: shape.append('scriptmethods_return')
    open(f'{outd}/{a}.cpp', 'w').write(t2); print(a, 'ported', ','.join(shape) or '-')
