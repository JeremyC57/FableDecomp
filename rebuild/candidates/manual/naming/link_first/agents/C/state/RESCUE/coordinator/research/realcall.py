"""realcall.py OUT.tsv: for every used copy that differs from its assumed home: which address does Fable.exe call there?
direct = the row's own function uses the copy: address from the census (read from Fable.exe at the row's own relocation).
via X  = another copy X in the object uses it: the references of X's home row, also read from Fable.exe."""
import glob,os,collections,sys,re
S='/tmp/claude-0/s/912842151751/scratchpad'; C=S+'/census/cache'
ent={}
for f in os.listdir(C):
    p=C+'/'+f; a=f[:8]; m=os.path.getmtime(p)
    if a not in ent or m>ent[a][0]: ent[a]=(m,p)
memo={}
def refs(a):
    if a not in memo:
        d={}; h=''
        if a in ent:
            for i,l in enumerate(open(ent[a][1],errors='replace').read().split('\n')):
                q=l.split('\t')
                if i==0: h=q[-1]
                elif len(q)>1: d.setdefault(q[0],set()).add(q[1].strip()[:8].lower())
        memo[a]=(h,d)
    return memo[a]
K={}
for D in ('leafrest','leaf1'):
    for p in glob.glob(S+'/research/gs/%s/part_[0-9][0-9].sel'%D):
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if q[0]=='SEL': K[(q[1],q[2],q[4])]=q[3]
home={}
for k in open(S+'/research/gs/leafhomes_new.tsv'):
    a,n=k.rstrip('\n').split('\t')[:2]; home.setdefault(n,set()).add(a)
for l in open(S+'/wt_coord/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]): home.setdefault(q[0],set()).add(q[1])
R=[]
for D in ('leafrest',):
    for p in glob.glob(S+'/research/gs/%s/part_[0-9][0-9].out'%D):
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if 'USED by' not in l or len(q)<5: continue
            r,h,size,n=q[0],q[1],q[2],q[-1]; H=set(h.split(',')); u=[x for x in q if x.startswith('USED by')][0][8:]
            leaf,d=refs(r); got=set(); how=set()
            if n in d: got|=d[n]; how.add('direct')
            else:
                for x in re.split(r', (?=\?|_|@)',u):
                    x=x.strip()
                    for hx in home.get(x,()):
                        dx=refs(hx)[1]
                        t=set().union(*dx.values()) if dx else set()
                        if t: how.add('via'); got|=(t&H) or {'other'}
            v='no answer' if not got else 'home' if got<=H else 'BOTH' if got&H else 'NOT HOME'
            R.append((v,'+'.join(sorted(how)),K.get((r,h,n),'?'),r,h,','.join(sorted(got)),size,n,u[:160]))
R.sort(); print(len(R)); c=collections.Counter((t[0],t[1],t[2]) for t in R); [print(v,*k) for k,v in c.most_common()]
open(sys.argv[1],'w').write('\n'.join('\t'.join(t) for t in R)+'\n')
