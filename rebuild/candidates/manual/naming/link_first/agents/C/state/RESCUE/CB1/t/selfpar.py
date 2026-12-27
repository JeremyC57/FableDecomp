"""selfpar.py KIT [write]: (after a build) an unwind row must carry its parent's name (A's rule, 26 Dec; unwself.py checks it). When HEAD's line named another function of the same file, the build respells that wrong name.
For every such row the parent's new name (SELF_SYMBOLS.tsv of the kit, the parent address from the row's head comment, and the same name in the row's own LEAFEQ.tsv lines) goes into SELF_SYMBOLS.tsv, OWNERS.tsv and SELF_MULTI_OK.tsv."""
import glob,os,re,sys
K=os.environ['KITS']+'/'+sys.argv[1]; rd=lambda f:[l.rstrip('\n').split('\t') for l in open(K+'/'+f)]
S=rd('SELF_SYMBOLS.tsv'); N={q[0]:q[1] for q in S}; leaf={}
for q in rd('LEAFEQ.tsv'): leaf.setdefault(q[0],set()).add(q[2])
fix={}
for a in N:
    if not a.startswith('0121'): continue
    f=glob.glob(K+'/stage/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); m=f and re.search(r'parent @ 0x([0-9A-Fa-f]{8})',open(f[0],encoding='latin-1').read())
    p=m and N.get(m[1].lower())
    if p and p!=N[a]:
        ok=leaf.get(a)=={p}; print(a,'parent',m[1],'has',N[a],'->',p,'' if ok else 'NOT the leaf of LEAFEQ.tsv '+str(leaf.get(a)))
        if ok: fix[a]=(N[a],p,m[1].upper())
n=0
for f,ca,cs in (('SELF_SYMBOLS.tsv',0,1),('OWNERS.tsv',0,1),('SELF_MULTI_OK.tsv',1,0)):
    q=rd(f)
    for l in q:
        if len(l)>1 and l[ca] in fix and l[cs]==fix[l[ca]][0]: l[cs]=fix[l[ca]][1]; n+=1
    if f=='SELF_MULTI_OK.tsv':   # reason with the right parent, and the parent's own line (self_multi_check.py asks for both addresses)
        T='PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s.'
        for a,(o,p,P) in fix.items():
            for l in q:
                if len(l)>2 and l[0]==p and l[1]==a: l[2]=T%P
            if not any(l[0]==p and l[1]==P.lower() for l in q): q.append([p,P.lower(),T%P]); n+=1
    if sys.argv[2:]==['write']: open(K+'/'+f,'w').write(''.join('\t'.join(l)+'\n' for l in q))
print(sys.argv[1],'rows',len(fix),'lines',n)
