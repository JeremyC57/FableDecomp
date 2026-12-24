import glob,os,re,sys
S=os.environ['S']; P={}
for n,f in(('egor','ghidra_out/egor_obj_functions.tsv'),('fw','ghidra_out/fablewin_obj_functions.tsv'),('egod','ghidra_out/egod_carved_names.tsv')):
    for l in open(f,errors='replace'):
        for w in l.rstrip('\n').split('\t'):
            if w[:1]=='?': P.setdefault(w,set()).add(n)
print('pdb names',len(P))
seen={}; tot=0
fs=[]
for d in ('ED1','ED2'): fs+=glob.glob(S+'/keep/%s/*/HAND.tsv'%d)
for k in glob.glob(S+'/codex_review/kits/E[12]_*'): fs+=[k+'/RENAME.tsv']
for f in fs:
    if not os.path.exists(f): continue
    kit=f.split('/')[-2]
    for l in open(f,errors='replace'):
        w=[x for x in l.rstrip('\n').split('\t')]
        n=[x for x in w if x[:1]=='?']
        if len(n)<2: continue
        tot+=1; o,nw=n[0],n[1]
        if o!=nw and o in P and nw not in P:
            a=next((x for x in w if re.fullmatch(r'0[01][0-9a-f]{6}',x)),'-')
            seen.setdefault((o,nw),[P[o],set(),set()]); seen[(o,nw)][1].add(kit); seen[(o,nw)][2].add(a)
print('changes read',tot,'suspects',len(seen))
for (o,nw),(p,k,a) in sorted(seen.items()): print(sorted(a)[:3],sorted(k)[:3],sorted(p),'\n   ',o[:170],'\n    ->',nw[:170])
