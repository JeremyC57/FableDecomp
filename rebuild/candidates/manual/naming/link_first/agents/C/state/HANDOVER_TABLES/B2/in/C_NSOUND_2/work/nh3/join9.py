"""join.py: HEAD's and the kit's object of the rows that join unedited (joined.txt), compiled in x/ and t/: joinobj/ROW.head.obj, .new.obj; sources in js/. t/ must hold the kit's sources (ovsrc.sh)"""
import os,re,shutil,subprocess
N='SCRATCH/lanes/CD2/n2/'; T=N+'../tree/rebuild/'; PS=open(T+'build_candidates.ps1',encoding='utf-8-sig').read(); n=b=0
R="01215db0 01215dbb 01215dc6 01215dd8 01215de3 01215dee 01215df6 01215dfe 01215e06".split()
for r in R:
    k=PS[PS.index("Address = '%s'"%r):]; k=k[:k.index('\n    }')]; g=lambda x:(re.search(r"\b%s = '([^']*)'"%x,k) or [0,''])[1]; s=g('Source').replace('\\','/'); fl=' '.join(g('CompilerFlags').replace('"','').split()) or '/O2 /Oy'
    shutil.copy(T+'src/compiled/'+s,N+f'js/{r}.cpp')
    for sh,v,e in(('cch.sh','x','head'),('cc.sh','t','new')):
        o=N+f'joinobj/{r}.{e}.obj'; q=subprocess.run(['bash',N+sh,N+f'{v}/rebuild/src/compiled/'+s,o]+fl.split(),capture_output=True,text=True).stdout; n+=1
        if not os.path.exists(o): b+=1; print(r,e,'NO OBJECT',q[:300],flush=True)
print('joined rows',len(R),'objects',n,'missing',b)
