import csv,re,sys,os
X,K=sys.argv[1:3]; p=X+'/rebuild/build_candidates.ps1'; t=open(os.path.realpath(p),encoding='utf-8',errors='replace').read()
if os.path.islink(p): os.unlink(p)
E={}
for r in csv.DictReader(open(K+'/CATALOG_EDITS.tsv'),delimiter='\t'):
    if r['field'] in('CompilerFlags','Compiler'): E.setdefault(r['address'].lower(),{})[r['field']]=r['new']
n=0
for a,e in E.items():
    m=re.search(r"@\{[^{}]*?Address\s*=\s*'?\"?(?:0x)?"+a+r"'?\"?[^{}]*?\}",t,re.I)
    if not m: print('no block',a); continue
    b=m.group(0); c=b
    for f,v in e.items(): c=re.sub(r"\n?[ \t]*\b"+f+r"\s*=\s*'[^']*'\s*;?",'',c)
    c=c[:-1].rstrip().rstrip(';')+"\n"+"\n".join(f"        {f} = '{v}'" for f,v in e.items())+"\n    }"; t=t.replace(b,c); n+=1
open(p,'w',encoding='utf-8').write(t); print('patched',n)
