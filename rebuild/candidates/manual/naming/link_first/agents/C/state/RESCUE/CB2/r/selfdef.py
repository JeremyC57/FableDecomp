# selfdef.py KIT.. (names below lanes/CB2/r, or folders with in.txt, HAND0.tsv, e/ROW.cpp, e/ROW.obj): homes whose name step 6b reads as a NEW self (row without a self_symbols line at HEAD, or renamed by the kit)
# and that another object defines too (landed rows: orphan_check.py --symbols; rows of the kit: their trial objects). Prints home kind, definers and their kind. A strong home beside any other definer stops 6b.
import sys,re,os,struct,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/r/'; LTr='tools/decomp_pipeline/linux_lane/lane_tools'
def kinds(p):
    if not os.path.exists(p): return {}
    d=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=symp+nsym*18; own={}; sel={}; i=0
    ch=[struct.unpack_from('<I',d,20+opt+k*40+36)[0] for k in range(nsec)]
    while i<nsym:
        o=symp+i*18; r=d[o:o+8]; v,sec,typ,cls,na=struct.unpack_from('<IhHBB',d,o+8)
        if r[:4]==b'\0\0\0\0': q=st+struct.unpack_from('<I',r,4)[0]; n=d[q:d.index(b'\0',q)].decode('latin1')
        else: n=r.rstrip(b'\0').decode('latin1')
        if cls==3 and na and sec>0 and v==0: sel.setdefault(sec,d[o+18+14])
        if cls==2 and sec>0: own[n]=sec
        i+=1+na
    return {n:('pickany' if ch[s-1]&0x1000 and sel.get(s,2)!=1 else 'strong') for n,s in own.items()}
hs={}
for l in subprocess.run(['git','show','HEAD:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True,errors='replace').stdout.splitlines()[1:]:
    q=l.split('\t'); hs[q[0]]=q[1]
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); ent[kv.get('Address','').lower()]=kv
for K in sys.argv[1:]:
    R=(K if '/' in K else L+K).rstrip('/')+'/'; rows=open(R+'in.txt').read().split(); N={}; T={}; P={}
    sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
    N.update({_a:_n for _a,(_o,_n) in hand0.own(R).items()})
    for a in rows:
        t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'^// Leaf:\s*(\S+)',t,re.M); T[a]=t
        c=[l for l in t.splitlines() if l.strip() and not l.strip().startswith('//')]; p=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
        if p: P[a]=p[1]
        if a not in N and a not in hs: N[a]=m[1] if m else ''
    if os.path.exists(R+'try.out'):   # texts without a Leaf line: the name of the proven function
        E=dict(re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',open(R+'try.out',errors='replace').read()))
        for a in N: N[a]=N[a] if '@' in N[a] else E.get(a,'')
    X=R+'selfdef'; shutil.rmtree(X,ignore_errors=True); os.makedirs(X); Q={a:n for a,n in N.items() if '@' in n and '?A0x' not in n}; bad=[a for a,n in N.items() if '@' not in n and not ((n or '').startswith('_$E') or '// Leaf: _$E' in open(R+'e/%s.cpp'%a,errors='replace').read())]   # _$E: a static's atexit destructor, a name of its own file
    open(X+'/sym.txt','w').write('\n'.join(sorted(set(Q.values())))+'\n')
    r=subprocess.run(['nice','-n','15','python3',LTr+'/coordinator/kit/orphan_check.py','--symbols',X+'/sym.txt',X,X,'-','-']+sorted(rows),capture_output=True,text=True,env=dict(os.environ,ORPHAN_JOBS='1'))
    D={}
    if r.returncode or not os.path.exists(X+'/ORPHANS.tsv'): print(K,'CENSUS FAILED',(r.stdout+r.stderr)[-400:]); continue
    for l in open(X+'/ORPHANS.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if q[2]=='defines': D.setdefault(q[0],set()).add(q[1])
    import functools
    @functools.lru_cache(None)
    def U(a):   # the row whose file holds a (landed thin rows too)
        if a in P: return U(P[a]) if P[a]!=a else a
        if a in T: return a
        try: c=[l for l in open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1').read().splitlines() if l.strip() and not l.strip().startswith('//')]
        except (KeyError,OSError): return a
        m=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
        return U(m[1]) if m else a
    KO={a:kinds(R+'e/%s.obj'%(P[a] if a in P and P[a] in T else a)) for a in rows}; n=0
    for a,s in sorted(Q.items()):
        hk=KO[a].get(s,'?'); W=[(x,'kit',KO[x][s]) for x in rows if x!=a and s in KO[x] and U(x)!=U(a)]
        O=[x for x in sorted(D.get(s,())) if U(x)!=U(a)]
        if not W and not O: continue
        if hk=='pickany' and not any(k=='strong' for _,_,k in W): 
            print(K,a,'pickany',len(W),'in the kit',len(O),'landed',' '.join(O[:6]),s[:90]); continue
        n+=1; print(K,a,'** %s **'%hk,'hasline' if a in hs else 'no line',' '.join('%s:%s'%(x,k) for x,_,k in W),'landed:',' '.join(O),s[:130])
    print(K,'new selves',len(Q),'strong homes beside another definer',n,'no name',bad)
