#!/usr/bin/env python3
"""vtproof.py <root> <out.tsv> <tag> <class> [FABLE_X ...] [+prereq.h ...] [=extra source line ...]: HP10 item 1 (HP11: + scope check), the `??_7` layout
proof under VC7.1. A probe TU (the macros, the prerequisite includes, engine/<class>.h, then `struct FableVt7Probe : <class>` with an
out-of-line destructor) is compiled with cl 13.10.3077 (/O2 /Oy /W3 + row defines, then /Od so every vptr store stays) against
FABLE_ROOT=<root>. The object's `??_7<class>@@6B@` (emitted when <class>'s destructor is inline) and `??_7FableVt7Probe@@6B@` (always:
the probe's own destructor stores it) are read slot by slot from their relocations (slot = (offset - symbol value) / 4, so the RTTI
locator before the table is skipped) and compared with the retail primary vftable (rtti-vtables-full.tsv):
  0x00BFEA08 (_purecall, self_symbols LIBRARY_MATCH) -> `__purecall`;
  an address with a landed self (self_symbols.tsv) or a PDB-checked name (vtlib.NAME) -> that exact symbol;
  slot 0 -> a `??_E` / `??_G` deleting destructor (the probe's own on the probe table);
  otherwise the built symbol must be in BOTH PDB name sets (Ego_r, FableWin; Ego_d carved counts as one of them) -> PDB2.
Verdicts per slot: EQ, DTOR, PURE, PDB2, PDB1 (one set only), DIFF, MISSING (table shorter than retail), EXTRA. Repo root, lane env."""
import sys, os, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vtlib as V, pk_all as K
root, outp, tag, cls = sys.argv[1:5]; rest = sys.argv[5:]
mac = [x for x in rest if x.startswith('FABLE_')]; pre = [x[1:] for x in rest if x[0] == '+']; extra = [x[1:] for x in rest if x[0] == '=']
W = os.environ['S'] + '/w22/agentNF523/work/vt7'; os.makedirs(W, exist_ok=True)
src = f'{W}/{tag.lower()}.cpp'; obj = f'{W}/{tag.lower()}.obj'   # Wine is case-blind: one case only
open(src, 'w').write(''.join(f'#define {m}\n' for m in mac) + ''.join(f'#include "{p}"\n' for p in pre) + (f'#include "engine/{os.environ["VT_HDR"]}.h"\n' if os.environ.get('VT_HDR') else f'#include "engine/{cls}.h"\n')
                     + ''.join(e + '\n' for e in extra) +
                     f'struct FableVt7Probe : public {cls} {{ ~FableVt7Probe(); }};\nFableVt7Probe::~FableVt7Probe() {{ }}\n')
env = dict(os.environ, FABLE_ROOT=root)
r = subprocess.run(['python3', '-I', '-B', os.path.dirname(os.path.abspath(__file__)) + '/ccl.py', src, obj, '/Od'], capture_output=True, text=True, env=env, cwd='/home/user/FableDecomp')
o = open(outp, 'a')
if 'rc 0' not in r.stdout:
    err = [l for l in r.stdout.split('\n') if 'error' in l][:2]
    o.write(f'{tag}\t{cls}\t-\t-\t-\t-\tCOMPILE_FAIL\t{" | ".join(err)[:300]}\n'); print('COMPILE_FAIL', err); sys.exit(1)
syms, secs, raw, relocs = K.coff(obj)
va, sl = V.primary(cls)
selfsym = {}
import csv
for row in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfsym.setdefault(row['address'].lower(), row['symbol'])
E = set(); F = set()
for l in open('ghidra_out/egor_pdb_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: E.add(q[1])
for l in open('ghidra_out/fablewin_pdb_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: F.add(q[1])
D = set()   # Ego_d carved names: a third set, reported apart (PDB2 means Ego_r AND FableWin; PDB2D means one of them AND Ego_d)
for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 2 and q[2] == '1': D.add(q[0])
def table(name):
    for s in syms.values():
        if s['name'] == name and s['sec'] > 0:
            rl = sorted((off, n) for off, n, ty in relocs(s['sec']) if off >= s['val'])
            return {(off - s['val']) // 4: n for off, n in rl}
    return None
summary = collections.Counter()
# HP11 (advisor): scope check. Where retail's slot func differs from the direct base's at that slot (an override, or a slot past the
# base's list), the built symbol must be scoped to <cls>; where it equals the base's, it must NOT be (an inherited slot). A PDB2 / EQ
# slot that fails it is DIFF_SCOPE (an undeclared override leaves the base's own both-sets name there).
bva, bsl = V.primary(V.base0(cls)) if V.base0(cls) else (None, {})
def scope(sym):
    if sym.startswith('??_G') or sym.startswith('??_E'): return sym[4:].split('@@')[0]
    if sym.startswith('?') and not sym.startswith('??'): return sym[1:].split('@@')[0].split('@', 1)[1] if '@' in sym[1:].split('@@')[0] else ''
    return ''
def scope_ok(j, f, got, tname):
    if j == 0 or got == '__purecall' or got == '-': return True
    own = 'FableVt7Probe' if tname.startswith('??_7FableVt7Probe') else cls
    sc = scope(got)
    if j in bsl and bsl[j] == f: return sc != cls          # inherited: the base's (or an ancestor's) symbol
    return sc == cls                                         # override / appended: the class's own
for tname in (f'??_7{cls}@@6B@', '??_7FableVt7Probe@@6B@'):
    t = table(tname)
    if t is None: o.write(f'{tag}\t{cls}\t{tname}\t-\t-\t-\tNOT_EMITTED\t-\n'); continue
    for j in range(max(len(sl), len(t))):
        f = sl.get(j, '-'); got = t.get(j, '-')
        exp = '__purecall' if f == '00bfea08' else V.NAME.get(f, '')   # PDB-checked only: a landed stand-in self is not an expectation
        if j not in sl: v = 'EXTRA'
        elif got == '-': v = 'MISSING'
        elif j == 0 and (got.startswith('??_E') or got.startswith('??_G')): v = 'DTOR'
        elif exp == '__purecall': v = 'PURE' if got == '__purecall' else 'DIFF'
        elif exp: v = 'EQ' if (got == exp or got.replace('??_E', '??_G', 1) == exp.replace('??_E', '??_G', 1)) else 'DIFF'
        else: v = 'PDB2' if (got in E and got in F) else ('PDB2D' if ((got in E or got in F) and got in D) else ('PDB1' if (got in E or got in F or got in D) else 'DIFF'))
        if v in ('EQ', 'PDB2', 'PDB2D', 'PDB1') and not scope_ok(j, f, got, tname): v = 'DIFF_SCOPE'
        summary[(tname, v)] += 1
        o.write(f'{tag}\t{cls}\t{tname}\t{j}\t{f}\t{exp or "-"}\t{v}\t{got}\n')
print(tag, cls, dict(summary))
