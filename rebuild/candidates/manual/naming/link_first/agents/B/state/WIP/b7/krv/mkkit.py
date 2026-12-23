# mkkit2.py KX HH ADDR... : KIT lines from HEAD (HH/<a>.obj) v kit (try/<a>_<a>/<a>.obj) leaf relocations; writes KX/KIT.tsv. Self renames from the new Leaf lines (KX/p)
import sys,os,re,json
src=open('/opt/fable_lane/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
KX,HH=sys.argv[1:3]; A=sys.argv[3:]; T='/opt/fable_lane/p9_b7/try/'
import subprocess as _sp   # the pairs from HEAD's tables (origin/FullDecomp), not from an older build
_g=lambda f: [l.split('\t') for l in _sp.run(['git','-C','/opt/fable_lane/p9_b7/wt2','show','origin/FullDecomp:rebuild/oracles/'+f],capture_output=True).stdout.decode('utf-8','replace').splitlines()[1:]]
_B=[(q[0],q[1]) for q in _g('reloc_bindings.tsv') if len(q)>1]+[(q[1],q[0]) for q in _g('self_symbols.tsv') if len(q)>1 and q[0]<'0120']
P={a:_B for a in A}; P.update({q[0]+'#self':q[1] for q in _g('self_symbols.tsv') if len(q)>1})
SK=('$','__real','??_C','__eh','__except','__CxxFrame','_$')
out=[]; selfs={}
import subprocess
NA=lambda x: re.sub(r'A0x[0-9a-f]{8}','A0x',x or '')
def find(D,x):
    if x in D: return x
    q=[k for k in D if x and NA(k)==NA(x)] or [k for k in D if x and k.startswith(x) and D[k][0:1]]
    return q[0] if q else None
AH={}
def wt(a,x):   # the hash of the builder's path (wt2) in place of this object's own
    if not x or 'A0x' not in x: return x
    if a not in AH: AH[a]=re.search(r'A0x[0-9a-f]{8}',subprocess.run(['bash','/opt/fable_lane/p9_b7/tools2/anonhash.sh',a],capture_output=True,text=True).stdout)
    if not AH[a]: AH[a]=None
    return re.sub(r'A0x[0-9a-f]{8}',AH[a][0],x) if AH[a] else x
for a in A:
    F,_=rd(HH+'/%s.obj'%a); G,_=rd('/opt/fable_lane/p9_b7/krv/no/%s.obj'%a); hs=re.search(r'^// *Leaf: *(\S+)',open(KX+'/hd/%s.head.cpp'%a,errors='replace').read(),re.M); old=find(F,P.get(a+'#self') or (hs and hs[1])); t=open(KX+'/p/%s.cpp'%a).read(); m=re.search(r'^// *Leaf: *(\S+)',t,re.M); new=find(G,m[1]) if m else None
    if not new: new=find(G,old)
    if old not in F or not new: print('SELF?',a,old,old in F,new); continue
    if NA(old)!=NA(new): selfs[a]=(old,new); out.append((a,'self',wt(a,new),a))
    else: selfs['='+a]=(old,new)
    seen=set()
    B={s:t for s,t in P.get(a,[])}
    for p,q in zip(F[old][2],G[new][2]):
        if p[1]!=q[1] and not p[1].startswith(SK) and (p[1],q[1]) not in seen:
            seen.add((p[1],q[1])); tg=B.get(p[1]); print(a,tg,p[1][:90],'->',q[1][:100]); out.append((tg,'binder',wt(a,q[1]),a))
L=['\t'.join('address family kind side route target_spelling owner_rows flags'.split())]
for t,k,s,a in out: L.append('\t'.join([str(t),'B7',k,k,'hand_port',s,a,'']))
open(KX+'/KIT.tsv','w').write('\n'.join(L)+'\n'); print(len(L)-1,'lines; selfs:'); [print('  ',a,o[:90],'->',n[:110]) for a,(o,n) in selfs.items() if a[0]!='=']
KL=[l for l in L[1:] if not l.startswith('None')]; open(KX+'/KIT.tsv','w').write('\n'.join([L[0]]+KL)+'\n')
H=['owner\told\tnew\ttarget']
for a in A:
    F,_=rd(HH+'/%s.obj'%a); G,_=rd(KX+'/no/%s.obj'%a); old,new=selfs[a] if a in selfs else selfs['='+a]
    if a in selfs: H.append('\t'.join((a,wt(a,old),wt(a,new),a)))
    B={s:t for s,t in P.get(a,[])}; seen=set()
    for p,q in zip(F[old][2],G[new][2]):
        tg=B.get(p[1])
        if p[1]!=q[1] and not p[1].startswith(SK) and tg and (p[1],q[1]) not in seen: seen.add((p[1],q[1])); H.append('\t'.join((a,wt(a,p[1]),wt(a,q[1]),tg)))
    if a not in selfs and not seen: H.append('\t'.join((a,wt(a,old),wt(a,old),a)))
open(KX+'/HAND.tsv','w').write('\n'.join(H)+'\n'); print('HAND',len(H)-1,'KIT',len(KL))
