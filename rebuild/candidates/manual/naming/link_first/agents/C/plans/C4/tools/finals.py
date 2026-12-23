#!/usr/bin/env python3
"""finals.py [SECONDS] [--test]: the trial compile of what is handed back. Every text that is proven and passes gates.py (result.json, onto.json, fold.json) is written to final/src/, the
edited shared headers to final/src/engine/ (opt-in blocks of fold.py and onto.py merged), needless casts taken out, and each row is compiled and checked once more there (prove.check).
-> tmp/finals.json {row: result}.   --test: a wrong target and a changed byte must be refused."""
import sys,time,shutil,difflib; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from prove import *
import gates as G
FN=T+'/final/src'
def J(n): return json.load(open(T+'/tmp/%s.json'%n))
def texts():
    R,O,F=J('result'),J('onto'),J('fold'); d={}
    for a,r in R.items():
        if r.get('text') and not G.gate(a,r['text'])[0]: d[a]=('respell',r)
    for a,r in O.items():
        if r['verdict']=='PROVEN': d[a]=('onto',r)
    for a,r in F.items():
        if r['verdict']=='PROVEN' and r.get('text') and not G.gate(a,r['text'])[0] and a not in d: r['done']=r['ids']; d[a]=('fold',r)
    return d
def headers():
    """fold's and onto's opt-in blocks in one copy of each header"""
    out={}
    for n in('fold','onto'):
        for p in sorted(glob.glob(T+'/tmp/%s/engine/*.h'%n)):
            k=os.path.basename(p); o=open(W+'/rebuild/include/engine/'+k,encoding='latin1').read().replace('\r\n','\n').split('\n'); new=open(p,encoding='latin1').read().split('\n')
            if '\n'.join(o)=='\n'.join(new): continue
            ins=[(i1,new[j1:j2]) for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,o,new,autojunk=False).get_opcodes() if tag!='equal' and (tag=='insert' or 1/0)]
            out.setdefault(k,[o,[]])[1].extend(z for z in ins if z not in out[k][1])
    r={}
    for k,(o,ins) in out.items():
        for i,z in sorted(ins,key=lambda q:-q[0]): o=o[:i]+z+o[i:]
        r[k]='\n'.join(o)
    return r
CK=r'(?:(?:class|struct|enum) )?'
def uncast(t):
    ty=lambda s: re.sub(r'\b(class|struct|enum)\b|\s+|\b\w+::','',s)
    t=re.sub(r'(?P<h>[\w:<>, ]+ (?:const )?\* ?(?:const )?(?P<v>\w+) = )\((?P<c>[^()]*\*[^()]*)\)&(?P=v)_;',lambda m: m['h']+'&'+m['v']+'_;' if ty(m['h'].rsplit('*',1)[0])==ty(m['c'].rsplit('*',1)[0]) else m[0],t)
    return t
def one(a,how,r):
    P=[p for p in PLN[a] if p['i'] in r['done']]; t=r['text']; q=None
    if how=='respell': P=[dict(p) for p in P]
    u=uncast(t)
    if u!=t:
        q=check(a,u,P,P,where=FN)
        if q['verdict']=='PROVEN' and okown(q): q['uncast']=1
        else: q=None
    if q is None: q=check(a,t,P,P,where=FN)
    q['how']=how; q['done']=r['done']; q['text']=q.get('text') or t; q['gate']=G.gate(a,q['text'])[0]; q['casts']=max(0,ncast(q['text'])-ncast(PL.text(ent,a))); q['base']='BaseOf_' in q['text'] and 'BaseOf_' not in PL.text(ent,a)
    return q
def ncast(t): return len(re.findall(r'\(\s*(?:const |class |struct )*[A-Z\w:<>, ]+[*&]+\s*(?:const)?\s*\)\s*[&*(\w]',re.sub(r'//.*','',t)))
def load():
    global PLN
    PLN=C.defaultdict(list)
    for p in tsv(T+'/tmp/plan.tsv'): PLN[p['row']].append(p)
def test():
    load(); D=texts(); d=T+'/tmp/deliberate'; os.makedirs(d,exist_ok=True); n=k=0; U={x['i']:x['home'] for x in tsv(T+'/tmp/decide.tsv')}; R=J('finals')
    for a,(how,r) in sorted(D.items()):
        if how!='respell' or n>=6: continue
        P=[p for p in PLN[a] if p['i'] in r['done']]; q=check(a,r['text'],P,P,where=d); assert q['verdict']=='PROVEN',(a,q['verdict'])
        for p in P:
            if p['side']!='use' or p['N'] in q['unseen']: continue
            f=dict(final()); h=U[p['i']]; other=next(x for x in f if x!=h and f[x].startswith('?') and f[x]!=f[h]); f[h],f[other]=f[other],f[h]      # the name belongs to another address
            q2=check(a,r['text'],P,P,fin=f,where=d); assert q2['verdict'] in('wrong target','worse'),(a,q2['verdict']); print('wrong target, row',a,'->',q2['verdict'],q2['note'][:130]); n+=1; break
    for a,(how,r) in sorted(D.items()):
        t=r['text']; m=[z for z in re.finditer(r'(?<=[ (,=-])([1-9])(?=[;),\]])',RS.blank(t))]
        if how!='respell' or not m or k>=12: continue
        z=m[-1]; t2=t[:z.start()]+'%d'%(int(z[1])+3)+t[z.end():]; P=[p for p in PLN[a] if p['i'] in r['done']]; q=check(a,t2,P,P,where=d); k+=1
        print('changed number, row',a,re.sub(r'\s+',' ',t2[max(0,z.start()-30):z.end()+6]),'->',q['verdict'],q.get('note','')[:70] if q['verdict']!='PROVEN' else '  <== NOT CAUGHT')
if __name__=='__main__':
    if '--test' in sys.argv: test(); sys.exit()
    load(); lim=float(sys.argv[1]) if sys.argv[1:] else 60; t0=time.time(); D=texts(); os.makedirs(FN+'/engine',exist_ok=True); HH=headers()
    for k,v in HH.items(): open(FN+'/engine/'+k,'w',encoding='latin1').write(v)
    for p in glob.glob(FN+'/engine/*.h'):
        if os.path.basename(p) not in HH: os.remove(p)
    R=J('finals') if os.path.exists(T+'/tmp/finals.json') else {}; hs=hash(tuple(sorted(HH.items())))
    import hashlib; sh=lambda how,r: hashlib.sha1((r['text']+(repr(sorted(HH.items())) if how!='respell' else '')+repr(r['done'])).encode('latin1','replace')).hexdigest()
    R={a:r for a,r in R.items() if a in D}
    for a,(how,r) in sorted(D.items()):
        s=sh(how,r)
        if R.get(a,{}).get('sha')==s: continue
        if time.time()-t0>lim: break
        q=one(a,how,r); q['sha']=s; R[a]=q; json.dump(R,open(T+'/tmp/finals.json','w'),indent=0)
    json.dump(R,open(T+'/tmp/finals.json','w'),indent=0)
    print(len(R),'of',len(D),C.Counter((q['how'],q['verdict'],bool(q['gate'])) for q in R.values()),'casts',sum(q['casts']>0 for q in R.values()),'uncast',sum(bool(q.get('uncast')) for q in R.values()),'headers',len(HH))
