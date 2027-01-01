"""alone.py : compiles each row's test (kit's text, else HEAD's) as verify_and_land.behaviour_of does and links it WITHOUT the row's object. A test that links alone does not need the object."""
import os,sys,re
KD=os.environ['KITS']+'/C_NCURE_14'; N=os.environ['L']+'/nc'; os.environ['FABLE_HDR_OVERLAY']=KD+'/stage/rebuild/include'
sys.path.insert(0,'tools/decomp_pipeline'); a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
e=V.env(); D=Path(N+'/alone'); D.mkdir(exist_ok=True); T=dict(l.split() for l in open(N+'/tests.txt'))
def one(a):
    p=Path(KD+'/stage/'+T[a]); t=(p if p.exists() else Path(T[a])).read_text(encoding='utf-8',errors='replace'); c=D/(a+'.test.cpp'); c.write_text(t,encoding='utf-8'); o=D/(a+'.t.obj'); x=D/(a+'.exe'); o.unlink(missing_ok=True); x.unlink(missing_ok=True)
    q=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(c)],e)
    if not o.exists(): return a,'NO COMPILE',(q.stdout or '')[-300:]
    q=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',str(o)],V.toolset_env(e)); r='ALONE' if q.returncode==0 and x.exists() else 'NEEDS'; x.unlink(missing_ok=True); o.unlink(missing_ok=True)
    return a,r,' ; '.join(l.split('error ')[-1][:140] for l in (q.stdout or '').splitlines() if 'error' in l)
with ThreadPoolExecutor(3) as P: R=list(P.map(one,open(KD+'/rows.txt').read().split()))
open(N+'/alone.tsv','w').write(''.join('%s\t%s\t%s\n'%(a,r,m.replace('\t',' ').replace('\n',' ')) for a,r,m in R))
M={l[:8] for l in open(KD+'/MODEL_TESTS.tsv') if re.match(r'[0-9a-f]{8}\t',l)}; al={a for a,r,m in R if r=='ALONE'}
print({k:sum(r==k for _,r,_ in R) for k in('ALONE','NEEDS','NO COMPILE')}); print('alone, not in MODEL_TESTS:',sorted(al-M)); print('in MODEL_TESTS, not alone:',sorted(M-al))
import collections; print(collections.Counter(m.split(':')[0] for a,r,m in R if r=='NEEDS').most_common(6))
