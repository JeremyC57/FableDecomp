"""grade.py: grade(row, h, n, r, WANT) -> (grade, notes). Grades:
 1 names only: the object is HEAD's object, byte for byte and place for place, all wanted names are there
 2 own function equal to Fable.exe with all wanted names; other functions of the object changed; every function that is new or changed and has a home equals Fable.exe there (bytes and targets are read)
 0 not done (reason)"""
from evalx import *
D=pickle.load(open(HERE+'dec.pkl','rb'))
for _l in open(HERE+'ADDR.tsv',encoding='utf-8'):                    # ADDR.tsv is newer than dec.pkl: its name counts
    _q=_l.rstrip('\n').split('\t')
    if len(_q)>9 and re.fullmatch('[0-9a-f]{8}',_q[0]): D.setdefault(_q[0],{'a':_q[0]})['right']=_q[2]
if os.path.exists(HERE+'choice.tsv'):                   # names chosen later (placeholders for double names, better evidence): address TAB name
    for l in open(HERE+'choice.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): D[q[0]]=dict(right=q[1],why='',conf='')
HOME=collections.defaultdict(set)
for a in ent:
    s=P.get(a+'#self','')
    if s: HOME[nn(s)].add(a)
for x,d in D.items():
    if x in ent: 
        o=nn(P.get(x+'#self','')); HOME[o].discard(x); HOME[nn(d['right'])].add(x)
def ge(s): return s.replace('??_E','??_G',1)
def copies(a,h,n,me):
    """functions of the object besides the own one: new or changed ones that differ from their home in Fable.exe; ones without a home"""
    q=lambda sm:{x[0]:(s[1],tuple(z[:2] for z in s[2])) for s in sm['secs'] if s[0].startswith('.text') for x in s[3] if x[0][:1] not in '$_' or x[0][:3]=='_$E'}
    A,B_=q(h),q(n); bad=[]; nohome=[]
    for s,v in B_.items():
        if s==me or s in A and A[s]==v: continue
        H=HOME.get(nn(s)) or HOME.get(ge(nn(s)))
        if not H: nohome.append(s); continue
        f=func(n,s); ok=False
        for x in H:
            e,refs=retail(x,f)
            if e: ok=True
        if not ok:
            used=any(z[2]==s for sec in n['secs'] for z in sec[2])
            bad.append(('used ' if used else 'unused ')+('changed ' if s in A else 'new ')+s)
    return bad,nohome
def newlocal(a,t):
    """classes with a shared header that the new text defines and HEAD's text does not (the build stops at them)"""
    q=lambda x:{z[0] for z in V.shared_header_redefinitions(x,[Path(W+'rebuild/include')])}
    return sorted(q(t)-q(text(W+src(a))))
def grade(a,h,n,r,WANT):
    if n is None or n['secs'] is None: return 0,'no object: '+(r or {}).get('why','')[:200]
    if r['own']!='equal': return 0,'own function '+str(r['own'])
    if r['left']: return 0,'old name left at '+' '.join(sorted({t for t,s in r['left']}))
    if not r['selfok']: return 0,'own name is '+str(r.get('self'))[:200]
    if r['other']:
        for t,o,s in r['other']:
            if s.startswith('__ehhandler$') and a in WANT and nn(s[12:])==nn(WANT[a]): continue
            w=D.get(t,{}).get('right') or P.get(t+'#self','')
            if nn(s)!=nn(w or '') : return 0,'another name for %s: %s'%(t,s[:120])
    if r['v'] in('NAME_ONLY','SAME'): return 1,''
    b,nh=copies(a,h,n,r['self'])
    if b: return 0,'copy differs from its home: '+' | '.join(b)[:3000]
    return 2,('no home for '+' '.join(nh)[:300]) if nh else ''
if __name__=='__main__':
    WANT={x:D[x]['right'] for x in REST if x in D}; H=pickle.load(open(HERE+'sum_head.pkl','rb')); N=pickle.load(open(HERE+'sum_l1.pkl','rb')); R=pickle.load(open(HERE+'ev_l1.pkl','rb'))
    G={a:grade(a,H[a],N[a],R[a],WANT) for a in R}; pickle.dump(G,open(HERE+'gr_l1.pkl','wb'))
    c=collections.Counter((g,re.sub(r'[0-9a-f]{8}.*|: .*','',w)) for g,w in G.values()); print(c.most_common(30)); 
    for a,(g,w) in list(G.items()):
        if 'copy differs' in w: print(a,w[:260])
    perA,_=pickle.load(open(HERE+'an3.pkl','rb')); c=collections.Counter()
    for x,(own,ex) in perA.items():
        g=[G.get(a,(0,))[0] for a in own]; c['stale table line only' if not own else 'all names-only' if all(q==1 for q in g) else 'all done, some with new template copies' if all(g) else 'open: %d row(s)'%min(3,sum(not q for q in g))]+=1
    print(c)
