"""mk.py SRCDIR OUTKIT OUTHAND : KIT.tsv / HAND.tsv lines from measured objects. For every SRCDIR/<addr>.cpp: HEAD's text and the new text are graded with g3.sh in wt3 (headers there must hold the kit's edits), the leaf's changed
relocation pairs are read with reldiff.py, and each callee's address comes from reloc_bindings (old spelling with this owner) or self_symbols (new spelling). Unresolved pairs are printed."""
import sys,os,glob,subprocess,re,collections
NA=lambda s:re.sub(r"\?A0x[0-9a-f]{8}","?A0x",s)
R='LANEROOT/p9_b6/'; W=R+'wt3'; src,ok,oh=sys.argv[1:4]
os.environ['W']=W
def sh(c):
    r=subprocess.run(c,capture_output=True,text=True,cwd=R)
    if r.returncode and 'reldiff.py' in ' '.join(c): sys.exit('reldiff failed: '+(r.stderr or r.stdout)[-300:])
    return r
bind=collections.defaultdict(set); own={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>1: bind[NA(q[0])].add(q[1])
selfs={}; bysym=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>1: selfs[q[0]]=q[1]; bysym[NA(q[1])].add(q[0])
kit=collections.OrderedDict(); hand=[]; same=[]; bad=[]; newself={}
P=[]
for f in sorted(glob.glob(src+'/*.cpp')):
    a=os.path.basename(f)[:-4]; g=sh(['git','-C',W,'ls-files',f'rebuild/src/compiled/*_{a}.cpp']).stdout.split()[0]
    os.makedirs(R+'try/mk',exist_ok=True); h=R+f'try/mk/{a}.h.cpp'; open(h,'w').write(sh(['git','-C',W,'show','HEAD:'+g]).stdout)
    r1=sh(['bash','w2/v/g3.sh',h,a]).stdout; o1=R+f'try/mk/{a}.h.obj'; sh(['cp',f'try/g3_{a}/{a}.obj',o1])
    fx=re.search(r'^// Flags:(.*)',open(f).read(),re.M); r2=sh(['bash','w2/v/g3.sh',f,a]+(fx[1].split() if fx else [])).stdout; o2=R+f'try/mk/{a}.n.obj'; sh(['cp',f'try/g3_{a}/{a}.obj',o2])
    leaf=re.search(r'// Leaf: (\S+)',open(f).read())[1]; grade=(re.search(r'grade (\S+)',r2) or [0,'?'])[1]
    if 'MATCH' not in grade: bad.append(f'{a} new text grades {grade}')
    syms=[s for s in sh(['llvm-nm','--defined-only',o2]).stdout.split() if s.startswith(leaf)] ; full=leaf if leaf in syms else (syms[0] if len(set(syms))==1 else None)
    if not full: bad.append(f'{a} leaf {leaf[:60]} not found in its object'); continue
    NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
    d1=[l.split()[-1] for l in sh(['llvm-nm','--defined-only',o1]).stdout.splitlines()]; d1=[s for s in d1 if NA(s)==NA(selfs.get(a,'-'))] or [s for s in d1 if s==full]
    hl=re.search(r'// Leaf: (\S+)',open(h).read()); d1=d1 or ([s for s in dict.fromkeys(l.split()[-1] for l in sh(['llvm-nm','--defined-only',o1]).stdout.splitlines()) if hl and s.startswith((hl[1],'?'+hl[1]+'@'))] or [])   # no self line in the table: HEAD's own Leaf line
    if len(set(d1))!=1: bad.append(f'{a} HEAD self {selfs.get(a)} not found in its object'); continue
    P.append((a,o1,o2,full,d1[0])); newself[a]=full
for a,o1,o2,full,f1 in P:
    old=selfs.get(a)
    hand.append((a,f1,full,a))
    if NA(f1)==NA(full): same.append(a)
    else: kit[(a,full,'self')]=[a]
    for l in sh(['python3','tools/reldiff.py',o1,o2,f1,full]).stdout.splitlines():
        q=l.split('\t')
        if len(q)<2 or q[0]==q[1]: continue
        t=bind.get(NA(q[0])) or {x for x,n in newself.items() if NA(n)==NA(q[1])} or bysym.get(NA(q[1])) or bysym.get(NA(q[0])) or set()
        t2={x for x in t if NA(newself.get(x,''))==NA(q[1]) or NA(selfs.get(x) or '')==NA(q[1])} or t
        if len(t2)!=1: bad.append(f'{a} {q[0][:90]} -> {q[1][:90]} target {sorted(t2)}'); continue
        x=t2.pop(); kit.setdefault((x,q[1],'binder'),[]).append(a) if '@@3' not in q[1] and '@@1' not in q[1][-6:] else hand.append((a,q[0],q[1],x))
with open(ok,'w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for (x,s,k),o in sorted(kit.items(),key=lambda z:(z[0][2]!='self',z[0][0])): f.write(f'{x}\tB6\t{k}\t{k}\thand_port\t{s}\t{",".join(sorted(set(o)))}\t\n')
if hand: open(oh,'w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in hand))
print('rows',len(P),'kit lines',len(kit),'hand',len(hand)); print('SAMENAME',*same); print('\n'.join('BAD '+b for b in bad))
