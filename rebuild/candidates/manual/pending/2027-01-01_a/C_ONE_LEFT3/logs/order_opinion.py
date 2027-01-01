"""order_opinion.py : 0x0067BCA0 and 0x0067BF90 are the same 19 bytes; which one is COpinionSet's copy constructor and which CArray<float>'s? The order of inline functions in this unit of Fable.exe:
for every direct call between two functions of 0x0067A450..0x0067D6B0 (behind the functions that the unit defines itself), does the called one stand before the caller? And the order of the same unit in FableWin.pdb."""
import os,struct,collections
W=os.environ['S']+'/wt_ed2/'; E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; vs,va,rs,ro=struct.unpack_from('<IIII',E,so+8); T=E[ro:ro+rs]; b=0x400000+va
lo,hi=0x67a450,0x67d6b0; L={}
for l in open(W+'rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); a=int(q[0],16)
    if lo<=a<=hi: L[a]=(int(q[2]) if q[2].isdigit() else 0,q[1])
for a in (0x67bca0,0x67bf90): L[a]=(19,'one of the two')
P=set()
for a,(n,_) in L.items():
    for o in range(a-b,a-b+n-4):
        if T[o] in (0xe8,0xe9):
            t=(b+o+5+struct.unpack_from('<i',T,o+1)[0])&0xffffffff
            if t in L and t!=a: P.add((t,a))
before=sorted(p for p in P if p[0]<p[1]); after=sorted(p for p in P if p[0]>p[1])
print('Fable.exe: %d functions, %d pairs caller / called inside the unit: called first %d, caller first %d'%(len(L),len(P),len(before),len(after)))
for n,X in (('called first',before),('caller first',after)):
    for t,a in X: print('  %s: %08x %s <- %08x %s'%(n,t,L[t][1][:70],a,L[a][1][:70]))
print('FableWin.pdb, debug\\opinion_reaction_manager_def.obj (index, address, name):')
for l in open(W+'ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if 'opinion_reaction_manager_def.obj' in q[0] and any(x in q[6] for x in ('??0CReactionMatch_Sphere@@','??0COpinionSet@@QAE@AB','??0?$CArray@M@@QAE@AB','?push_back@?$list@PAVCReactionMatch','?_Insert@?$list@PAVCReactionMatch','??1?$map@W4EOpinionReactionType@@M','??1?$_Tree@V?$_Tmap_traits@W4EOpinionReactionType@@M','?insert@?$list@PAVCReactionMatch')): print('  ',q[1],q[2],q[6][:120])
print('Our objects (cl 13.10.3077, HEAD texts): section numbers of the three constructors')
for a in '00678760 0067c2f0 0067c330'.split():
    b_=open(os.environ['S']+'/lanes/ED2/n1/w/h15/on/obj/%s.obj'%a,'rb').read(); ps,nn=struct.unpack_from('<II',b_,8); st=ps+18*nn; D={}; i=0
    while i<nn:
        q=ps+18*i; x=b_[q:q+8]; nm=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b_[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b_,q+8)
        if sc>0 and ty==0x20 and v==0: D[nm]=sc
        i+=1+ax
    print('   0x%s:'%a.upper(),', '.join('%s %d'%(t_,D[n_]) for t_,n_ in (('CArray<float>(const&)','??0?$CArray@M@@QAE@ABV0@@Z'),('COpinionSet(const&)','??0COpinionSet@@QAE@ABV0@@Z'),('CReactionMatch_Sphere(..)','??0CReactionMatch_Sphere@@QAE@W4EOpinionReactionType@@ABVCOpinionSet@@M@Z'))))
