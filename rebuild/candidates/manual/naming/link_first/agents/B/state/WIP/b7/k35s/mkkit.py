# mkkit2.py KX HH ADDR... : KIT lines from HEAD (HH/<a>.obj) v kit (try/<a>_<a>/<a>.obj) leaf relocations; writes KX/KIT.tsv. Self renames from the new Leaf lines (KX/p)
import sys,os,re,json
src=open('/opt/fable_lane/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
KX,HH=sys.argv[1:3]; A=sys.argv[3:]; T='/opt/fable_lane/p9_b7/try/'
P=json.load(open('/opt/fable_lane/p9_b7/ktm/out/_work/head_pairs.json')); P=P.get('pairs',P)
SK=('$','__real','??_C','__eh','__except','__CxxFrame','_$')
out=[]; selfs={}
for a in A:
    F,_=rd(HH+'/%s.obj'%a); G,_=rd('/opt/fable_lane/p9_b7/k35s/no/%s.obj'%a); old=P.get(a+'#self'); t=open(KX+'/p/%s.cpp'%a).read(); m=re.search(r'^// *Leaf: *(\S+)',t,re.M); new=m[1] if m and m[1] in G else None
    if not new: new=old if old in G else None
    if old not in F or not new: print('SELF?',a,old,old in F,new); continue
    if old!=new: selfs[a]=(old,new); out.append((a,'self',new,a))
    seen=set()
    B={s:t for s,t in P.get(a,[])}
    for p,q in zip(F[old][2],G[new][2]):
        if p[1]!=q[1] and not p[1].startswith(SK) and (p[1],q[1]) not in seen:
            seen.add((p[1],q[1])); tg=B.get(p[1]); print(a,tg,p[1][:90],'->',q[1][:100]); out.append((tg,'binder',q[1],a))
L=['\t'.join('address family kind side route target_spelling owner_rows flags'.split())]
for t,k,s,a in out: L.append('\t'.join([str(t),'B7',k,k,'hand_port',s,a,'']))
open(KX+'/KIT.tsv','w').write('\n'.join(L)+'\n'); print(len(L)-1,'lines; selfs:'); [print('  ',a,o[:90],'->',n[:110]) for a,(o,n) in selfs.items()]
KL=[l for l in L[1:] if not l.startswith('None')]; open(KX+'/KIT.tsv','w').write('\n'.join([L[0]]+KL)+'\n')
H=['owner\told\tnew\ttarget']
for a in A:
    F,_=rd(HH+'/%s.obj'%a); G,_=rd(KX+'/no/%s.obj'%a); old=P.get(a+'#self'); new=selfs[a][1] if a in selfs else old
    if a in selfs: H.append('\t'.join((a,old,new,a)))
    B={s:t for s,t in P.get(a,[])}; seen=set()
    for p,q in zip(F[old][2],G[new][2]):
        tg=B.get(p[1])
        if p[1]!=q[1] and not p[1].startswith(SK) and tg and (p[1],q[1]) not in seen: seen.add((p[1],q[1])); H.append('\t'.join((a,p[1],q[1],tg)))
    if a not in selfs and not seen: H.append('\t'.join((a,old,old,a)))
open(KX+'/HAND.tsv','w').write('\n'.join(H)+'\n'); print('HAND',len(H)-1,'KIT',len(KL))
