# pdb4.py ADDR=SYMBOL ...: in which PDB name lists a symbol stands (exact), class::function in egor_obj_functions, slot 0 of the class table in Fable.exe, landed self
import sys,os,re; os.chdir(os.environ['W'])
F={n:open('ghidra_out/'+n+'.tsv',errors='replace').read() for n in('egor_pdb_names','egor_obj_functions','fablewin_pdb_names','fablewin_obj_functions','egod_carved_names')}
SF={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
for x in sys.argv[1:]:
    a,s=x.split('=',1); e=s.replace('??_G','??_E',1); print(a,s,'| now',SF.get(a),'|',' '.join(n for n,t in F.items() if s in t) or 'none','| ??_E:',' '.join(n for n,t in F.items() if e!=s and e in t))
