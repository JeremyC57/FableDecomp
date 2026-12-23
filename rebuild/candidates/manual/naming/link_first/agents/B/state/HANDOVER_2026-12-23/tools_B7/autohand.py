# autohand.py KDIR ADDR.. : HAND lines (row, old, new, target) of rows whose text was replaced: old/new names by the order of the relocations of the row's own function (hh/ v no/), targets from the census pairs of the HEAD object. Replaces the rows' lines in KDIR/HAND.tsv.
import sys,re,json,subprocess
B='LANEROOT/p9_b7/'; exec(open(B+'tools/objdiff.py').read().split('(a,ua)')[0]); K=B+sys.argv[1]+'/'
P=json.load(open(B+'kpairs/out/_work/head_pairs.json')); P=P.get('pairs',P); H=[l for l in open(K+'HAND.tsv').read().split('\n') if l]; O=[]
for a in sys.argv[2:]:
    h,_=rd(K+'hh/%s.obj'%a); o,_=rd(K+'no/%s.obj'%a); z=re.search(r'^\s*// Leaf: (\S+)',open(K+'p/%s.cpp'%a).read(),re.M); lf=z[1] if z else P[a+'#self']
    n=[s for s in o if s==lf or s.startswith(lf)]; T={}
    for s,t in P[a]: T.setdefault(s,set()).add(t)
    old=P.get(a+'#self') or ''; q=[s for s in h if s==old] or sorted((s for s in h if len(h[s][2])==len(o[n[0]][2])),key=lambda s:-len(h[s][2]))
    if not n or not q: print('LEAF?',a,lf[:60],old[:60]); continue
    n,q=n[0],q[0]; rx=[r[1] for r in o[n][2]]; ry=[r[1] for r in h[q][2]]
    if len(rx)!=len(ry): print('COUNT',a,len(ry),len(rx),n[:50],q[:50]); continue
    M={}
    if n!=q: M[(q,n)]=a
    for x,y in zip(ry,rx):
        if x==y or re.match(r'\$|__real|\?\?_C|__ehhandler|\?\?_7|\?\?_R',x): continue
        if len(T.get(x,()))!=1: print('TARGET?',a,x[:90],T.get(x)); continue
        M[(x,y)]=list(T[x])[0]
    for (x,y),t in M.items(): O.append('\t'.join((a,x,y,t)))
H=[l for l in H if l.split('\t')[0] not in sys.argv[2:]]; open(K+'HAND.tsv','w').write('\n'.join(H+O)+'\n'); print(len(O),'lines'); print('\n'.join('%s %s -> %s @%s'%(l.split('\t')[0],l.split('\t')[1][:60],l.split('\t')[2][:60],l.split('\t')[3]) for l in O))
