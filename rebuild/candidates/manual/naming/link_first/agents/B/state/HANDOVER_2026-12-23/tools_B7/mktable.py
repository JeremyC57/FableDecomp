# mktable.py KDIR : table.py for the self lines of HAND.tsv: module and name from the demangled symbol, evidence from the PDB name sets
import sys,re,subprocess
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; G='REPO/ghidra_out/'
N=[(q[0],q[2],q[1]) for q in (l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l) if q[0]==q[3] and q[1]!=q[2]]
P={}
for f,n in (('egor_pdb_names','Ego_r.pdb'),('fablewin_pdb_names','FableWin.pdb'),('egod_carved_names','Ego_d')):
    t=set(x for l in open(G+f+'.tsv',errors='replace') for x in l.rstrip('\n').split('\t')); P[n]=t
def dm(s): 
    o=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',s],capture_output=True,text=True).stdout.strip().split('\n'); return o[-1]
def split(d):
    # cut the parameter list, then the last :: at depth 0
    dep=0; cut=None; i=0
    d=re.sub(r'\b(class|struct|enum) ','',d)
    m=re.search(r'operator(\(\)|<<|>>|->|<=|>=|<|>|\[\]|[^\w\s(]+)',d); prot=m.span() if m else (-1,-1)
    last=0
    while i<len(d):
        if i==prot[0]: i=prot[1]; continue
        c=d[i]
        if c in '<': dep+=1
        elif c=='>': dep-=1
        elif c=='(' and dep==0: cut=i; break
        elif d[i:i+2]=='::' and dep==0: last=i+2; i+=1
        i+=1
    q=d[:cut]; return q[:max(0,last-2)],q[last:]
def short(d):
    for w in (', std::allocator<',', std::less<',', std::_Select1st<'):
        while w in d:
            i=d.index(w); j=i+len(w); n=1
            while n: n+={'<':1,'>':-1}.get(d[j],0); j+=1
            d=d[:i]+d[j:]
    return re.sub(r'\*const\b','* const',d.replace(' *','*'))
T=[]
for a,s,o in N:
    pd=[n for n in P if s in P[n]]; d=dm(s); m,n=split(d); m=short(m); n=short(n); leaf=re.sub(r'<.*','',m).split('::')[-1]; b=re.sub(r'<.*','',n); n=b if b in(leaf,'~'+leaf) else n.replace("scalar deleting dtor","scalar deleting destructor").replace("vector deleting dtor","vector deleting destructor")
    T.append((a,m or 'global',n,(' and '.join(pd)+(' (one PDB)' if len(pd)==1 else '')) if pd else 'the shared STLport instance on the element type of its callers', None if pd else 'one-source:caller-binding'))
    print(a,'|',m,'|',n,'|',T[-1][3][:40])
open(K+'table.py','w').write('T=['+',\n'.join(repr(t) for t in T)+']\nWHY={}\n')
