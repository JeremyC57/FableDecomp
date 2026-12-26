# split67.py : C_AISTATE_6 (9 classes) / C_AISTATE_7 (8 classes): rows, old and new names, other bound names, claims
import re,glob,os,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_6/'; W=S+'wt_coord/'
K6='FireflyWander SmallBirdWander BirdFlyToFood ButterflyWander CleanWork CreatureGoUnderground CreatureIdleUnderground NymphFloatAround StayNearSchool CreatureSeekEnemyUnderground'.split()
cl={}
for l in open(R+'rows0.tsv'):
    q=l.rstrip('\n').split('\t'); cl[q[1]]=q[0]
for l in open(R+'beh.tsv'): q=l.split(); cl[q[1]]=q[0]
for f in ('alloc','ctor','getname'):
    for l in open(R+f+'.tsv'): q=l.split(); cl[q[1]]=q[0]
for a in open(R+'mech.txt').read().split(): assert a in cl or print('noclass',a)
SS={q[0]:q[1] for q in (l.split('\t') for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
bind=collections.defaultdict(dict)
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: bind[q[1]][q[0]]=q[2]
out={6:[],7:[]}
for a in sorted(cl):
    p=R+'e/%s.cpp'%a
    if not os.path.exists(p): print('no text',a,cl[a]); continue
    t=open(p).read(); m=re.search(r'(?m)^// Leaf:\s*(\S+)',t); new=m[1] if m else '?'
    h=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; m=re.search(r'(?m)^// Leaf:\s*(\S+)',open(h,encoding='latin-1').read()); old=SS.get(a) or (m[1] if m else '?')
    k=6 if cl[a] in K6 else 7; out[k].append((a,cl[a],old,new))
    oth=[n+'('+x+')' for n,x in bind[a].items() if n!=new]
    if old!=new or oth or new=='?': print(k,a,cl[a],old if old!=new else '=',new,'BOUND '+' '.join(oth) if oth else '')
for k in out: print(k,len(out[k])); open(R+'rows_%d.tsv'%k,'w').write(''.join('\t'.join(x)+'\n' for x in out[k]))
