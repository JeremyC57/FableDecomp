"""uncovered.py : coverage check (ANSWERS.md, 29 Dec 20:55). Every address with two or more names, from three sources (tracker NAMES.tsv split_*, the object census P.pkl, the self and
binding tables' self names), that is in none of: ADDR.tsv, second_names, late_names, taken, late, alist; and that the HAND lines of the prepared and running kits (t/hands.txt) do not bring to one name.
Writes uncovered.tsv."""
from grade import *
import dem
S_=S+'/'
A=[l.rstrip('\n').split('\t') for l in open('ADDR.tsv')][1:]; adr={a[0]:a[9] for a in A}
rd=lambda f,c: {w for l in open(f) for w in l.rstrip('\n').split('\t')[c].split()}
sec=rd('second_names.tsv',0)|rd('late_names.tsv',0)|rd('late.tsv',0); al=rd('alist.tsv',0)
NM={}
import json
for x,q in json.load(open(S_+'lanes/ahead/base.json')).items():      # the tracker's record of the head d5d3f82560 (29 December, 21:10)
    if q['status'].startswith('split'): NM[x]=[x,'','',q['status']]
P,_=pickle.load(open(S_+'lanes/ahead/P.pkl','rb'))
H=collections.defaultdict(list); kits=collections.defaultdict(set)
for p in open('t/hands.txt').read().split():
    m=[x for x in p.split('/') if re.match(r'(C_[A-Z0-9]+_\w+|L1_\w+|T_\w+|nm\w+|nt\w+)$',x)]; k=m[-1] if m else p.split('/')[-2]
    if k=='L1_one01' or 'bak_' in p: continue
    for l in open(p,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[0]) and re.fullmatch('[0-9a-f]{8}',q[3]): H[(q[0],nn(q[1]))].append((nn(q[2]),q[3],k)); kits[q[3]].add(k)
def new(row,s,t):
    s=nn(s); w=set()
    for _ in range(3):
        n=[x for x in H.get((row,s),()) if x[1]==t]
        if not n: break
        w.add(n[-1][2]); s=n[-1][0]
    return s,w
def names(sub):
    X=collections.defaultdict(lambda:collections.defaultdict(set))
    for a,v in P.items():
        if a.endswith('#self'):
            a=a[:-5]
            if v: X[a][new(a,v,a)[0] if sub else nn(v)].add(a)
        else:
            for s,t in v:
                if re.fullmatch('[0-9a-f]{8}',t or ''): X[t][new(a,s,t)[0] if sub else nn(s)].add(a)
    return X
X0=names(0); X1=names(1); two0={a for a,v in X0.items() if len(v)>1}; two1={a for a,v in X1.items() if len(v)>1}
print('two names in the census of the base',len(two0),'after the running kits',len(two1),'| tracker split',len(NM))
unc=set(NM)-set(adr)-sec
one=[a for a in unc if a not in two0]; cured=[a for a in unc if a in two0 and a not in two1]; left=[a for a in unc if a in two1]
print('split in the tracker and not in the plan',len(unc),': one name now',len(one),', cured by a running kit',len(cured),', still two',len(left))
extra=sorted(two1-set(adr)-sec-set(NM)); print('two names in the census, tracker does not say split, not in the plan',len(extra))
pickle.dump((sorted(one),sorted(cured),sorted(left),extra,{a:{s:sorted(r) for s,r in X1[a].items()} for a in left+extra}),open('t/unc.pkl','wb'))
print(collections.Counter(NM[a][3] for a in left)); print('of the left in alist',len(set(left)&al), 'code',len([a for a in left if a<'0120f000']))
for a in left[:12]+extra[:12]: print(a,{s[:80]:len(r) for s,r in X1[a].items()})
# ---- the list
one_,cu,le,ex,X=pickle.load(open('t/unc.pkl','rb'))
def ge(v): return len({re.sub(r'^\?\?_[GE]','??_',s) for s in v})==1      # ??_G / ??_E of one class: the linker's alias, no second name
ex=[a for a in ex if not ge(X[a])]; le2=[a for a in le if not ge(X[a])]
with open('uncovered.tsv','w') as f:
    KR_=collections.defaultdict(set); [KR_[r].add(z[9]) for z in A for r in z[5].split()]; f.write('address\ttracker at d5d3f82560\tnames after the running kits (rows)\tC_ONE kits with one of its rows\n')
    for a in sorted(set(le2)|set(ex)): f.write('%s\t%s\t%s\n'%(a,NM[a][3] if a in NM else '-',' | '.join('%s (%s)'%(s,' '.join(r[:6])+(' +%d'%(len(r)-6) if len(r)>6 else '')) for s,r in sorted(X[a].items(),key=lambda z:-len(z[1])))+'\t'+(' '.join(sorted({k for r in X[a].values() for q in r for k in KR_.get(q,())}-{'-'})) or '-')))
print('left without the _G/_E pairs',len(le2),'+',len(ex)); a='0043e060'; print(a in le,a in cu,a in one_,a in adr,a in sec,dict(X1[a]))
kk=collections.Counter()
def who(a):
    w=set()
    for s,r in X0[a].items():
        for q in r:
            for z in H.get((q,s),()):
                if z[1]==a: w.add(z[2])
    return w
WH={a:who(a) for a in cu}
for a in cu: kk[' '.join(sorted(WH[a]))]+=1
print('0043e060',WH['0043e060'])
c1=collections.Counter(k for a in cu for k in WH[a]); print(c1.most_common(80))
pickle.dump(WH,open('t/wh.pkl','wb'))
