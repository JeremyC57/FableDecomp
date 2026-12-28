# hc2.py : every landed row whose preprocessed text changes through the draft headers (hdreqd's E0/E1), compiled with HEAD's headers and with the kit's; objects compared section by section
import os,sys,struct,subprocess,glob
from concurrent.futures import ThreadPoolExecutor as P
S=os.environ['S'];L=os.environ['L'];F=L+'/r/C_WEATHER_1/';W=S+'/wt_cb2_h'
def coff(p):
    b=open(p,'rb').read(); ns,_,sp,n,oh=struct.unpack_from('<HIIIH',b,2); st=sp+18*n
    nm=lambda r: b[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r[:8].rstrip(b'\0')
    sy=[];i=0
    while i<n:
        r=b[sp+18*i:sp+18*i+18]; v,s,t,c,a=struct.unpack_from('<IhHBB',r,8); sy.append((nm(r).decode('latin-1'),v,s,c)); sy+= [None]*a; i+=1+a
    out={}
    for k in range(ns):
        o=20+oh+40*k; name=b[o:o+8].rstrip(b'\0').decode(); sz,ptr,rp,_,nr,_,ch=struct.unpack_from('<IIIIHHI',b,o+16)
        if name.startswith('.debug') or name=='.drectve': continue
        own=sorted(x[0] for x in sy if x and x[2]==k+1 and x[0]!=name and x[3]==2)
        rel=[]
        for j in range(min(nr,65535)):
            va,si,ty=struct.unpack_from('<IIH',b,rp+10*j); x=sy[si]; rel.append((va,ty,x[0] if x[3]==2 else (x[2]>0 and 'local+%d'%x[1]) or x[0]))
        out.setdefault((name,tuple(own)),[]).append((ch,b[ptr:ptr+sz] if ptr else sz,tuple(rel)))
    return out
PS=open(W+'/rebuild/build_candidates.ps1',encoding='latin-1').read()
def fl(a):
    import re
    i=PS.index("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",PS[i:PS.index('\n    }',i)]); return [x for x in (m[1].split() if m else []) if x not in ('/O2','/Oy','/W3')]
def one(a):
    f=[x for x in FL if x.endswith('_%s.cpp'%a)][0]; r=[]
    for t,inc in (('h',[]),('n',['-I'+F+'inc'])):
        o=F+'hc2/%s.%s.obj'%(a,t)
        if os.path.exists(o): os.remove(o)
        q=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'/'+f,o]+fl(a)+inc+['-I'+W+'/rebuild/include'],capture_output=True,text=True,cwd=W)
        if not os.path.exists(o): return a,'NO OBJECT '+t+' '+(q.stdout+q.stderr)[-200:]
        r.append(coff(o))
    if r[0]==r[1]: return a,'same'
    ren=lambda s: s.replace('@@IAEX','@@QAEX') if s.startswith('?_M_fill_insert@') else s
    N=lambda d: {(k[0],tuple(sorted(map(ren,k[1])))):[(c,x,tuple((v,t,ren(n)) for v,t,n in R)) for c,x,R in y] for k,y in d.items()}
    if N(r[0])==N(r[1]): return a,'letter of _M_fill_insert only'
    A,B=N(r[0]),N(r[1]); return a,'DIFFERENT gone %s new %s other %s'%([k[1][:1] for k in A if k not in B][:9],[k[1][:1] for k in B if k not in A][:9],[k[1][:1] for k in A if k in B and A[k]!=B[k]][:9])
FL=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split()
rows=sorted({l.split('\t')[0] for f in glob.glob(L+'/tmp/eq/C_WEATHER_1/E?.tsv') for l in open(f) if l.split('\t')[1]=='src'}); K=set(open(F+'in.txt').read().split())
with P(3) as p: R=list(p.map(one,rows))
import collections
for a,x in R:
    if x!='same': print(a,'KIT' if a in K else 'out',x[:600])
print(collections.Counter((('kit' if a in K else 'outside'),x if not x.startswith(('DIFF','NO')) else x[:9]) for a,x in R))
