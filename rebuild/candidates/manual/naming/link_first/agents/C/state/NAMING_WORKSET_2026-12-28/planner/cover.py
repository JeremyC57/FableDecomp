"""cover.py: which lines of HOW.tsv does a compiled text of the file fulfil?"""
from engine import *
WKIT={l.split('\t')[2].strip() for l in open(ORD+'KIT_ITEMS.tsv') if '\tW\t' in l};PARTLY={r for r,_ in ()}
WALL=collections.Counter(l.split('\t')[0] for l in open(Q.W_ALL))
def how(states=('how','check','not applicable','auto')):
    """file -> [(address, state, what)]; state auto (done by an earlier run) counts as how"""
    H=collections.defaultdict(list)
    for l in open(ORD+'HOW.tsv',errors='surrogateescape').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[2] in states:H[q[0]].append((q[1],q[2],re.sub(r'   \[(?:done, proved by compile|script): .*\]$','',q[3])))
    FLT={}
    if os.path.exists(ORD+'tc/FAULTS.tsv'):
        for l in open(ORD+'tc/FAULTS.tsv',errors='surrogateescape').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>5 and q[1] in SXF and SXF[q[1]] not in FLT:FLT[SXF[q[1]]]=q[0]+': '+q[5][:200]
    for f,w in FLT.items():H[f].append(('-','fault',w))
    for a,d in D.items():                                                       # edits that ready/ holds already: a new text must not lose them
        if a in DEC:
            for f in {e['f'] for e in d['edits']}:
                if f in H and '/src/' in f and not any(l[0]==a for l in H[f]):H[f].append((a,'applied','an edit that stands in ready/'))
    return H
_hk={}
def hunk(what,a):
    """(name on the // Leaf: line of the kit's hunk for this row or None,) for a line about a hunk that no longer applies"""
    m=re.search(r'does not apply on today.s tree .*make it anew from (\S+)',what)
    if not m:return None
    if (m[1],a) not in _hk:
        P=Q.rd(m[1]) if os.path.exists(m[1]) else '';i=P.find('_%s.cpp'%a);nm=None
        if i>0:
            j=P.find('\ndiff ',i);z=re.search(r'(?m)^[+ ]// Leaf:\s*(\S+)',P[i:j if j>0 else len(P)]);nm=z and z[1]
        _hk[m[1],a]=(nm,)
    return _hk[m[1],a]
def good(a,r):return isinstance(r,dict) and r['own']=='equal' and (a not in DEC or r['ownname'] and (ge(r['ownname'])==ge(DEC[a]) or mk(r['ownname'])==mk(DEC[a])))
def misfit(r):return sorted({(x,sn) for x,sn in r['calls'] if fits(x,sn) is False})
def one(a,r,A,st,what,base=None):
    """(True, proof) / (False, reason)"""
    if not isinstance(r,dict):return False,r
    if r['own']!='equal':return False,'own bytes '+r['own'].lower()
    if a in DEC and not good(a,r):return (False,'the object names it %s'%str(r['ownname'])[:120])
    if a in WKIT and r['wrong'] and len(r['wrong'])>=WALL.get(a,0) or len(r['wrong'])>WALL.get(a,0):return False,'%d wrong used copies (today %d): %s'%(len(r['wrong']),WALL.get(a,0),r['wrong'][0][0]+' '+r['wrong'][0][1][:80])
    if what.startswith('W ('):return (not r['wrong'],'no wrong used copy' if not r['wrong'] else 'wrong used copy '+r['wrong'][0][0]+' '+r['wrong'][0][1][:80])
    if A=='-' or A==a:
        m=misfit(r)
        if A==a and a not in DEC:
            h=hunk(what,a)
            if not h:return False,'no decided name'
            if m:return False,'calls %s %s'%m[0]
            if h[0]:return (True,'own bytes equal under the name of the kit') if r['ownname']==h[0] else (False,'the object names it %s, the kit %s'%(str(r['ownname'])[:100],h[0][:100]))
            if r['unk']:return False,'names without a home: '+', '.join(sorted(r['unk']))[:120]
            return (True,'own bytes equal; every name in the object has a home (the row was written again since the kit)') if str(r['ownname'])[:1] in'?@_' else (False,'no own name')
        if A=='-' and (m or r['wrong']):return False,('%s called %s'%m[0])[:160] if m else 'wrong used copy '+r['wrong'][0][0]
        return True,'own bytes equal under the decided name'
    if A not in DEC:return False,'address without a decided name'
    R=DEC[A];S0=sorted({sn for x,sn in r['calls'] if x==A});bad=[sn for sn in S0 if fits(A,sn) is False]
    if bad:return False,'calls it %s'%bad[0][:140]
    if S0:return True,'every call and reference to it has the decided name'
    o=[n for n in r['old'] if A in OLD[n]]
    if o:return False,'the object still holds the old name %s'%o[0][:140]
    if any(ge(n)==ge(R) or mk(n)==mk(R) for n in r['syms']):return True,'the object uses the decided name'
    if any(w[0]==A for w in r['wrong']):return False,'wrong used copy of it'
    k=[n for n in r['unk'] if A in n]                                          # a stand-in that carries the address
    if k:return False,'unknown name %s'%k[0][:140]
    if not r['unk']:return True,'the object refers to it no more: every name in it has a home, no old name is left'
    return False,'not referred to under a known name; unknown names: '+', '.join(sorted(r['unk']))[:160]
def cover(f,r,H):
    a=Q.fa(f);return [(l,*one(a,r,*l)) for l in H.get(f,())]
def score(f,r,H):
    """how many lines of the file are fulfilled; None: not usable"""
    if not isinstance(r,dict) or r['own']!='equal':return None
    return sum(k for _,k,_ in cover(f,r,H))-0.01*len(misfit(r))-0.1*len(r['wrong'])
