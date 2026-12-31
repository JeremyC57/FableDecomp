"""spell.py ROW FILE.py : FILE.py defines V = {name: text}; compiles each text as ROW and says whether the row's own function equals Fable.exe outside relocations, and its call/data names. Two at a time. Compile only."""
import sys,os,subprocess,struct,importlib.util
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; N=os.environ['N']; a=sys.argv[1]
sys.argv=[sys.argv[0],a,sys.argv[2]]; sp=importlib.util.spec_from_file_location('v',sys.argv[2]); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m); V=m.V(a)
import glob; p=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; rel=p[p.index('rebuild/'):]
exec(open(S+'/keep/ED6/objneed.py').read().split('out=[];noobj')[0].replace('sys.argv[1:5]',"('C_ONE_12','','','')"))
A=int(a,16)
BAD={}
def one(k):
    d=N+'/w/sp/%s/%s'%(a,k); os.makedirs(d+'/'+os.path.dirname(rel),exist_ok=True); open(d+'/'+rel,'w',encoding='latin1',newline='').write(V[k]); open(d+'/r','w').write(a+'\n')
    o=d+'/o/obj/%s.obj'%a
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','-c','. ./env1.sh; export W=%s/lanes/ED2/snap/; python3 -B sample.py %s %s %s'%(S,d+'/r',d,d+'/o')],cwd=N,capture_output=True,text=True)
    if not os.path.exists(o): return k,'NO OBJECT '+r.stdout[-300:]
    sy,secs=read(o); fo=off(A); best=None
    for nm,v,s,t,c in sy.values():
        if s<1 or not t&0x20 or not secs[s-1][2]&0x20: continue
        d_,rl,_=secs[s-1]; L=len(d_)-v; body=bytearray(d_[v:]); rt=bytearray(E[fo:fo+L]); R=[(x-v,i,ty) for x,i,ty in rl if v<=x<v+L-3]
        for x,i,ty in R: body[x:x+4]=rt[x:x+4]
        bad=[]
        for x,i,ty in R:
            q=sy[i][0]
            if q.startswith('__real@') and ty==6:
                w=off(struct.unpack_from('<I',rt,x)[0]); h=q[7:]; k_=len(h)//2; z=E[w:w+k_][::-1].hex() if w else '?'
                if z!=h: bad.append('%s in Fable.exe %s'%(q,z))
        df=sum(1 for q,w in zip(body,rt) if q!=w)
        if ('OWNN' in globals() and nm[:60]==OWNN) or 'OWNN' not in globals() and (best is None or (df/L)<best[0]): best=(df/L,df,L,nm); BAD[k]=bad
    return k,('EQUAL' if best[1]==0 else 'differs %d of %d'%best[1:3])+' '+best[3][:60]+(' CONSTANTS WRONG '+'; '.join(BAD[k]) if BAD.get(k) else '')
OWN=one('head')[1].split(' ')[-1]
OWNN=OWN
with ThreadPoolExecutor(2) as ex:
    for k,r in ex.map(one,V): print(k,r,flush=True)
