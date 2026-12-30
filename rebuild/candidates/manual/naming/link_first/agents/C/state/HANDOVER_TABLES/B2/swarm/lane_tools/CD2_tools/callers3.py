"""callers3.py KIT: the callers of every home the kit renames, from three sources: the objects of all landed rows (census cache: name and target), reloc_bindings.tsv, and Fable.exe (rel32 calls / jumps and
absolute words in code). Every caller that is a landed row must be in the kit or bind the new name already. The kit's own rows are the control: they must be found among the callers."""
import os,re,sys,struct,bisect,collections
S=os.environ['S']; L=os.environ['L']; K=sys.argv[1]; T=L+'/tree'; I=f'{L}/in/{K}/'; sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
kit=set(open(I+'rows.txt').read().split())|set(open(I+'MODEL.tsv').read().split()[1:]); H=[l.rstrip('\n').split('\t') for l in open(I+'HAND.tsv')][1:]
home={}                                                                      # address: (old names, new name)
for o,a,b,t in H:
    if a.startswith('$') or t in('00000000',''): continue
    home.setdefault(t,(set(),set())); home[t][0].add(a); home[t][1].add(b)
P,miss=CP.pairs(T,S+'/census/cache'); print('landed rows read',sum(1 for k in P if '#' not in k),'without census',len(miss)); sym={}
for l in open(T+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); sym[q[0]]=q[1]
ent=CP.catalog(T); A=sorted(int(a,16) for a in ent if re.fullmatch('[0-9a-f]{8}',a))
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; oh=pe+24+struct.unpack_from('<H',X,pe+20)[0]; _,vs,v,rs,rp=struct.unpack_from('<8s4I',X,oh); code=X[rp:rp+rs]; base=0x400000+v
want={int(t,16) for t in home}; call=collections.defaultdict(set)
for i in range(len(code)-5):
    if code[i] in(0xe8,0xe9):
        t=(base+i+5+struct.unpack_from('<i',code,i+1)[0])&0xffffffff
        if t in want: call[t].add(base+i)
for t in want:
    b=struct.pack('<I',t); i=code.find(b)
    while i>=0: call[t].add(base+i); i=code.find(b,i+1)
row=lambda a:'%08x'%A[bisect.bisect_right(A,a)-1]
bad=0; ctl=0
for t,(old,new) in sorted(home.items()):
    use=collections.defaultdict(set)
    for r,p in P.items():
        if '#' in r: continue
        for n,x in p:
            if x==t: use[r].add(n)
    ctl+=len(set(use)&kit)
    for r in sorted(set(use)-kit):
        w=use[r]-new
        if w: bad+=1; print('LATE CALLER',r,'of',t,'binds',' '.join(sorted(w))[:150],'| new',' '.join(sorted(new))[:90])
    ex=collections.defaultdict(list)
    for a in call[int(t,16)]: ex[row(a)].append('%08x'%a)
    for r in sorted(ex):
        if r!=t and r not in kit and r not in use: print('GAME CALLER without a binding',ex[r],'behind the start of landed row',r,(sym.get(r) or '')[:60],'of',t)
for l in open(T+'/rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] in home and q[0] not in home[q[1]][1]:
        w=set(re.findall('[0-9a-f]{8}',q[2] if len(q)>2 else ''))
        print('TABLE',q[1],q[0][:110],'witness',' '.join(sorted(w)),'' if w<=kit else 'WITNESS OUTSIDE')
print('callers3',K,'homes',len(home),'callers in the kit',ctl,'late callers',bad)
