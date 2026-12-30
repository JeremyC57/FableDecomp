"""Event simulation of the 4 lanes from the measured rates (TIMES.md, WAVES_C.md). Minutes. Usage: import; run(order, ...)"""
import csv,json,heapq,random,collections,math,sys
from plan_pairs import P
S='SCRATCH';O=S+'/cr/tmp1/ord'
OR={r['kit']:r for r in csv.DictReader(open(O+'/ORDER.tsv'),delimiter='\t')}
DEP={r['kit']:r for r in csv.DictReader(open('DEPS.tsv'),delimiter='\t')}
HD=json.load(open('plan_hdr.json'))
how=collections.Counter()
for r in csv.DictReader(open(O+'/HOW_KIT.tsv'),delimiter='\t'):
    if r['state'] in('how','check'):how[r['kit']]+=1
DONE={'C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1','C_SHARED_3','C_WHDR_ENG','C_WHDR_STL','C_HOMENAME_4','C_WEATHER_1'}
def I(x):
    try:return int(x)
    except:return 0
K={}
for k,o in OR.items():
    if k in DONE:continue
    n=I(o['row sources']);d=DEP.get(k);h=HD.get(k,0)
    if k=='C_NMIX_1':h=119
    if d:
        n=I(d['rows']);L=I(d['hand_lines_how'])+I(d['hand_lines_check']);t=I(d['tests_to_write_low']);f=I(d['faulty_texts'])
        need=set() if d['kits_before_hard'].strip()in('-','') else set(d['kits_before_hard'].split())
    else:
        L=how[k];t=n if 'cures' in o['kind'] else 5;f=0
        need={x.strip() for x in o['needs kits'].split(',')}-{'-'}
        need|={a for (a,b) in P if b==k}
    K[k]=dict(lane=I(o['lane']),n=n,h=h,L=L,t=t,f=f,need=need-DONE,kind=o['kind'],hard=o['kind']=='hard',seq=I(o['seq']),parts=[k])
# void needs (DEPS.md): lane 1/2 kits on C_GETSUBDEF_2 only where a file is really shared
for k in('C_NR402_1',):K[k]['need'].discard('C_GETSUBDEF_2')
def extra(k,lane,n,seq,h=0):K[k]=dict(lane=lane,n=n,h=h,L=3,t=0,f=0,need=set(),kind='open kit',hard=False,seq=seq,parts=[k])
extra('C_PERSISTCTX_2',2,7,12.5);extra('C_STRPARSER_1',2,16,20.2,27414);extra('C_MESHCHUNK_1',2,17,35.5);extra('C_CPPFORM_1',2,20,60);extra('C_ONEFILE_3',1,12,30.5);extra('C_BANKFILE_1',2,7,50,1184)
for a,b in(('C_STRPARSER_1','C_NCURE_2'),('C_MESHCHUNK_1','C_WCURE_13'),('C_ONEFILE_3','C_NCURE_14'),('C_BANKFILE_1','C_NHARD_15')):
    if b in K and b!='C_NHARD_15':K[b]['need'].add(a)
K['C_STRPARSER_1']['need'].add('C_ONEFILE_2')   # fable_string.h: one kit at a time
# hand work that must wait for hand work of another kit (DEPS.md)
HANDAFTER={'C_NENGINE_2':{'C_NENGINE_1'},'C_NENGINE_3':{'C_NENGINE_2'},'C_NHARD_3':{'C_BANKFILE_1'}}
LEFT={'C_GETSUBDEF_2':25,'C_GETSUBDEF_3':30,'C_NMIX_1':40,'C_NSOUND_2':20,'C_NSOUND_3':30}   # estimate: work left by STATE_KITS_*.md
BUILT={'C_NSOUND_1','C_GETSUBDEF_1'}
PAR=dict(fix=15,row=.10,line=.35,hline=1.2,fault=5,test=.5,tfix=8,trow=.15,rfix=8,rrow=.10,main=4,c=5,store=5,rebuild=1.25,strict=1)
def times(k,x,p=PAR,m2=True):
    n,h=x['n'],x['h']
    hand=LEFT[k] if k in LEFT else p['fix']+p['row']*n+(p['hline'] if x['hard'] else p['line'])*x['L']+p['fault']*x['f']
    test=0 if k in LEFT else p['test']*x['t']*(p['strict'] if 'cures' in x['kind'] else 1)
    tr=p['tfix']+p['trow']*n
    if x['kind']=='text only':tr*=.6
    if n<10:tr=min(tr,4)
    rd=p['rfix']+p['rrow']*n
    bl=((294+14*n+.011*h) if m2 else (241+8.9*n+.011*h))/60*p['rebuild']
    g=((93+3.5*n+.019*h) if m2 else (119+5.8*n+.018*h))/60*(1.5 if n>114 else 1)
    l=(191+3.6*n+.017*h)/60
    return dict(hand=hand,test=test,trial=tr,read=rd,build=bl,gate=g,land=l)
def join(K,js):
    K={k:dict(v,need=set(v['need']),parts=list(v['parts'])) for k,v in K.items()};alias={}
    for ks,shared in js:
        a=ks[0];v=K[a]
        for b in ks[1:]:
            w=K.pop(b);alias[b]=a
            for q in('n','h','L','t','f'):v[q]+=w[q]
            v['need']|=w['need'];v['parts']+=w['parts'];v['hard']=v['hard'] or w['hard']
        v['n']-=shared;v['need']-=set(ks)
    for v in K.values():v['need']={alias.get(x,x) for x in v['need']}-set(v['parts'])
    return K,alias
def run(K,order2,mode='swarm',agents=6,trials=1,p=PAR,noise=0,seed=0,early=True,lanetree=True,alias={},order1=None,trace=None,m1agents=6,lands=1,oneb=False):
    rnd=random.Random(seed);T={}
    for k,x in K.items():
        t=times(k,x,p,x['lane']>2)
        if noise:t={q:v*math.exp(rnd.gauss(0,noise*(1.3 if q in('hand','test','read') else .7))-.02) for q,v in t.items()}
        T[k]=t
    m=lambda k:2 if K[k]['lane']>2 else 1
    pr={k:i for i,k in enumerate(order2)};o1=sorted((k for k in K if m(k)==1),key=lambda k:K[k]['seq']) if order1 is None else order1
    pr.update({k:i for i,k in enumerate(o1)})
    HA={k:{alias.get(y,y) for y in HANDAFTER.get(k,())}-{k} for k in K}
    for k in K:
        for q in K[k]['parts']:HA[k]|={alias.get(y,y) for y in HANDAFTER.get(q,())}-{k}
    st={k:'new' for k in K};done=collections.defaultdict(dict)
    free={('ag',1):m1agents,('ag',2):agents,('tr',1):trials,('tr',2):trials,('hv',1):2,('hv',2):2,('gate',1):1,('gate',2):1,('main',1):1,('main',2):1,('C',):1,('land',):lands,('bt',1):1,('bt',2):1,('bt',3):1,('bt',4):1}
    if oneb:free['bt',3]=0;free['bt',4]=1
    lag={3:1,4:1};busy=collections.Counter()
    for k in BUILT:st[k]='mainq' if k=='C_NSOUND_1' else 'Cq'
    st['C_PERSISTCTX_2']='landq'
    ev=[];t=0.;c=0
    since=collections.defaultdict(float)
    nxt={'hand':'trialq','trial':'readq','read':'buildq','build':'mainq','main':'Cq','C':'gateq','gate':'store','store':'landq','land':'landed'}
    def go(k,s,d,res):
        nonlocal c
        for r in res:free[r]-=1;busy[r]+=d
        st[k]=s;c+=1;heapq.heappush(ev,(t+d,c,k,s,res));done[k][s]=(t,t+d)
        if trace is not None:trace.append((t,t+d,k,s))
    landed=lambda k:all(st.get(a)=='landed' or a not in K for a in K[k]['need'])
    while 1:
        ch=1
        while ch:
            ch=0
            q=collections.defaultdict(list)
            for k in sorted(K,key=lambda k:pr.get(k,999)):q[st[k]].append(k)
            fifo=lambda s:sorted(q[s],key=lambda k:(since[k],pr.get(k,999)))
            for k in fifo('landq'):
                if free['land',]>0:go(k,'land',T[k]['land'],[('land',)]);ch=1
            for k in fifo('gateq'):
                i=m(k)
                if free['hv',i]>0 and free['gate',i]>0:go(k,'gate',T[k]['gate'],[('hv',i),('gate',i)]);ch=1
            for k in fifo('Cq'):
                if free['C',]>0:go(k,'C',p['c'],[('C',)]);ch=1
            for k in fifo('mainq'):
                if free['main',m(k)]>0:go(k,'main',p['main'],[('main',m(k))]);ch=1
            for k in q['buildq']:
                i=m(k);r=[('hv',i)]
                if lanetree or (oneb and i==2):r.append(('bt',4 if oneb and i==2 else K[k]['lane']))
                if landed(k) and all(free[z]>0 for z in r):go(k,'build',T[k]['build'],r);ch=1
            two=mode=='two'
            for k in q['readq']:
                i=m(k)
                if two and i==2:st[k]='buildq';ch=1;continue
                if free['ag',i]>0:go(k,'read',T[k]['read'],[('ag',i)]);ch=1
            for k in q['trialq']:
                i=m(k)
                if free['tr',i]>0:
                    # the agent of the kit stays with it (held since hand)
                    go(k,'trial',T[k]['trial'],[('tr',i)]);ch=1
            for k in q['new']:
                i=m(k)
                if not all(st.get(a,'landed') not in('new','hand') if a!='C_BANKFILE_1' else st.get(a,'landed')!='new' for a in HA[k]):continue
                if not(early and i==2) and not landed(k):continue
                if two and i==2:
                    if lag[K[k]['lane']]<1:continue
                    lag[K[k]['lane']]-=1
                elif free['ag',i]<1:continue
                else:free['ag',i]-=1
                go(k,'hand',T[k]['hand']+T[k]['test'],[]);busy['ag',i]+=T[k]['hand']+T[k]['test'];ch=1
        if not ev:break
        t,_,k,s,res=heapq.heappop(ev)
        for r in res:free[r]+=1
        since[k]=t;st[k]=nxt[s]
        if s=='trial':
            if mode=='two' and m(k)==2:lag[K[k]['lane']]+=1
            else:free['ag',m(k)]+=1
        if s=='gate':go(k,'store',p['store'],[])
    assert all(v=='landed' for v in st.values()),[k for k,v in st.items() if v!='landed']
    fin={k:done[k]['land'][1] for k in K};e2=max(v for k,v in fin.items() if m(k)==2);e1=max(v for k,v in fin.items() if m(k)==1)
    return dict(end=e2/60,end1=e1/60,mean=sum(v for k,v in fin.items() if m(k)==2)/60/sum(1 for k in K if m(k)==2),busy=busy,done=done,T=T,gated=max(done[k]['gate'][1] for k in K if m(k)==2)/60)
seqo=lambda K:sorted((k for k in K if K[k]['lane']>2),key=lambda k:K[k]['seq'])
if __name__=='__main__':
    print(len(K),[k for k in K if K[k]['lane']>2].__len__())
    tot=collections.Counter()
    for k,x in K.items():
        for q,v in times(k,x,m2=x['lane']>2).items():tot[2 if x['lane']>2 else 1,q]+=v/60
    for q in sorted(tot):print(q,round(tot[q],1))
    b=seqo(K)
    for nm,kw in(('two builders',dict(mode='two',early=False)),('swarm order file',dict(early=False)),('swarm, order file, hand early',dict()),('+2 trials',dict(trials=2)),('+free tree',dict(trials=2,lanetree=False))):
        r=run(K,b,**kw);print(nm,round(r['end'],1),'M1',round(r['end1'],1),'mean',round(r['mean'],1),'last gate',round(r['gated'],1),{q:round(v/60,1) for q,v in r['busy'].items() if q[-1]!=1})
    print({k:sorted(v['need']) for k,v in K.items() if v['need']})
