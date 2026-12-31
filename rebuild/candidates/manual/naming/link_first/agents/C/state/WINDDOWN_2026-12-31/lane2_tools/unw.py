"""unw.py KIT ROW.. : unwind rows (cleanup code of a function; the row's text only includes the parent's source, "funclet @ 0xROW of .. parent @ 0xPARENT"). main, 2026-12-29 (C_NTEXT_10).
The trial and thincheck.py look for a function of the row's own and find none. Here the row is read against Fable.exe by both scripts: exe.py (bytes and targets from the row to its handler) and
copiesonly.py --retail (the block, reached from the parent's function in Fable.exe), under the PARENT's name in the kit. Passes only when both say EQUAL on an object newer than the texts. Prints UNW ROW EQUAL .. | STOP .."""
import sys,re,os,subprocess,shutil,tempfile
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_coord'
sys.path.insert(0,L+'tools'); import hand0
def parent(K,a):   # the parent's address, None for a row of another kind
    p=L+'r/%s/e/%s.cpp'%(K,a)
    if not os.path.exists(p): return None
    t=open(p,encoding='latin-1').read(); m=re.search(r'funclet @ 0x([0-9a-f]+) of .*?parent @ 0x([0-9a-f]+)',t,re.I); i=re.findall(r'(?m)^#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',t)
    if not m or m[1].lower().zfill(8)!=a or i!=[m[2].lower().zfill(8)] or re.sub(r'(?m)^\s*(//.*|#include .*)?$','',t).strip(): return None
    return i[0]
def look(K,a):   # None when equal, else the reason
    R=L+'r/%s/'%K; p=parent(K,a); H=hand0.own(R); own={}
    if not p: return 'no unwind row'
    for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0] in (a,p): own[q[0]]=q
    A=L+'extra/%s/SELF_ADD.tsv'%K   # 2026-12-30 (C_WCURE_13): 57 unwind rows have no line in self_symbols.tsv at HEAD; the kit brings it. The line only says HOW the row is read; the two readings below decide
    for l in open(A,errors='replace') if a not in own and os.path.exists(A) else []:
        q=l.rstrip('\n').split('\t')
        if q[0]==a and len(q)==4 and q[3]=='Unwind@'+a: own[a]=q
    if a not in own or not own[a][-1].startswith('Unwind@'): return 'no Unwind line in self_symbols.tsv'
    n=H[p][1] if p in H else own[p][1] if p in own else None; o=R+'cc/new/%s.obj'%a
    if not n and os.path.exists(R+'e/%s.cpp'%p):   # the parent has no line at HEAD: its own '// Leaf:' line
        m=re.search(r'(?m)^// Leaf: (\S+)$',open(R+'e/%s.cpp'%p,encoding='latin-1').read()); n=m and m[1]
    if not n: return 'the parent %s has no name'%p
    if a in own and own[a][1]!=n and p not in H and p not in own: return 'the line has another name than the parent'
    if not os.path.exists(o) or any(os.path.getmtime(o)<os.path.getmtime(R+'e/%s.cpp'%x) for x in (a,p) if os.path.exists(R+'e/%s.cpp'%x)): return 'no object in cc/new that is newer than the texts'
    d=tempfile.mkdtemp(prefix='unw_',dir=S+'tmp1')
    try:
        os.mkdir(d+'/s'); t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); open(d+'/s/%s.cpp'%a,'w',encoding='latin-1').write('// Leaf: %s\n'%n+t); open(d+'/in.txt','w').write(a+'\n')
        open(d+'/n.tsv','w').write('%s\t%s\n'%(a,n)); N=[R+f for f in ('new_names.tsv',) if os.path.exists(R+f)]+[d+'/n.tsv']+([A] if os.path.exists(A) else [])
        x=subprocess.run(['python3',S+'swarm/tool/exe.py',K,d+'/s',R+'cc/new',d+'/in.txt']+N,capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout
        if not re.search(r'(?m)^EQUAL %s thin \d+ bytes \d+ relocations %s$'%(a,re.escape(n)),x): return 'exe.py: '+(x.strip().split('\n') or [''])[0][:200]
        with open(d+'/hand.tsv','w') as f:
            f.write('owner\told\tnew\ttarget\n%s\t%s\t%s\t%s\n'%(a,own[a][1],n,p))
            for h,(_,m) in H.items(): f.write('%s\t-\t%s\t%s\n'%(a,m,h))
        y=subprocess.run(['python3',S+'swarm/tool/copiesonly.py',d+'/in.txt',W,R+'e',R+'cc/new',R+'cc/new','-','-','--tables',W,'--hand',d+'/hand.tsv','--retail']+(['--self',A] if os.path.exists(A) else []),capture_output=True,text=True,stdin=subprocess.DEVNULL,cwd=W).stdout
        if not re.search(r'(?m)^%s\tEQUAL\tunwind block of %s, \d+ bytes, reached from its function at %s$'%(a,re.escape(n),p),y): return 'copiesonly.py: '+next((l for l in y.split('\n') if l.startswith(a)),'no line')[:200]
    finally: shutil.rmtree(d)
if __name__=='__main__':
    bad=0
    for a in sys.argv[2:]:
        w=look(sys.argv[1],a); bad+=w is not None; print('UNW',a,'EQUAL' if w is None else 'STOP '+w)
    sys.exit(bool(bad) or len(sys.argv)<3)
