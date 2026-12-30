"""rdj.py: every reader whose text differs and every row that includes a source of the kit (out/join.txt), compiled with HEAD + C_NSOUND_2 (x) and with the kit (t), each from its own overlay; objects in joinobj/ (for unwhand.py); own function against Fable.exe, and what else changes"""
import sys,os,re,glob,subprocess,struct,shutil
from concurrent.futures import ThreadPoolExecutor
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; J=N+'joinobj/'; sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']; os.chdir(L+'tree'); import census_pairs as CP, decl_check as DC; ent=CP.catalog('.'); own=set(open(N+'rows.txt').read().split())
R=[r for r in open(N+'out/join.txt').read().split() if r not in own]; os.makedirs(J,exist_ok=True)
for f in glob.glob(J+'*.obj'): os.unlink(f)
m=lambda n: re.sub(r'^\$[A-Z]+\d+$','$label',n)
def fns(o):
    s,y=DC.read(o); return {(k[1].split('$')[0],m(str(k[2]))):(bytes(s[i]['raw']),[(a,m(y[j]['name']),t) for a,j,t in s[i]['rel']]) for k,i in DC._key(s).items()}
def one(r):
    fl=' '.join(ent[r].get('CompilerFlags','').replace('"','').split()) or '/O2 /Oy'; D=[]
    for c,v,x in(('cch.sh','x','head'),('cc.sh','t','new')):
        o=J+f'{r}.{x}.obj'; q=subprocess.run(['bash',N+c,N+v+'/rebuild/src/compiled/'+ent[r]['Source'].replace('\\','/'),o]+fl.split(),capture_output=True,text=True).stdout; D.append(fns(o) if os.path.exists(o) else re.sub(r'(?m)^.*warning.*$','',q).strip()[:300])
    if isinstance(D[0],str) or isinstance(D[1],str): return r,'NO OBJECT',D[1] if isinstance(D[1],str) else 'HEAD: '+D[0]
    a,b=D; d=[k for k in a if k in b and a[k]!=b[k] and k[0] not in('.debug','.sxdata')]; code=[k for k in d if a[k][0]!=b[k][0]]; g=[k for k in a if k not in b and k[0]!='.debug']; n=[k for k in b if k not in a and k[0]!='.debug']
    return r,'CODE' if code else 'names' if d or g or n else 'same','changed %s gone %s new %s'%([x[1][:90] for x in d][:6],[x[1][:90] for x in g][:8],[x[1][:90] for x in n][:8]) if d or g or n else ''
import collections; c=collections.Counter()
for r in R:
    x=one(r); c[x[1]]+=1
    if x[1]!='same': print(*x,sep='\t',flush=True)
print('joining rows',len(R),dict(c)); print('JOINDONE')
