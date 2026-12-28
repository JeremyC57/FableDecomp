"""passpat.py KIT : rows of r/KIT/in.txt whose PassPattern in rebuild/build_candidates.ps1 is not in the text of the kit's new test (r/KIT/et/ROW.cpp): MISSING when CATALOG_EDITS.tsv has no line for it"""
import sys,re,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K=S+'/lanes/CB2/r/'+sys.argv[1]; rows=set(open(K+'/in.txt').read().split()); p=S+'/lanes/CB2/extra/%s/CATALOG_EDITS.tsv'%sys.argv[1]
have={l.split('\t')[0] for l in open(p) if '\tPassPattern\t' in l} if os.path.exists(p) else set(); seen=set(); bad=0
for b in open(S+'/wt_coord/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read().split('[pscustomobject]@{')[1:]:
    b=b.split('\n    }')[0]; a=re.search(r"Address = '([0-9a-fA-F]{8})'",b); q=re.search(r"PassPattern = '([^']*)'",b)
    if not a or a[1].lower() not in rows: continue
    a=a[1].lower(); seen.add(a); e=K+'/et/'+a+'.cpp'
    if q and os.path.exists(e) and q[1] not in open(e).read(): bad+=a not in have; print(a,repr(q[1]),re.findall(r"CompilerFlags = '([^']*)'",b),'in CATALOG_EDITS' if a in have else 'MISSING')
print('PASSPAT',sys.argv[1],'rows',len(rows),'in the catalog',len(seen),'missing',bad)
