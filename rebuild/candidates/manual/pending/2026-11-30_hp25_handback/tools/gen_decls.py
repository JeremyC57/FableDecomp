#!/usr/bin/env python3
"""gen_decls.py <addrs.txt> <include tree> <verdicts.tsv>: HP7 item 3, add-only member declarations for the NOT_DECLARED rows (the
class's shared header lacks the member). For each address (NF498 SCREEN_BE target_symbol):
  - identity: the PDB target in BOTH Ego_r and FableWin name sets (ID_NOT_BOTH_PDB); a header engine/<Class>.h (NO_HEADER);
    not namespaced, not a ctor / dtor / operator (SPECIAL); a non-virtual member only (Q/A/I/S/K/C/...: VIRTUAL holds, a new virtual
    declaration would move the vftable of every TU that opts in); no wchar_t (R495-W: one flag wave, WCHAR holds);
  - the declaration text from the PDB symbol itself (llvm-undname): access, `static`, return type, calling convention when it is not
    the member default (__thiscall / static __cdecl), the parameter types as the demangler spells them (elaborated `class X const &`,
    which also declares an undeclared X), `const`;
  - the edit, add-only: before the closing brace of EVERY `class|struct <Class> {` body in the header, one block per class
        #ifdef FABLE_RETAIL_<CLASS>_HP7_DECLS
        <access>:
            <decl>;   // 0x<ADDR> Ego_r.pdb / FableWin.pdb
        #endif
    The macro is defined by no landed row, so every includer's preprocessed text is unchanged except where the inserted lines move a
    FABLE_STATIC_ASSERT below them (pin_asserts.py pins those). A member already declared with that exact text is skipped.
Writes the edited headers in place in <include tree> (a sandbox copy, never rebuild/include) and one verdict line per address.
Repo root, python3 -I -B."""
import sys, os, re, csv, subprocess, collections
addrs = open(sys.argv[1]).read().split(); inc = sys.argv[2]; vout = sys.argv[3]
assert os.path.realpath(inc) != os.path.realpath('rebuild/include'), 'never the repo tree'
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
PDBN = [set(l.rstrip('\n').split('\t')[1] for l in open(f'ghidra_out/{n}_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
        for n in ('egor', 'fablewin')]
def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    t = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'', lambda m: ' ' * len(m.group(0)), t)
def body_end(t, start):
    i = t.index('{', start) + 1; d = 1
    while d:
        if t[i] == '{': d += 1
        elif t[i] == '}': d -= 1
        i += 1
    return i - 1
V = []; blocks = collections.defaultdict(list)
def verdict(a, v, why, cls='-', decl='-'): V.append((a, v, why, cls, decl))
for a in addrs:
    s = scr[a]; sym = s['target_symbol']
    if not all(sym in P for P in PDBN): verdict(a, 'HOLD', 'ID_NOT_BOTH_PDB'); continue
    if sym.startswith('??'): verdict(a, 'HOLD', 'SPECIAL'); continue
    m = re.match(r'\?(\w+)@(\w+)@@([A-Z])', sym)
    if not m: verdict(a, 'HOLD', 'NAMESPACED_OR_NESTED'); continue
    mem, real, acc = m.groups()
    if acc in 'EFMNUVW': verdict(a, 'HOLD', 'VIRTUAL', real); continue
    if acc == 'Y' or acc == 'Z': verdict(a, 'HOLD', 'NOT_MEMBER', real); continue
    hp = f'{inc}/engine/{real}.h'
    if not os.path.exists(hp): verdict(a, 'HOLD', 'NO_HEADER', real); continue
    u = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.strip().split('\n')[-1]
    if 'wchar_t' in u: verdict(a, 'HOLD', 'WCHAR', real); continue
    mu = re.match(r'^(public|protected|private): (static )?(?:virtual )?(.*?) (__thiscall|__cdecl|__stdcall|__fastcall) ' + re.escape(real) + '::' + re.escape(mem) + r'\((.*)\)( const)?$', u)
    if not mu: verdict(a, 'HOLD', 'UNDNAME_SHAPE', real, u[:120]); continue
    access, static, ret, conv, params, const = mu.groups()
    default = '__cdecl' if static else '__thiscall'
    params = '' if params == 'void' else params
    decl = f"{'static ' if static else ''}{ret} {conv + ' ' if conv != default else ''}{mem}({params}){' const' if const else ''};"
    blocks[real].append((access, decl, a))
    verdict(a, 'OK', '-', real, decl)
for real, items in blocks.items():
    hp = f'{inc}/engine/{real}.h'; t = open(hp, encoding='utf-8', newline='').read(); tc = strip_comments(t)
    macro = 'FABLE_RETAIL_' + re.sub(r'\W', '_', real).upper() + '_HP7_DECLS'
    try:
        ends = [(body_end(tc, mm.start()), tc.index('{', mm.start())) for mm in re.finditer(r'^[ \t]*(?:class|struct)\s+(?:FABLE_\w+\s+)?' + re.escape(real) + r'\b\s*(?::[^;{]*)?\{', tc, re.M)]
    except IndexError:
        ends = []
    if not ends:
        for k, x in enumerate(V):
            if x[3] == real and x[1] == 'OK': V[k] = (x[0], 'HOLD', 'CLASS_BODY_NOT_FOUND', real, x[4])
        continue
    lines = [f'#ifdef {macro}   // HP7 (2026-11-29): add-only member declarations (both PDB sets), defined by no landed row']
    for access, decl, a in items:
        lines.append(f'{access}:'); lines.append(f'    {decl}   // 0x{a.upper()} Ego_r.pdb / FableWin.pdb')
    lines.append('#endif'); blk = '\n'.join(lines) + '\n'
    if any(t.rfind('\n', 0, e) + 1 <= ob for e, ob in ends):   # the closing brace shares a line with the opening one
        for k, x in enumerate(V):
            if x[3] == real and x[1] == 'OK': V[k] = (x[0], 'HOLD', 'CLASS_BODY_ONE_LINE', real, x[4])
        continue
    for e, ob in sorted(ends, reverse=True):
        ls = t.rfind('\n', 0, e) + 1          # the closing brace's line start
        t = t[:ls] + blk + t[ls:]
    open(hp, 'w', encoding='utf-8', newline='').write(t)
with open(vout, 'w') as o:
    o.write('address\tverdict\treason\tclass\tdecl\n'); [o.write('\t'.join(x) + '\n') for x in V]
print(collections.Counter((x[1], x[2]) for x in V))
