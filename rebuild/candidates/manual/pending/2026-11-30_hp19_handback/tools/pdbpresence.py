"""pdbpresence.py <base_syms.tsv slot\tsym> <base> <derived> <out.tsv>: HP11. For each retail override slot of <derived> (rtti-vtables-full
func differs from the direct base's), the base's built symbol at that slot respelled to the derived scope, looked up in Ego_r, FableWin
and Ego_d carved separately. Repo root."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
bs, base, der, outp = sys.argv[1:5]
B = {int(l.split('\t')[0]): l.rstrip('\n').split('\t')[1] for l in open(bs) if l.strip()}
def load(p, col):
    s = set()
    for l in open(p, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > col: s.add(q[col])
    return s
E = load('ghidra_out/egor_pdb_names.tsv', 1); F = load('ghidra_out/fablewin_pdb_names.tsv', 1)
D = set(l.split('\t')[0] for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace') if l.rstrip('\n').split('\t')[2:3] == ['1'])
va, sl = V.primary(der); bva, bsl = V.primary(base)
o = open(outp, 'w'); o.write('slot\tfunc\tkind\tderived_symbol\tegor\tfablewin\tegod\tname_src\n')
for j in sorted(sl):
    f = sl[j]; kind = 'inherited' if bsl.get(j) == f else ('override' if j in bsl else 'appended')
    if j == 0: kind = 'dtor'
    b = B.get(j, '')
    d = b.replace(f'@{base}@@', f'@{der}@@', 1).replace('V1@', f'V{base}@@') if (kind == 'override' and b) else ''   # back-ref 1 is the scope class: spell the base out
    o.write(f'{j}\t{f}\t{kind}\t{d or b}\t{int(d in E) if d else "-"}\t{int(d in F) if d else "-"}\t{int(d in D) if d else "-"}\t{V.SRC.get(f, "-")}\n')
