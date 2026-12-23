"""entries.py: state of each entry from decide / facts / results -> data/entries.tsv
 per entry: home, U, P, users that really bind U at the home (own function), their verdicts, whether the home self is P."""
import sys,pickle; sys.path[:0]=['.','pylib']
from base import *; import third
D={r['addr']:r for r in tsv(ME+'/data/decide.tsv')}; FX=pickle.load(open(ME+'/data/facts.pkl','rb')); R={r['row']:r for r in tsv(ME+'/data/results.tsv')}
SDD={r['home']:r for r in tsv(ME+'/data/sdd.tsv')} if os.path.exists(ME+'/data/sdd.tsv') else {}
for a_,r_ in SDD.items():
    if r_['verdict']=='PROVEN': q_=R.get(a_,{}); R[a_]=dict(row=a_,verdict='PROVEN',note=r_['note'],ops='thin row: #include of the row '+r_['includes'],tasks=(q_.get('tasks','') if 'self:%s'%a_ in q_.get('tasks','') else 'self:%s:%s'%(a_,FX[a_][0])))
callers=pickle.load(open(ME+'/data/callers.pkl','rb'))[0]
LH=lambda a: 0xA0B630<=int(a,16)<=0xA0BDE0
def missed(r,h): return h in r['note'] if r['verdict']=='PROVEN in part' else False
STOP={r['row']:r for r in tsv(ME+'/data/tohdr.tsv') if r['verdict']=='no'} if os.path.exists(ME+'/data/tohdr.tsv') else {}
for a_,r_ in STOP.items():
    if a_ in R: R[a_]=dict(R[a_],note='names proven, but the row then defines '+r_['classes']+' locally, which has a shared header (landing gate stops it): start from blocks/rows_header_stop/%s.patch and use the header; '%a_+R[a_]['note'])
def okrow(a,h):
  if a in STOP: return False
  r=R.get(a); return bool(r) and r['verdict'] in('PROVEN','PROVEN in part') and ('%s'%h in r['tasks']) and not ('%s: '%h in r['note'].split('| also')[0])
def state():
    O=[]
    for e in IN:
        h,U=e['landed_row'],e['name_used']; d=D[h]; us=e['rows_that_use_it'].split(); hc=claim(h)
        real=[];copy=[];held=[]
        for u in us:
            if claim(u): held.append(u); continue
            f=FX.get(u)
            if f and int(h,16) in f[1].get(U,()): real.append(u)
            elif f: copy.append(u)
            else: real.append(u)
        P=d['P']; selfneed=d['side'] in('SELF','THIRD','FAM') and not (FX.get(h) and FX[h][0]==P)
        need=[u for u in real if U!=P]; ok=[u for u in need if okrow(u,h)]; bad=[u for u in need if u not in ok]
        others=[c for c in callers.get(h,{}) if c not in us and not claim(c) and FX.get(c) and any(int(h,16) in t and s!=P for s,t in FX[c][1].items())] if selfneed else []
        obad=[c for c in others if not okrow(c,h)]
        if LH(h): st='for_others'; why='CSoundBankLH / CASoundBank unit of B'
        elif d['side']=='OPEN' and hc: st='for_others'; why='home row held by '+hc+'; not settled: '+d['basis']
        elif d['side']=='OPEN': st='open'; why=d['basis']
        elif d['side']=='BPLAN': st='for_others'; why=d['basis']+('; the used name is that name' if U==P else '; the uses change after it')
        elif selfneed and hc: st='for_others'; why='home row held by '+hc
        elif held and U!=P: st='for_others'; why='user row(s) held: '+','.join('%s(%s)'%(u,claim(u)) for u in held)
        elif selfneed and not okrow(h,h): st='hand'; why='self: %s %s'%(R.get(h,{}).get('verdict','not run'),R.get(h,{}).get('note','')[:200])
        elif bad: st='hand'; why='use: '+'; '.join('%s %s %s'%(u,R.get(u,{}).get('verdict','not run'),R.get(u,{}).get('note','')[:200]) for u in bad)
        elif obad: st='hand'; why='other binder: '+','.join(obad)
        elif not need and not selfneed: st='nocall'; why='no call binds this name: '+(','.join(copy) or 'none')
        else: st='auto'; why=''
        O.append(dict(home=h,U=U,P=P,side=d['side'],state=st,why=why,real=' '.join(real),copy=' '.join(copy),held=' '.join(held),rows=' '.join(([h] if selfneed else [])+need+others)))
    return O
if __name__=='__main__':
    O=state(); k=list(O[0]); open(ME+'/data/entries.tsv','w').write('\t'.join(k)+'\n'+''.join('\t'.join(o[x].replace('\t',' ').replace('\n',' ') for x in k)+'\n' for o in O))
    print(collections.Counter(o['state'] for o in O)); print(collections.Counter((o['side'],o['state']) for o in O))
