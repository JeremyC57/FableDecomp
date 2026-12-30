"""unwhand.py: HAND lines of the rows that join unedited (n3/joinobj: HEAD's and the new object of each, the builder's own): every name that changes in the row's function and, for an unwind row,
in the unwind pieces of its parent, with the target that Fable.exe has at the place. Writes n3/hand_join.tsv; stops where Fable.exe has two targets for one pair."""
import sys,os,re,glob,struct
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; W=L+'tree/'; sys.path[:0]=[L+'x5',W+'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator']; os.chdir(W); import fn, decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); J=N+'joinobj/'; own=set(open(N+'rows.txt').read().split()); H=[l.rstrip('\n').split('\t') for l in open(L+'in/C_NSOUND_3/HAND.tsv')][1:]; slf={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'): q=l.split('\t'); slf[q[0]]=q[1]
nm=dict(l.rstrip('\n').split('\t')[:2] for l in open(N+'names.tsv')); out=set(); note=[]
def secs(o):
    s,y=DC.read(o); s=s if isinstance(s,list) else list(s.values()); return s,y,{z['name'] for z in y.values()}
i32=lambda a:struct.unpack('<i',fn.rd(a,4))[0]
def pairs(r,a,b,ya,yb,base):   # two sections of the same bytes, base = the address in Fable.exe
    assert len(a['raw'])==len(b['raw']) and len(a['rel'])==len(b['rel']),(r,a['name'],len(a['raw']),len(b['raw']))
    for (o1,j1,t1),(o2,j2,t2) in zip(sorted(a['rel']),sorted(b['rel'])):
        m1,m2=ya[j1]['name'],yb[j2]['name']; assert (o1,t1)==(o2,t2)
        if m1==m2 or m1[0] in'$.' and m2[0] in'$.': continue
        ad=struct.unpack_from('<i',bytes(a['raw']),o1)[0]; v=i32(base+o1); out.add((r,m1,m2,'%08x'%((v+base+o1+4-ad if t1==20 else v-ad)&0xffffffff)))
for f in sorted(glob.glob(J+'*.head.obj')):
    r=os.path.basename(f)[:8]
    if r in own: continue
    s=open('rebuild/src/compiled/'+ent[r]['Source'],errors='replace').read(); p=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',s); p=p[1] if p else r; un=r>='01200000'; A,ya,na=secs(f); B,yb,nb=secs(J+r+'.new.obj')
    old=next((h[1] for h in H if h[0]==p==h[3]),None) or slf.get(p) or nm.get(p) or (re.findall(r'^// Leaf:\s*(\S+)',s,re.M) or [None])[0]; new=nm.get(p,old); q=lambda X,n:[x for x in X if x.get('leader')==n and str(x['name']).startswith('.text')]
    a,b=q(A,old),q(B,new)
    if len(a)!=1 or len(b)!=1: note.append((r,p,'leaf not found',old,new)); continue
    if old!=new and un: out.add((r,old,new,p))
    pairs(r,a[0],b[0],ya,yb,int(p,16))
    if un:
        off=int(re.search(r'(?:at \+|offset )0x([0-9a-fA-F]+) of the parent',s)[1],16); xa=[x for x in A if x['name']=='.text$x']; xb=[x for x in B if x['name']=='.text$x']
        # the unwind piece of the parent: the one with the parent's handler name
        ha=[x for x in xa if any(z['name']=='__ehhandler$'+old and z['sec']==A.index(x)+1 for z in ya.values())] or (xa if len(xa)==1 else []); hb=[x for x in xb if any(z['name']=='__ehhandler$'+new and z['sec']==B.index(x)+1 for z in yb.values())] or (xb if len(xb)==1 else [])
        if len(ha)!=1 or len(hb)!=1: note.append((r,p,'unwind piece not found',len(ha),len(hb))); continue
        pairs(r,ha[0],hb[0],ya,yb,int(r,16)-off)
d={}
for r,x,y,t in out: d.setdefault((r,x),set()).add((y,t))
two=[k for k,v in d.items() if len(v)>1]; assert not two,two[:5]
open(N+'hand_join.tsv','w').write(''.join('\t'.join(x)+'\n' for x in sorted(out))); print('joining rows',len(glob.glob(J+'*.head.obj')),'lines',len(out),'rows with lines',len({x[0] for x in out})); print(*note,sep='\n')
