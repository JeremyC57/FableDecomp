#!/usr/bin/env python3
"""gen_virtuals.py <derived> <base> <base_syms.tsv> <base_header> <derived_header_in> <derived_header_out> <anchor_text> <report.tsv>
HP11 item 1 (RHP10-2): the derived-class override list, by script. One add-only block `#ifdef FABLE_RETAIL_<DERIVED>_VIRTUALS`
inserted before the first line of <derived_header_in> that contains <anchor_text> (a line inside the class's retail branch):
  - every retail override slot of <derived> (rtti-vtables-full.tsv primary vftable: func differs from the direct base's at that slot),
    in slot order, declared with the base header's own declaration text for that slot (found by the base's probe symbol at the slot:
    `virtual ... <Name>(` in the base header's text), slot 0 (the destructor) left implicit, an inherited slot never redeclared;
  - an appended slot (past the base's list): the derived header's own line for it (repeated under #ifndef of its opt-in), else the
    PDB name at the address (a one-set name is reported, and needs its registered best-evidence line) through llvm-undname; with neither the list stops there;
  - a pure base slot (__purecall) takes its method name from the derived's PDB-checked name at the address;
  - the access label from the derived's PDB symbol (U public, M protected, E private; Ego_r or FableWin), else the base's;
  - a slot the derived header already declares under another opt-in X is wrapped in `#ifndef X` (the two may be defined together);
    one it already declares unconditionally in the retail branch is skipped.
Report per slot: slot func kind derived_symbol egor fablewin egod action. Repo root."""
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
der, base, bsyms, bhdr, dhin, dhout, anchor, rep = sys.argv[1:9]
B = {int(l.split('\t')[0]): l.rstrip('\n').split('\t')[1] for l in open(bsyms) if l.strip() and l.split('\t')[0].isdigit()}
def load(p, col):
    s = set()
    for l in open(p, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > col: s.add(q[col])
    return s
E = load('ghidra_out/egor_pdb_names.tsv', 1); F = load('ghidra_out/fablewin_pdb_names.tsv', 1)
D = set(l.split('\t')[0] for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace') if l.rstrip('\n').split('\t')[2:3] == ['1'])
btext = open(bhdr).read().split('\n'); dtext = open(dhin).read().split('\n')
def method(sym): return sym[1:].split('@')[0]
def base_decl(name, j):
    """the base header's declaration of slot j: a `virtual` line naming <name>(, preferring one whose trailing comment carries the slot"""
    cand = [i for i, l in enumerate(btext) if re.search(r'\bvirtual\b', l) and re.search(r'\b' + re.escape(name) + r'\s*\(', l)]
    pref = [i for i in cand if re.search(r'//\s*' + str(j) + r'\b', btext[i])]
    if not (pref or cand): return None
    i = (pref or cand)[0]; parts = [re.sub(r'//.*', '', btext[i])]
    while ';' not in parts[-1] and i + 1 < len(btext): i += 1; parts.append(re.sub(r'//.*', '', btext[i]))   # a declaration over lines
    l = ' '.join(parts)
    l = re.sub(r'\b(public|protected|private)\s*:', '', l)
    l = re.sub(r'\s*=\s*0\s*;', ';', l)
    return re.sub(r'\s+', ' ', l).strip()
# the derived header's existing slot declarations: (name -> macro or '' when unconditional inside the retail branch)
have = {}; stack = []
for l in dtext:
    m = re.match(r'\s*#\s*if(n?def)?\s+(.*)', l)
    if m: stack.append(l.strip()); continue
    if re.match(r'\s*#\s*endif', l): stack and stack.pop(); continue
    if re.match(r'\s*#\s*else', l) and stack: stack[-1] = stack[-1] + ' #else'; continue
    m = re.search(r'\bvirtual\b[^(]*?\b(\w+)\s*\(', l)
    if m and stack:
        inner = [s for s in stack[1:] if s.startswith('#ifdef FABLE_RETAIL_') and '#else' not in s]   # stack[0] = include guard
        have.setdefault(m.group(1), inner[-1].split()[1] if len(stack) > 2 and inner else '')
va, sl = V.primary(der); bva, bsl = V.primary(base)
ACC = {'U': 'public', 'M': 'protected', 'E': 'private'}
out = []; R = open(rep, 'w'); R.write('slot\tfunc\tkind\tderived_symbol\tegor\tfablewin\tegod\taction\n')
macro = 'FABLE_RETAIL_' + der.upper() + '_VIRTUALS'
cur = 'public'
for j in sorted(sl):
    f = sl[j]
    if j == 0: R.write(f'{j}\t{f}\tdtor\t-\t-\t-\t-\timplicit\n'); continue
    if j not in bsl:
        # an appended slot: only where the derived header already declares it (a `virtual` line carrying the slot's address) under an
        # opt-in X; its own line is repeated under #ifndef X (so the list reaches the last slot). Otherwise the list stops here.
        hit = [(i, l) for i, l in enumerate(dtext) if re.search(r'\bvirtual\b', l) and ('0x' + f.upper()) in l]
        nm = re.search(r'\bvirtual\b[^(]*?\b(\w+)\s*\(', hit[0][1]).group(1) if hit else None
        if not hit or not have.get(nm):
            # no declaration in the header: a both-sets PDB name at the address (vtlib) gives the declaration through llvm-undname
            dd = V.NAME.get(f, '')
            if not (dd in E or dd in F) or f'@{der}@@' not in dd: R.write(f'{j}\t{f}\tappended\t{dd or "-"}\t-\t-\t-\tSTOP_APPENDED\n'); break
            u = V.undname(dd); acc = u.split(':')[0].strip()
            body = u.split(':', 1)[1].strip().replace('__thiscall ', '').replace(f'{der}::', '').replace('(void)', '()')
            body = re.sub(r'\b(class|struct|enum|union) ', '', body)
            if acc != cur: out.append(f'{acc}:'); cur = acc
            line = f'    {body};'; out.append(line + ' ' * max(1, 90 - len(line)) + f'// {j:2} 0x{f.upper()} (appended; PDB name, llvm-undname)')
            R.write(f'{j}\t{f}\tappended\t{dd}\t{int(dd in E)}\t{int(dd in F)}\t{int(dd in D)}\tdeclared_from_pdb\n'); continue
        dd = V.NAME.get(f, '-'); inE, inF, inD = int(dd in E), int(dd in F), int(dd in D)
        if cur != 'public': out.append('public:'); cur = 'public'
        out += [f'#ifndef {have[nm]}', re.sub(r'//.*', '', hit[0][1]).rstrip() + f'   // {j:2} 0x{f.upper()} (appended)', '#endif']
        R.write(f'{j}\t{f}\tappended\t{dd}\t{inE}\t{inF}\t{inD}\twrapped_ifndef:{have[nm]}\n'); continue
    if bsl[j] == f: R.write(f'{j}\t{f}\tinherited\t{B.get(j, "-")}\t-\t-\t-\tnot_redeclared\n'); continue
    b = B.get(j)
    if b == '__purecall':   # a pure base slot: the derived's own PDB-checked name at the address names the method (RHP7-10 via vtlib)
        n = V.NAME.get(f, '')
        b = n.replace(f'@{der}@@', f'@{base}@@', 1) if f'@{der}@@' in n else None
    if not b or not b.startswith('?') or b.startswith('??') or b == '__purecall':
        R.write(f'{j}\t{f}\toverride\t-\t-\t-\t-\tSTOP_NO_BASE_SYMBOL({b})\n'); break
    name = method(b)
    d = b.replace(f'@{base}@@', f'@{der}@@', 1).replace('V1@', f'V{base}@@')
    # the derived's own PDB access letter: same symbol with any of U / M / E
    k = d.index('@@') + 2; acc = None; dd = d
    for L in 'UME':
        t = d[:k] + L + d[k + 1:]
        if t in E or t in F: acc = ACC[L]; dd = t; break
    if acc is None: acc = ACC.get(d[k], 'public')
    inE, inF, inD = int(dd in E), int(dd in F), int(dd in D)
    decl = base_decl(name, j)
    if decl is None: R.write(f'{j}\t{f}\toverride\t{dd}\t{inE}\t{inF}\t{inD}\tSTOP_NO_BASE_DECL\n'); break
    if name in have and have[name] == '':
        R.write(f'{j}\t{f}\toverride\t{dd}\t{inE}\t{inF}\t{inD}\talready_declared\n'); continue
    if acc != cur: out.append(f'{acc}:'); cur = acc
    line = f'    {decl}'
    line = line + ' ' * max(1, 90 - len(line)) + f'// {j:2} 0x{f.upper()}'
    if name in have:
        out += [f'#ifndef {have[name]}', line, '#endif']; act = f'wrapped_ifndef:{have[name]}'
    else:
        out.append(line); act = 'declared'
    R.write(f'{j}\t{f}\toverride\t{dd}\t{inE}\t{inF}\t{inD}\t{act}\n')
if cur != 'public': out.append('public:')
hdr = [f'#ifdef {macro}',
       f'    // HP11 (RHP10-2, generated by gen_virtuals.py): the {der} override list of retail vftable 0x{va.upper()} ({len(sl)} slots,',
       f'    // base {base} 0x{bva.upper()}), in slot order: each override declared with {base}\'s own declaration of that slot, the',
       f'    // access from the PDB symbol; the destructor (slot 0) stays implicit and inherited slots are not redeclared. A slot another',
       f'    // opt-in already declares is under #ifndef of that opt-in. Declarations only (overrides: no layout change).']
blk = hdr + out + [f'#endif // {macro}']
idx = next(i for i, l in enumerate(dtext) if anchor in l)
open(dhout, 'w').write('\n'.join(dtext[:idx] + blk + dtext[idx:]))
print('inserted', len(blk), 'lines before line', idx + 1)
