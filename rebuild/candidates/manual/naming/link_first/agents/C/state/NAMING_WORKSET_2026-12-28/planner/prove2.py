"""prove2.py: reads the inputs and ORDER.tsv, KIT_FILES.tsv, KIT_ITEMS.tsv, LATER.tsv afresh and proves the order. Exit 1 on a fault."""
from conf import *
bad=0
def say(t,b):
    global bad;b=list(b);bad+=len(b);print(('ok   ' if not b else 'FAIL ')+t,len(b),b[:8] if b else '')
D={};tw=[]
for g in N_GLOB:
    for f in sorted(glob.glob(g)):
        for d in jl(f):
            if d['a'] in D:tw.append(d['a'])
            D[d['a']]=d
say('N address answered twice in the inputs',tw)
WA={l.split('\t')[0] for l in open(W_ALL)};ans=set()
for g,_ in W_SRC:
    for f in glob.glob(g):ans|={d['row'] for d in jl(f) if 'row' in d}
WA|=ans
R=lambda f:[l.split('\t') for l in open(ORD+f).read().split('\n')[1:] if l]
O=R('ORDER.tsv');K={r[2]:r for r in O};F=C.defaultdict(dict)
for k,f,h in R('KIT_FILES.tsv'):F[k][f]=h
IT=C.defaultdict(list);HU=C.defaultdict(list)
for k,t,a in R('KIT_ITEMS.tsv'):(HU if t.startswith('hunk') else IT)[(t,a)].append(k)
L={(r[0][0],r[1]) for r in R('LATER.tsv')}
need={k:set() if r[13]=='-' else set(r[13].split(', ')) for k,r in K.items()}
print(len(D),'N addresses,',len(WA),'W rows,',len(K),'kits,',len({f for k in F for f in F[k]}),'files,',len(L),'lines in LATER')
say('kit named twice in ORDER',[k for k,n in C.Counter(r[2] for r in O).items() if n>1])
say('kit name longer than 16 characters',[k for k in K if len(k)>16])
for t,S0 in(('N',set(D)),('W',WA)):
    say(t+' neither in a kit nor in LATER',[a for a in S0 if (t,a) not in IT and (t,a) not in L])
    say(t+' in two kits, or in a kit and in LATER',[a for (q,a),k in IT.items() if q==t and (len(k)>1 or (t,a) in L)])
    S0=S0|({a for a,x in DECIDED.items() if 'b' in x} if t=='W' else set())          # rows that main added (conf.DECIDED)
    say(t+' in the plan but not in the inputs',[a for (q,a) in list(IT)+[x for x in L] if q==t and a not in S0 and (q,a) in IT])
    inK=sum(q==t for q,_ in IT);inL=len({a for q,a in L if q==t and a in S0});print('     %s: %d in kits + %d in LATER = %d of %d'%(t,inK,inL,inK+inL,len(S0)));say(t+' total differs from the inputs',[] if inK+inL==len(S0) else [(inK,inL,len(S0))])
say('hunk item in two kits',[a for a,k in HU.items() if len(k)>1])
c1=C.Counter(a for r in O for a in r[4].split(',') if a!='-');c2=C.Counter(a for r in O for a in r[5].split(',') if a!='-')
say('ORDER.tsv and KIT_ITEMS.tsv differ',(set(c1)^{a for t,a in IT if t=='N'})|(set(c2)^{a for t,a in IT if t=='W'})|{a for a,n in list(c1.items())+list(c2.items()) if n>1})
say('needed kit that does not exist',[(k,n) for k in need for n in need[k] if n not in K])
anc={}
def up(k,path=()):
    if k in path:raise SystemExit('FAIL circle '+' '.join(path+(k,)))
    if k not in anc:anc[k]=set().union(*[{n}|up(n,path+(k,)) for n in need[k]]) if need[k] else set()
    return anc[k]
for k in K:up(k)
print('ok   needs have no circle')
say('needed kit with a later number',[(k,n) for k in need for n in need[k] if int(K[n][0])>=int(K[k][0])])
own=C.defaultdict(list);jo=C.defaultdict(list)
for k in F:
    for f,h in F[k].items():(jo if h.startswith('joins') else own)[f].append(k)
o2=lambda a,b:a in anc[b] or b in anc[a]
say('changed file in two kits without an order',[(f,a,b) for f,v in own.items() for i,a in enumerate(v) for b in v[i+1:] if not o2(a,b)])
say('thin row that one kit changes and another takes along unedited, without an order',[(f,a,b) for f,v in jo.items() for a in v for b in own.get(f,()) if not o2(a,b)])
db=[f for f,v in own.items() if len(v)>1];print('     changed files in more than one kit, all with an order:',len(db),'of them headers:',[(f.split('/')[-1],own[f]) for f in db if '/include/' in f])
print('     thin rows that join two kits unedited (no change, only compiled twice):',sum(len(v)>1 for v in jo.values()))
say('listed file that is neither in the tree nor new nor made',[(k,f) for k in F for f,h in F[k].items() if not os.path.exists(W+f) and h!='new' and not os.path.exists(ORD+'ready/'+f)])
FIX={k for k,r in K.items() if r[3] in('open kit','header switches')};w={a:k[0] for (t,a),k in IT.items() if t=='N'};ww={a:k[0] for (t,a),k in IT.items() if t=='W'}
say('file of an N edit that its kit does not list',[(a,e['f']) for a in w if w[a] not in FIX for e in D[a]['edits'] if e['f']!=DN and e['f'] not in F[w[a]]])
say('changed header of N that its kit does not list',[(a,h) for a in w if w[a] not in FIX for h in D[a]['hdr'] if h not in F[w[a]] and 'SizeDeletingDtor' not in h])
SX,_=index();T=thin()
for t,h in R('NEWTHIN.tsv'):T.setdefault(t,[]).append(h)
import stage;ck=stage.catkits();say('changed flag that no kit holds',ck.get(None,[]));print('     changed flags:',sum(map(len,ck.values())),'in',len(ck),'kits')
say('W row whose own source or host is not in its kit',[r for r in ww if not({SX.get(r)}|{SX.get(h) for h in T.get(r,())})&{f for f,h in F[ww[r]].items() if not h.startswith('joins')} and r in SX])
AP={l.split('\t')[0]:l.split('\t') for l in open(ORD+'APPLY.tsv').read().split('\n')[1:] if l}
b=[]
for t,h in R('NEWTHIN.tsv'):
    for f,k in((SX.get(h),K2) for K2 in own.get(SX.get(t),())):
        if f in own and not set(own[f])&(anc[k]|{k}):
            p_=stage.source(k,SX[t])                                             # a row in two kits is thin only from the kit whose text includes the host
            if p_ is None or os.path.basename(f) in rd(p_):b.append((t,h,k,own[f]))
say('row that its draft makes thin, but the host changes in a kit that is not before it',b)
say('W source with a draft that no kit holds',[f for f,x in AP.items() if x[1] not in('n','hdr') and f not in own])
hk={f for k in F if K[k][3]=='header switches' for f in F[k]}
pend=sum(r[0]=='W' and r[3].startswith('PENDING') for r in R('LATER.tsv'));lone=[l.split('\t')[0] for l in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:] if l and l.split('\t')[2]!='unchanged' and 'rebuild/include/'+l.split('\t')[0] not in own]
if pend and lone:print('WAITS header of hdr/ that no kit holds; %d W rows have no answer yet, so it may belong to one of them (a fault once nothing is pending):'%pend,lone)
else:say('header of hdr/ that no kit holds',lone)
NEW=C.defaultdict(set)
for l in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2]!='unchanged':
        for x in q[3].split(','):
            if x!='-' and not x.endswith('_H'):NEW[x].add('rebuild/include/'+q[0])
        if q[1]=='yes':NEW[q[0].split('/')[-1]].add('rebuild/include/'+q[0])
b=[]
for k in F:
    if k in FIX:continue
    for f,h in F[k].items():
        if h=='edit' and '/src/' in f and AP.get(f,['','n'])[1]!='n':
            p=ORD+'ready_kit/%s/%s'%(k,f);p=p if os.path.exists(p) else ORD+'ready/'+f
            for x in set(re.findall(r'\bFABLE_\w+\b|\b\w+\.(?:h|inl)\b',rd(p)))&set(NEW):
                if not all(any(g in F[a] for a in anc[k]|{k}) for g in NEW[x]):b.append((k,f.split('/')[-1],x))
say('source that uses a new switch or new header which no earlier kit brings',b)
nb=[];hf={'rebuild/include/'+l.split('\t')[0] for l in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:] if l and l.split('\t')[2]!='unchanged'}
for f,x,st,sup,_ in R('NHDR.tsv'):
    for k in own.get(f,()):
        if k in FIX:continue
        g=[sup] if st=='fixed kit' and sup in K else own.get(sup,[]) if st=='header' and sup in hf else [k]
        if not set(g)&(anc[k]|{k}):nb.append((k,f.split('/')[-1],x,sup))
say('naming patch that turns on a switch which no earlier kit brings',nb)
say('N address whose need is built later',[(a,n) for a in w for n in D[a]['needs'] if n in w and w[n]!=w[a] and w[n] not in anc[w[a]]])
say('N address whose needed kit is not before it',[(a,n) for a in w for n in D[a]['needs'] if n in K and n!=w[a] and n not in anc[w[a]]])
for g in TOGETHER:
    k={q for (t,a),v in list(IT.items())+list(HU.items()) if a in g.split() for q in v if q not in FIX}
    if len(k)>1:say('TOGETHER group in more than one kit: '+g,k)
hs={l.split('\t')[0]:l.split('\t')[2] for l in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:] if l};say('header in a header kit that is not off by default',[(k,f) for k in F if k.startswith('C_WHDR') for f in F[k] if hs.get(f[len('rebuild/include/'):])!='yes'])
print('     N needs on an address of LATER:',[(a,n) for a in w for n in D[a]['needs'] if ('N',n) in L][:12])
print('RESULT','all proved' if not bad else '%d faults'%bad);sys.exit(bool(bad))
