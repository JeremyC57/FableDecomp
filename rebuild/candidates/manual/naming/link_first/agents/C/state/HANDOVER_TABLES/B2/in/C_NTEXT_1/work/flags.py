import re
S='SCRATCH'; ps=open(S+'/wt_cb3_t/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); F={}
for m in re.finditer(r"Address = '(\w{8})'.*?\n    \}",ps,re.S):
    q=re.search(r"CompilerFlags = '([^']*)'",m[0]); c=re.search(r"Compiler = '([^']*)'",m[0]); F[m[1]]=(q[1] if q else '',c[1] if c else '')
import sys
for r in open(sys.argv[1]).read().split(): print(r,F.get(r,('MISSING',''))[0] or '-',F.get(r,('',''))[1] or '-',sep='\t')
