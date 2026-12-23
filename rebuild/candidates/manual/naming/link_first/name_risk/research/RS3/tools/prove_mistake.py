"""prove.py on 12 texts with a deliberate mistake (two virtual functions swapped, one left out, one renamed, a changed constant): every one must come out as `hand`"""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
import prove as p,random,re
random.seed(9); ok=[q['row'] for q in p.R(p.ME+'PROVEN.tsv') if q['verdict']=='proven' and 'slot 18' in p.PL[q['row']].get('new','')+'' or q['verdict']=='proven' and p.PL[q['row']].get('new','').count('// slot ')>6]
n=0;tot=0;C_={}
def intro_(L,k):
    j=k
    while j>0 and not re.match(r'\s*(class|struct)\b[^;]*\{?\s*(public:)?\s*(//.*)?$',L[j]): j-=1
    return ':' not in L[j].replace('public:','').split('//')[0].split('{')[0]
for i,o in enumerate(random.sample(ok,len(ok))):
    t=p.PL[o]['new']; L=t.split('\n'); v=[k for k,l in enumerate(L) if re.match(r'\s*virtual .*;\s*// slot \d+',l) and '~' not in l and '= 0' not in l]
    kind=('swap','drop','rename')[i%3]; v2=[k for k in v[:-1] if k+1 in v]
    if kind=='swap':                                              # only where the class introduces the functions: overrides keep the base's order
        intro=[k for k in v2 if not re.search(r'class|struct',L[k]) and intro_(L,k)]
        if not intro: continue
        k=intro[0]; L[k],L[k+1]=L[k+1],L[k]
    elif not v: continue
    elif kind=='drop': del L[v[0]]; kind='drop '+str(v[0])
    else: k=v[-1]; L[k]=re.sub(r'(\w+)(\()',r'\1X\2',L[k],count=1); kind='rename'
    done=C_.setdefault(kind.split()[0],0)
    if done>=(5 if kind=='swap' else 3): continue
    C_[kind.split()[0]]+=1
    r=dict(p.PL[o]); r['new']='\n'.join(L); r['src']='x/mistake_%s.cpp'%o; ob=p.ME+'rows/'+o+'.obj'; keep=open(ob,'rb').read() if p.os.path.exists(ob) else None
    q=p.prove(o,r); tot+=1; n+=q['verdict']=='hand'; print(o,kind,q['verdict'],q['why'][:140])
    p.os.unlink(p.ME+'rows/mistake_%s.cpp'%o)
    if keep: open(ob,'wb').write(keep)
print(n,'of',tot,'found')
