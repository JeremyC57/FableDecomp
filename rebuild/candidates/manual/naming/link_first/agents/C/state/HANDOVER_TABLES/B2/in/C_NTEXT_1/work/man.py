import re
H='SCRATCH/wt_cb3_t/'
ps=open(H+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
mo={a:(m,) for a,m in re.findall(r"Address = '(\w{8})'\s*\n\s*Module = '([^']*)'",ps)}
man={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(H+'rebuild/manifest/functions.tsv')}
lf={l.split('\t')[0]:l.rstrip().split('\t')[2] for l in open('nm.tsv')}
import sys
for r in (sys.argv[1:] or sorted(lf)): print(r,mo.get(r,('?',))[0],'|',man[r][1],'|',man[r][2],'|',lf.get(r,'')[:90])
