"""eight.py : every copy of a function with an address in the eight objects, at the head and in the kit, against the object of its address -> copies.txt"""
import os,sys,glob; sys.path[:0]=[os.environ['K'],os.environ['KEEP']+'/used2']; from names import *; from src import LEAF,PAR
K=os.environ['K'].rstrip('/')+'/'; W=os.environ['W'].rstrip('/')+'/'; import subprocess,re; CAT=open(W+'rebuild/build_candidates.ps1',errors='replace').read(); H={}
sys.argv=["x"]*3; import copies7 as Z7; from lib7 import funcs
def home(x):
    if x not in H:
        i=CAT.find("Address = '%s'"%x); H[x]={}
        if i>0:
            e=CAT[i:CAT.index('\n    }',i)]; s=re.search(r"\bSource = '([^']*)'",e)[1]; f=re.search(r"CompilerFlags = '([^']+)'",e); o=K+'cp.obj'; os.path.exists(o) and os.remove(o)
            subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+s,o]+([t for t in f[1].split() if t not in('/O2','/Oy','/W3')] if f else []),env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
            if os.path.exists(o): H[x]=funcs(o)
    return H[x]
def word(F,n,x):
    if n not in F: return 'not there'
    if not Z7.eq(F[n][1],F[n][2],int(x,16)): return 'equal to Fable.exe'
    h=home(x).get(n); return 'equal to the object of its address' if h and bytes(h[1])==bytes(F[n][1]) and h[2]==F[n][2] else 'DIFFERS: '+str(Z7.eq(F[n][1],F[n][2],int(x,16)))
out=open(K+'copies.txt','w')
for a in LEAF:
    A=funcs(K+'o/h_%s.obj'%a); B=funcs(K+'o/%s.obj'%PAR.get(a,a))
    for n in sorted(set(A)|set(B)):
        x=ADDR(n)
        if not x or n==LEAF[a]: continue
        use=sum(z==n for k in B for _,_,z in B[k][2]); print(a,x,'head: '+word(A,n,x),'kit: '+word(B,n,x),'used %d'%use,n,sep='\t',file=out)
out.close(); print(open(K+'copies.txt').read())
