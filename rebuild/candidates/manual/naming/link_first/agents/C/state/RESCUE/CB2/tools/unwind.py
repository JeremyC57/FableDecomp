# unwind.py [-w] KIT.. : (A via main, 2026-12-26) the unwind rows of a function that the kit renames get their line in SELF_SYMBOLS.tsv with the parent's new name.
# Parent = "(parent @ 0x...)" in the unwind row's head comment at the head of wt_coord. Built kit: its SELF_SYMBOLS.tsv; else the draft's HAND0.tsv. -w appends the missing lines to extra/KIT/SELF_ADD.tsv (and to the built kit).
import sys,re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; T=S+'wt_coord'
w='-w' in sys.argv; g=subprocess.run(['git','-C',T,'grep','-o','-h','-i','-E',r'funclet @ 0x[0-9a-f]+ of .*parent @ 0x[0-9a-f]+','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout
par={}
for l in g.splitlines():
    m=re.search(r'@ 0x([0-9a-f]+) of .*parent @ 0x([0-9a-f]+)',l,re.I); par.setdefault(m[2].lower().zfill(8),[]).append(m[1].lower().zfill(8))
self={}
for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: self[q[0]]=q
for K in [a for a in sys.argv[1:] if a!='-w']:
    X=S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K; new={}
    h=L+'r/%s/HAND0.tsv'%K
    import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
    for _a,(_o,_n) in hand0.own(os.path.dirname(h)).items(): new[_a]=_n
    have=set()
    if os.path.exists(X):
        for l in open(X):
            q=l.rstrip('\n').split('\t'); have.add(q[0]+q[1])
            if q[0] in self and q[1]!=self[q[0]][1]: new[q[0]]=q[1]
    out=[]; n=0
    for a,s in sorted(new.items()):
        for u in par.get(a,[]):
            n+=1; o=self.get(u)
            if (o is None or o[1]!=s) and u+s not in have: out.append((u,a,o,s))
    print('UNWIND',K,'renamed',len(new),'unwind rows of them',n,'without the new name',len(out))
    for u,a,o,s in out: print('  ',u,'parent',a,'| self line',o and o[1][:70],'->',s[:90])
    if w and out:
        t=''.join('%s\t%s\t%s\t%s\n'%(u,s,o[2] if o else 'RELOCATION_MATCH',o[3] if o and len(o)>3 else 'Unwind@'+u) for u,a,o,s in out)
        open(L+'extra/%s/SELF_ADD.tsv'%K,'w').write(t)
        if os.path.exists(X): open(X,'a').write(t)
