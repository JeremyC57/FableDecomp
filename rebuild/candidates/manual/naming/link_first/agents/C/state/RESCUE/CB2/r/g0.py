"""g0.py KIT.. : gate step 5 ahead for deleting destructors: every ??_G of a named class that an object of the kit defines (r/KIT/e, or the copychk folder cc/new) needs a home by that name: a self name at HEAD, a new name of the kit (HAND0.tsv, new Leaf) or a line of nohome_copies.tsv"""
import sys,os,re,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_g/'; L=S+'lanes/CB2/'
H={l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}|{l.split('\t')[0] for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace')}
N={l.split('\t')[0] for l in open(W+'rebuild/oracles/nohome_copies.tsv',errors='replace')}
RT={}
for l in open(L+'tt/rttivt.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[2]=='0': RT.setdefault(q[0],set()).add(q[3])
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
LF=set()   # landed rows without a self_symbols line count with their Leaf line (pk_all.py, account B 2026-12-23)
for ad in {x for v in RT.values() for x in v if x not in SS}:
    for p in glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(ad[:2],ad[2:4],ad)):
        m=re.search(r'(?m)^// Leaf: *(\?\?_G\S+)',open(p,encoding='latin-1').read()); LF|={m[1]} if m else set()
for k in sys.argv[1:]:
    R=L+'r/'+k+'/'; new=set()
    if os.path.exists(R+'HAND0.tsv'): new|={q[2] for q in (l.rstrip('\n').split('\t') for l in open(R+'HAND0.tsv')) if len(q)>2}
    rows=open(R+'in.txt').read().split(); miss={}
    for a in rows:
        c=R+'e/%s.cpp'%a
        if os.path.exists(c): new|=set(re.findall(r'(?m)^// Leaf: *(\?\S+)',open(c,encoding='latin-1').read()))
    for a in rows:
        o=next((x for x in (R+'cmp/%s.new.obj'%a,R+'cc/new/%s.obj'%a,R+'e/%s.obj'%a) if os.path.exists(x)),'')   # 2026-12-26: the object of rk1.sh first; a trial object of a thin row stands on HEAD's parent
        if not os.path.exists(o): continue
        t=subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout
        for m in re.finditer(r'\(sec +([1-9]\d*)\).* (\?\?_G\S+)$',t,re.M):
            if m[2] not in H|new|N|LF and '?A0x' not in m[2] and not m[2].startswith('??_G?$'): miss.setdefault(m[2],[]).append(a)
    # 2026-12-26: a destructor that is not slot 0 (animation filters: slot 2) has its home by the Leaf line of its row all the same
    if miss:
        out=subprocess.run(['git','-C',W,'grep','-hF']+[x for s in miss for x in ('-e','// Leaf: '+s)]+['--','rebuild/src/compiled'],capture_output=True,text=True).stdout
        have={l.split()[2] for l in out.splitlines() if l.startswith('// Leaf: ')}
        for s in [s for s in miss if s in have]: del miss[s]
    for s,r in sorted(miss.items()):
        m=re.match(r'\?\?_G(\w+)@@',s); ad=sorted(RT.get(m[1],())) if m else []
        print(k,s,'in',' '.join(r[:6]),'| slot 0 in Fable.exe',' '.join(x+' '+SS.get(x,'not landed')[:90] for x in ad) or '?')
    print(k,'rows',len(rows),'??_G without a home:',len(miss))
