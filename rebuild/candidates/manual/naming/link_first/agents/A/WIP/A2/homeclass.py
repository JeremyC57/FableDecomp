"""homeclass.py : RS4 group HOME_EQUAL, my rows: what shows that the function is inline (or written by the compiler) in retail. Writes $L/homeclass.tsv: address, class, detail, name.
T template function; G deleting destructor; S static of a container base; C compiler-generated in both PDBs (type records in $L/tpi_all_*.txt); I two builds took it from two objects; O one object only (look); N in no build"""
import os,re,sys,csv,subprocess,collections
S,L,W=os.environ['S'],os.environ['L'],os.environ['W']; os.chdir(W); sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit']; import obj_homes as OH
by,plain,names=OH.load(); mine=set(open(S+'/p7_inflight/ED2.txt').read().split()); self_={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); self_[q[0]]=q[1]
CG=collections.defaultdict(dict)
for b in ('Ego_r','FableWin'):
    c=''
    for l in open(L+'/tpi_all_%s.txt'%b,errors='replace'):
        if l.startswith('=='): c=l[3:].split(' size ')[0]; continue
        m=re.match(r'\s+(?:vt\+\w+ )?(\S+) (.*)\[(COMPGEN|user)\]',l)
        if m: CG[(c,m[1])].setdefault(b,[]).append((m[2].strip(),m[3]))
def und(n): return U.get(n,'')
R=[]
for l in open(S+'/research/RS4/EDITS.tsv'):
    e=l.rstrip('\n').split('\t')
    if e[0]!=(sys.argv[1] if len(sys.argv)>1 else 'HOME_EQUAL'): continue
    a=re.search(r'_([0-9a-f]{8})\.cpp',e[2])[1]; n=self_.get(a) or (re.search(r'\?\S+',e[3]) or ['?'])[0]
    if a in mine: R.append((a,n))
t=subprocess.run(['llvm-undname']+[n for _,n in R],capture_output=True,text=True).stdout.split('\n\n'); U={}
for b in t:
    x=b.strip().split('\n')
    if len(x)>=2: U[x[0]]=x[1]
out=[]
for a,n in R:
    u=und(n); k='N'; d=''
    v,o=OH.judge(n,by,plain,names)
    if n.startswith('??_G') or n.startswith('??_E'): k='G'
    elif re.match(r'\?\?\$|\?\?[0-9A-Z_]?\?\$|\?\w+@\?\$|\?\?\w{1,2}\?\$|\?\w+@\w+@\?\$',n) or re.search(r'^\?[^@]*@(\w+@)?\?\$',n): k='T'
    else:
        m=re.match(r'\?\?([014])(\w+)@(\w+@)*?@',n)
        if m and u:
            c=re.search(r'([\w:]+)::(~?\w+|operator=)\(',u)
            if c:
                key=(c[1],c[2]); r=[CG[key].get(b) for b in ('Ego_r','FableWin')]
                if all(r):
                    ps=u[u.rindex(c[0])+len(c[0]):]; ps=ps[:ps.rindex(')')].strip(); b_=c[1]       # the parameter list; only (), (void) or (const T &) can be the compiler's own
                    dflt=ps in('','void'); cp=re.fullmatch(r'(class|struct) %s const &'%re.escape(b_),ps) is not None
                    def f(L_):
                        z=[g for s,g in L_ if m[1]=='1' or (dflt and m[1]=='0' and s.endswith('()')) or (cp and re.search(r'\(const %s ?&\)$'%re.escape(b_),s))]
                        return bool(z) and all(x=='COMPGEN' for x in z)
                    if all(f(x) for x in r): k='C'; d='COMPGEN'
        if k=='N': k={'INLINE':'I','LOOK':'O','NONE':'N'}[v]; d='; '.join('%s: %s'%(b,','.join(sorted(s))) for b,s in sorted(o.items()))
    out.append((a,k,d,n))
open(L+'/homeclass_%s.tsv'%(sys.argv[1] if len(sys.argv)>1 else 'HOME_EQUAL'),'w').write('\n'.join('\t'.join(x) for x in out)+'\n'); print(collections.Counter(x[1] for x in out))
