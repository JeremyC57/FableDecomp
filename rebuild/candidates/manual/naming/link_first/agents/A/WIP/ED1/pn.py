"""pn.py REGEX [REGEX2] : PDB function names (egor 1, fablewin 2) that match; * = already the name of a landed row"""
import re,sys,os
R=[re.compile(x) for x in sys.argv[1:]]; D={}
for i,p in enumerate(('ghidra_out/egor_obj_functions.tsv','ghidra_out/fablewin_obj_functions.tsv')):
    for l in open(p,errors='replace'):
        for s in re.findall(r'\?[^\s\t]+',l):
            if all(r.search(s) for r in R): D.setdefault(s,set()).add(i+1)
SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'): q=l.split('\t'); SS[q[1]]=q[0]
for s in sorted(D)[:60]: print(''.join(map(str,sorted(D[s]))),SS.get(s,'-'),s[:190])
