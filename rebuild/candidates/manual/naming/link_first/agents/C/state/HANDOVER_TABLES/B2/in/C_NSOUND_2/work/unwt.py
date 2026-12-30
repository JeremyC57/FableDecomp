"""unwt.py: the unwind rows that include a source of this kit: compiled with the kit's sources and headers (n2/t), own bytes read from the parent's object by the gate; here their landed tests on the new objects"""
import sys,os,re,glob,subprocess
from pathlib import Path
B='SCRATCH/lanes/CD2/n2/'; W='SCRATCH/lanes/CD2/tree'
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
e=V.env(); T=Path(B+'rt/u'); T.mkdir(parents=True,exist_ok=True); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); bad=n=0
for a in open(B+'unwrows.txt').read().split():
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:(re.search(r"\b%s = '([^']*)'"%k,b) or [0,''])[1]
    s=B+'t/rebuild/src/compiled/'+g('Source'); o=T/(a+'.obj'); o.unlink(missing_ok=True); x=subprocess.run(['bash',B+'cc.sh',os.path.abspath(s),str(o)]+g('CompilerFlags').split(),capture_output=True,text=True).stdout
    n+=1
    if not o.exists(): print(a,'NO OBJECT',x[:300]); bad+=1; continue
    r=V.behaviour_of((open(B+'tests_only/%s.cpp'%a) if os.path.exists(B+'tests_only/%s.cpp'%a) else open(W+'/rebuild/tests/'+g('TestSource'))).read(),a,g('PassPattern'),T,e,o); bad+=r!='PASS'
    if r!='PASS': print(a,str(r)[:300],flush=True)
print('UNWIND TESTS',n,'not PASS',bad)
