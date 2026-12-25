# recs.py KIT: record lines of renamed rows: Module and candidate name that keep the old class, descriptive lines to delete; writes CATALOG_EDITS, ORACLE_EDITS, DESCRIPTIVE into in/KIT
import os,re,sys,subprocess
sys.path.insert(0,os.environ['N']); os.chdir(os.environ['W']); import census_pairs as CP; L=os.environ['L']; I=L+'/in/'+sys.argv[1]
ent=CP.catalog('.'); new={}
for l in open(I+'/HAND.tsv').read().splitlines()[1:]:
    c=l.split('\t')
    if c[0]==c[3]: new[c[0]]=(c[1],c[2])
f='rebuild/oracles/auto-re-candidates.tsv'
ls=open(f).read().splitlines(); hd=ls[0].split('\t'); C={re.sub('^0x','',l.split('\t')[0]).lower().zfill(8):dict(zip(hd,l.split('\t'))) for l in ls[1:]}
desc={}
for l in open('rebuild/oracles/descriptive_names.tsv'):
    c=l.rstrip('\n').split('\t'); desc.setdefault(c[0],[]).append(c)
def nm(n):          # any mangled name, through llvm-undname: (enclosing scope, qualified name without the argument list)
    x=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',n],capture_output=True,text=True).stdout.split('\n')[1]
    x=re.sub(r'\b(class|struct|enum|union) ','',x).replace('public: ','').replace('protected: ','').replace('private: ','').replace('virtual ','').strip()
    d=0; cut=len(x); last=-1; k=0
    if x.endswith(' const') : x=x[:-6]
    # the argument list is the last parenthesis group at template depth 0
    e=len(x)-1; dep=0
    while e>=0:
        if x[e]==')': dep+=1
        elif x[e]=='(':
            dep-=1
            if dep==0: break
        e-=1
    q=x[:e] if e>0 else x
    if q.startswith('__'): q=q
    d=0; k=0
    while k<len(q)-1:
        if q[k]=='<' : d+=1
        elif q[k]=='>' : d-=1
        elif q[k:k+2]=='::' and d==0: last=k
        k+=1
    c=q[:last] if last>0 else '_global'; q=q.replace("`scalar deleting dtor'","`scalar deleting destructor'")
    def sh(x):      # house form: no default allocator, `T*`
        while 1:
            y=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>(?=>)','',x)
            if y==x: return x.replace(' *','*').replace(' &','&')
            x=y
    return sh(c),sh(q)
ce,oe,de=[],[],[]
for r,(o,n) in new.items():
    cl,q=nm(n); M=ent[r].get('Module',''); c=C.get(r,{}).get('name','')
    if M.replace(' ','')!=cl.replace(' ',''): ce.append((r,'Module',M,cl))
    if c and c.replace(' ','')!=q.replace(' ',''): oe.append((r,'name',c,q))
for f,h,x in(('CATALOG_EDITS','address\tfield\told\tnew',ce),('ORACLE_EDITS','address\tfield\told\tnew',oe),):
    print('==',f); [print(*y,sep='\t') for y in x]
    if not x and os.path.exists(f'{I}/{f}.tsv'): os.remove(f'{I}/{f}.tsv'); print(f,'of an earlier run removed')   # an old file must not stay when the present names need no line
    if x: open(f'{I}/{f}.tsv','w').write(h+'\n'+''.join('\t'.join(y)+'\n' for y in x))
