"""mkkits.py GROUP... : respell_batch input (kits/<GROUP>.tsv, .hand.tsv) from the proven objects of tmp/p: self and use pairs that are input entries go to the KIT,
every other changed symbol of a row goes to HAND.tsv with its retail address when the row's own function shows it."""
import json
from kits import *
import prove as P
import trial as TR
def last():
    d={}
    for l in open(ME+'/tmp/prove.tsv'):
        x=l.rstrip('\n').split('\t')
        if len(x)>3:d[(x[0],x[1])]=x[2:]
    return d
if __name__=='__main__':
    dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};D=inp();L=last()
    H0={};[H0.setdefault(D[i][k],v) for i,v in dec.items() for k in('landed','used') if D[i][k]!=v]
    for g in sys.argv[1:]:
        sf=[];calls=collections.OrderedDict();hand=[]
        for a in sorted({json.loads(l)['row'] for l in open(ME+'/edits/%s.jsonl'%g)}):
            v=L[(g,a)];
            if not v[0].startswith('PROVEN'):print('skipped',g,a,v[0]);continue
            nm={m[1]:m[2] for m in (json.load(open(ME+'/tmp/%s.names.json'%g)) if os.path.exists(ME+'/tmp/%s.names.json'%g) else []) if m[0]==a}
            hint=dict(H0,**nm);A,_=P.coff(ME+'/tmp/p/%s_o.obj'%a);B,rb=P.coff(ME+'/tmp/p/%s_%s.obj'%(a,g));M,_,_=P.pair(A,B,hint,own(a))
            ow=own(a);nw=nm.get(ow) or (hint.get(ow) if hint.get(ow) in rb else None) or M.get(ow,ow)
            _,Tg=P.retail(A,ow,int(a,16));_,Tn=P.retail(B,nw,int(a,16))
            if nw!=ow:sf.append((a,nw))
            seen={ow}
            for i,d in enumerate(D):
                if i in dec and a in d['rows'].split() and d['used']!=dec[i] and dec[i] in rb and not(d['addr']==a):
                    calls.setdefault((d['addr'],dec[i]),[]).append(a);seen.add(d['used'])
            for o,n in M.items():
                if o!=n and o not in seen and o[:1] in'?_' and '?A0x' not in o:
                    t=(Tg or {}).get(o) or (Tn or {}).get(n) or set();hand.append((a,o,n,'%08x'%min(t) if t else ''))
        kit(g,sf,[(t,s,r) for (t,s),r in calls.items()],hand);print(g,'self',len(sf),'use',len(calls),'hand',len(hand))
