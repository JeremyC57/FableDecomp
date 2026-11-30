# pdbcheck.py <sym...> or - (stdin): which PDB name sets hold each symbol (Ego_r, FableWin, Ego_d carved), and is_std
import sys, os; sys.path.insert(0, 'tools/decomp_pipeline'); a = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
if a == ['-']: a = sys.stdin.read().split()
er, fw = set(), set()
for r in ns.read_tsv('ghidra_out/egor_pdb_names.tsv'):
    if len(r) > 1: er.add(r[1])
for r in ns.read_tsv('ghidra_out/fablewin_pdb_names.tsv'):
    if len(r) > 1: fw.add(r[1])
ed = ns.egod_names()
for s in a:
    src = [n for n, S_ in (('Ego_r', er), ('FableWin', fw), ('Ego_d', ed)) if s in S_]
    print(s, ','.join(src) or '-', 'std' if ns.is_std(s) else '', 'STANDIN' if ns.STANDIN.search(s) else '', sep='\t')
