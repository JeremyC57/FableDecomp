"""ehtest.py KIT FOLDER [write]: the build's proof (leafeq --eh) of every unwind row (01...) of the kit, on trial objects (FOLDER/obj_old, FOLDER/obj), before the build.
A name of HEAD that stands for two functions in one parent gets LEAFEQ_SITE.tsv lines (write: k/KIT/kitfiles/LEAFEQ_SITE.tsv); prints rows that do not prove."""
import os,sys,re,glob,subprocess,struct
L=os.environ['L']; W=os.environ['W']; LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'; KT=LT+'/coordinator/kit'
sys.path[:0]=[KT,LT,LT+'/coordinator']
import leafeq_eh as E
from objeq_rename import N
k,F=sys.argv[1:3]; P=L+'/v12/'+F; K=L+'/k/'+k; H=glob.glob(L+'/v12/one03/kt/head_*')[0]+'/rebuild/'
Q=[l.rstrip('\n').split('\t') for l in open(K+'/HAND.tsv')][1:]
hand={}
for q in Q: hand.setdefault(q[0],[]).append(q)
self_={q[0]:q[1] for q in (l.split('\t') for l in open(H+'oracles/self_symbols.tsv',encoding='utf-8')) if len(q)>1}
# obj_old may stand on a base kit's text (the base renamed the row): then the base kit's own name is the old one
for x in (open(K+'/base.lst').read().split() if os.path.exists(K+'/base.lst') else []):
    for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%x)):
        o=P+'/obj_old/%s.obj'%q[0]
        if len(q)>3 and q[0]==q[3] and q[1]!=q[2] and os.path.exists(o):
            B=open(o,'rb').read()
            if q[1].encode() not in B and q[2].encode() in B: self_[q[0]]=q[2]
U=[u for u in (l.split('\t')[0].strip() for l in open(K+'/model.tsv')) if re.match('01[0-9a-f]{6}$',u)]
D=L+'/pm/eht_'+k; os.makedirs(D,exist_ok=True)
rows=open(P+'/all.lst').read().split()+U; open(D+'/rows.txt','w').write('\n'.join(rows)+'\n')
hc=K+'/kitfiles/HOME_CHANGE.tsv'
if os.path.exists(hc): open(D+'/HOME_CHANGE.tsv','w').write(open(hc).read())
# binding tables: HEAD's, and HEAD's with the HAND lines of the earlier kits and of this one
hb=open(H+'oracles/reloc_bindings.tsv',encoding='utf-8').read(); open(D+'/bh.tsv','w').write(hb); ex=set()
for x in (open(K+'/base.lst').read().split() if os.path.exists(K+'/base.lst') else [])+[k]:
    for l in open(L+'/k/%s/HAND.tsv'%x):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and re.match('[0-9a-f]{8}$',q[3]): ex.add((q[2],q[3]))
open(D+'/bn.tsv','w').write(hb.rstrip('\n')+'\n'+''.join('%s\t%s\t-\n'%e for e in sorted(ex)))
byaddr={}
for n,ad in [l.split('\t')[:2] for l in hb.splitlines()[1:]]+sorted(ex): byaddr.setdefault(ad.strip().lower(),set()).add(N(n))
import leafeq_site as LS
def retail(va):
    x=LS.retail(os.environ['FABLE_EXE'],va,4); return '%08x'%((struct.unpack('<i',x)[0]+va+4)&0xffffffff)
site=[]; bad=0; info=[]
with open(D+'/LEAFEQ.tsv','w') as f:
    f.write('address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n')
    par={}
    for u in U:
        t=open(glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(u[:2],u[2:4],u))[0],encoding='latin-1').read(); m=re.findall(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t); o=re.search(r'\+0x([0-9a-f]+) of the parent',re.sub(r'\n// *',' ',t)) or re.search(r'funclet block offset 0x([0-9a-f]+)',t)
        par[u]=(m[-1],int(o[1],16) if o else 0)
    leaf={}
    def hleaf(p):   # as coordinator/kit/funclet_row.py leaf_of
        f=glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(p[:2],p[2:4],p)); m=re.search(r'^// Leaf:[ \t]*(\S+)',open(f[0],encoding='latin-1').read(),re.M) if f else None
        return m[1] if m and m[1].startswith(('?','_','@')) else ''
    for p in sorted({x[0] for x in par.values()}):
        s=[q for q in hand.get(p,[]) if q[0]==q[3]]; hl=self_.get(p) or hleaf(p) or next((self_[u] for u in U if par[u][0]==p and u in self_),'') or (s[0][1] if s else ''); nl=s[0][2] if s else hl; leaf[p]=(hl,nl)
        if s: f.write('%s\t%s\t%s\n'%(p,hl,nl))
        for q in hand.get(p,[]):   # the parent's own callee pairs stand in LEAFEQ.tsv too: a row's map may not say another new name for one of them
            if s and q[0]!=q[3] and q[1]!=q[2]: f.write('%s\t%s\t%s\t%s\t%s\n'%(p,hl,nl,q[1],q[2]))
for u in U:
    p,off=par[u]; hl,nl=leaf[p]; ho,no=P+'/obj_old/%s.obj'%p,P+'/obj/%s.obj'%p
    if not (os.path.exists(ho) and os.path.exists(no)): print(u,p,'no objects'); bad+=1; continue
    mp=[(q[1],q[2]) for q in hand.get(u,[])]; lf=D+'/'+u+'.map'; open(lf,'w').write('old\tnew\n'+''.join('%s\t%s\n'%x for x in mp if x[0]!=hl))
    m={N(a):N(b) for a,b in reversed(mp)}; a,b=E.Side(ho,N(hl),{},set()),E.Side(no,N(nl),{},set()); mine=[]
    if a.bad or b.bad: print(u,p,'SIDE',a.bad[:2],b.bad[:2],'|',hl[:80],'|',nl[:80]); bad+=1; continue
    for i,(x,y) in enumerate(zip(a.body,b.body)):
        if x[0]!='.text$x' or len(x[4])!=len(y[4]): continue
        for (o1,t1,s1),(o2,t2,s2) in zip(x[4],y[4]):
            if o1==o2 and s1 in m and m[s1]!=s2 and t1==20:
                tg=retail(int(u,16)+o1-off); w=[n for n in byaddr.get(tg,()) if n==s2]   # the name is that of the function Fable.exe jumps to
                if len(w)!=1: print(u,p,'Fable.exe goes to',tg,'names',sorted(byaddr.get(tg,())),'object has',s2); continue
                mine.append((u,str(i),hex(o1),s1,w[0]))
    site+=mine
    open(D+'/LEAFEQ_SITE.tsv','w').write('address\tsection\toffset\thead_name\tnew_name\n'+''.join('\t'.join(z)+'\n' for z in mine))
    c=['python3',KT+'/leafeq.py','--eh','--funclet',hex(off),'--parent',D,p]+(['--site',u,os.environ['FABLE_EXE'],D+'/bh.tsv',D+'/bn.tsv'] if mine else [])+[ho,no,hl,nl,lf]
    r=subprocess.run(c,capture_output=True,text=True); ls=(r.stdout+r.stderr).splitlines()
    if r.returncode:
        bad+=1; print(u,p,'FAIL',[l[:230] for l in ls if not l.startswith(('LEAFEQ_EH','LEAFEQ '))][:4])
    else: info+=[l for l in ls if l.startswith('LEAFEQ_SITE') and 'lines used' not in l]
open(D+'/info.txt','w').write('\n'.join(info)+'\n')
if len(sys.argv)>3 and site: open(K+'/kitfiles/LEAFEQ_SITE.tsv','w').write('address\tsection\toffset\thead_name\tnew_name\n'+''.join('\t'.join(z)+'\n' for z in site))
print(k,len(U),'unwind rows',bad,'do not prove;',len(site),'site lines for',len({x[0] for x in site}),'rows')
