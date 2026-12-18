import pickle,csv,collections,re,os,json
# usage: plan6_queues.py WORK_DIR NAMING_DIR   (WORK_DIR holds open.pkl from plan6_classify.py; NAMING_DIR = rebuild/candidates/manual/naming)
import sys
S=sys.argv[1]; N=sys.argv[2]
out=pickle.load(open(S+'/open.pkl','rb'))
t3=list(csv.DictReader(open(N+'/T3_PORT_QUEUE.tsv',encoding='utf-8',errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
held={r['address'].lower().replace('0x','') for r in t3 if re.search(r'object.mode|compile.order|held',(r.get('reason') or '')+(r.get('unit') or ''),re.I)}
RATE={'R1':.85,'R2':.40,'A':.30,'H':.50,'N':.35,'T1':.40,'T2':.10,'E':.60,'L':.50,'D':.65,'G':.05,'CLOSED':0,'HELD':0,'S':0,'X':0}
for r in out:
    ro=r['route']; f=r['family']
    if r['address'] in held: q='HELD'
    elif ro=='R': q='R2' if r['t3'] else 'R1'
    elif ro=='T': q='CLOSED' if f in('D5b','D7') else 'T1' if r['tgtsrc'] else 'T2'
    elif ro=='G': q='CLOSED' if f=='D4' else 'G'
    else: q=ro
    r['q']=q
tot=collections.Counter(r['q'] for r in out)
bl=collections.Counter((r['q'],r['lane']) for r in out)
# unit owner: majority among non-parked lanes
U=collections.defaultdict(list)
for r in out: U[r['unit']].append(r)
own={}; multi=[]
for u,rs in U.items():
    c=collections.Counter(r['lane'] for r in rs if r['lane']!='parked')
    if not c: own[u]='parked'; continue
    if len(c)>1: multi.append((u,dict(c)))
    best=max(c.items(),key=lambda kv:(kv[1],kv[0]!='codex'))[0]
    own[u]=best
print('multi nonparked',multi)
# record-level owner: keep plan5 lane for non-parked; parked riders go to the unit owner
for r in out: r['own']=r['lane'] if r['lane']!='parked' else own[r['unit']]
for r in out:
    if r['unit']=='group:NUISystem::CFrontEndScreen': r['own']='b'
RESUME={'a':'004fb4b0 004fc130 004fc150 004fb330 004fb4d0 004fcbb0 004ff390 00828590 0063a6e0 0051d1e0 006b1580 006bdc60 004b3060 004b33e0 00891e30 00506940 00500eb0 004fc180 01244ab4 01244284 004fb310'.split(),
 'c':'0057aad9 0057ab6a 0057b26f 0057a5be 0057c999 0057a6b8 0057bc6e 0057bb8d'.split(),'b':'00655145 0050f380 00655180 00655d04'.split()}
for r in out: r['resume']=r['address'] in RESUME.get(r['own'],())
# units split across nonparked lanes keep plan5 record lanes (reported)
PROD={'a':'P1','c':'P2','b':'P3','codex':'codex','parked':'parked'}
bo=collections.Counter((r['q'],PROD[r['own']]) for r in out)
qs=['R1','R2','A','H','N','T1','T2','E','L','D','G','S','CLOSED','HELD','X']
print('q',*['P1','P2','P3','codex','parked'],'all',sep='\t')
for q in qs: print(q,*[bo[(q,p)] for p in ['P1','P2','P3','codex','parked']],tot[q],sep='\t')
print('est moves by q', {q:round(tot[q]*RATE[q]) for q in qs})
print('est by producer',{p:round(sum(bo[(q,p)]*RATE[q] for q in qs)) for p in ['P1','P2','P3','codex','parked']})
os.makedirs(N+'/plan6/queue',exist_ok=True)
summ={'totals':dict(tot),'by_producer':{p:{q:bo[(q,p)] for q in qs} for p in ['P1','P2','P3','codex','parked']},'rates_estimate':RATE}
HDR='order\tunit\troute\taddresses_or_count\test_moves\tdepends_on\tnotes\n'
RES={'P1':[('class:CWorldMap','H','resume kit P4A_CWM1: 16 rows, 15 moves, gates passed to 7b; one LEAFEQ map line missing for 004fb4d0 (lane note p4a/PAUSE_STATE.md)',15)],
     'P2':[('class:CTCHeroStats','H','resume planned kit P5C_HS_2 (survey done, nothing built; lane note p4c/PAUSE_STATE.md): 0057aad9 0057ab6a 0057b26f 0057a5be 0057c999 0057a6b8 0057bc6e 0057bb8d',8)],
     'P3':[('group:CIntelligentPointer<>','T1','resume planned kit P4B_R24A: 00655145 0050f380 + the 00655180 R23B correction (probe bodies not compiled; lane note p4b/PAUSE_STATE.md); bundle with NInventory::CTCInventoryBase to reach five moves',3)]}
def mix(rs):
    c=collections.Counter(r['q'] for r in rs); return ' '.join('%s:%d'%(k,v) for k,v in sorted(c.items(),key=lambda kv:-kv[1]))
def est(rs,after_sweeps=False):
    e=0
    for r in rs:
        q=r['q']
        if after_sweeps and q=='R1': e+=0.15*0.4
        elif after_sweeps and q=='A': e+=0.7*0.5
        else: e+=RATE[q]
    return e
qsum={}
for lane,P in (('a','P1'),('c','P2'),('b','P3')):
    rs=[r for r in out if r['own']==lane]
    lines=[]; o=0
    def add(unit,route,ac,em,dep,notes):
        global o
        o+=1; lines.append('%d\t%s\t%s\t%s\t%d\t%s\t%s\n'%(o,unit,route,ac,round(em),dep,notes))
    for u,ro,note,em in RES[P]: add(u,ro,'see notes',em,'','RESUME. '+note)
    # sweeps
    for q,dep,label in (('R1','TOOL-1 (route R wired)','plain respell sweep: apply_tokens / respell_batch prep --auto, proof objeq_rename or leafeq; pack 30 to 40 rows a kit'),
                        ('A','TOOL-2 (reserved.py reads plan6 queues)','autoport sweep: pipeline.py init/triage/prove/pack; survivors packed 20 to 40 rows a kit; failures return with reason codes to the unit line below')):
        byu=collections.defaultdict(list)
        for r in rs:
            if r['q']==q and not r['resume']: byu[r['unit']].append(r)
        batch=[]; n=0
        cur=[]; k=0
        for u,urs in sorted(byu.items(),key=lambda kv:(-len(kv[1]),kv[0])):
            if cur and len(cur)+len(urs)>40:
                k+=1; add('batch:%s:%s:%03d'%(P,q,k),q,' '.join(sorted(x['address'] for x in cur)),len(cur)*RATE[q],dep,label if k==1 else ''); cur=[]
            cur+=urs
            while len(cur)>=60:
                k+=1; add('batch:%s:%s:%03d'%(P,q,k),q,' '.join(sorted(x['address'] for x in cur[:40])),40*RATE[q],dep,(label if k==1 else '')+' (one unit over 40 rows: '+u+')'); cur=cur[40:]
        if cur:
            k+=1; add('batch:%s:%s:%03d'%(P,q,k),q,' '.join(sorted(x['address'] for x in cur)),len(cur)*RATE[q],dep,label if k==1 else '')
        qsum[(P,q,'lines')]=k
    # hand unit lines
    byu=collections.defaultdict(list)
    for r in rs: byu[r['unit']].append(r)
    HAND={'R2','H','N','T1','E','L','D','A','R1'}
    big=[];small=[];late=[];closed=collections.Counter()
    for u,urs in byu.items():
        act=[r for r in urs if r['q'] in HAND]
        core=[r for r in act if r['q'] not in('A','R1')]
        for r in urs:
            if r['q'] in('CLOSED','HELD','S','X'): closed[(r['q'],r['family'])]+=1
        lt=[r for r in urs if r['q'] in('T2','G')]
        if lt: late.append((u,lt))
        if not core: continue
        (big if len(core)>=5 else small).append((u,urs,core))
    def phase(core):
        c=collections.Counter(r['q'] for r in core); d=c.most_common(1)[0][0]; return d
    PH={'L':0,'E':0.5,'R2':1,'H':1,'N':2,'T1':3,'D':4}
    hand=[]
    for u,urs,core in big:
        d=phase(core)
        dep='A sweep leftovers of this unit' if any(r['q']=='A' for r in urs) else ''
        if d=='E': dep='data names of the pair (route L lines first)'
        if d=='N': dep='TOOL-6 (class header generated: gen_class_headers.py)'
        hand.append((PH[d],-est(core),u,d,str(len(core)),est(core),dep,'hand unit kit, one header per kit; mix '+mix(urs)))
    bq=collections.defaultdict(list)
    for u,urs,core in small: bq[phase(core)]+=[core]
    for d in bq:
        cur=[];k=0
        def emit(cur,k):
            dep='data names of the pair (route L lines first)' if d=='E' else 'TOOL-6 (class header generated: gen_class_headers.py)' if d=='N' else ''
            hand.append((PH[d],1+k/1000.0,'batch:%s:%s:%03d'%(P,d,k),d,' '.join(x['address'] for x in cur),est(cur),dep,'small units by address band; bundle to five or more moves a kit'))
        for core in sorted(bq[d],key=lambda c:c[0]['address']):
            if cur and len(cur)+len(core)>40:
                k+=1; emit(cur,k); cur=[]
            cur+=core
        if cur: k+=1; emit(cur,k)
    hand.sort(key=lambda t:(t[0],t[1],t[2]))
    for _,_,u,d,ac,e,dep,note in hand: add(u,d,ac,e,dep,note)
    # late: T2 / G by unit >=5 lines then one count line
    late.sort(key=lambda t:-len(t[1])); rest=collections.Counter()
    for u,lt in late:
        if len(lt)>=10:
            q=collections.Counter(r['q'] for r in lt).most_common(1)[0][0]
            add(u,q,str(len(lt)),est(lt),'PILOT-T2 passes (40 rows, 10 or more moves)' if q=='T2' else 'PILOT-G (constructor port onto the shared header)','late: only after the pilot passes; else documented stand-ins / T3 family line')
        else:
            for r in lt: rest[r['q']]+=1
    for q,n in rest.items(): add('tail:%s:%s'%(P,q),q,str(n),n*RATE[q],'same pilot','units under 10 records; addresses in plan5/assign (families C5 C6 D5 B8 / E1)')
    for (q,f),n in sorted(closed.items()): add('closed:%s:%s:%s'%(P,q,f),q,str(n),0,'','no kits: '+{'CLOSED':'documented stand-ins (owner decision 2026-12-17; never guess a T)','HELD':'a T3_PORT_QUEUE line marks the address held (T3 unit `held`, or a reason that says held / object mode): leave it','S':'parked D6 shared stand-in names riding in this producer\'s class units: wait for the D6 pilot','X':'R0 / U0: coordinator'}[q])
    open(N+'/plan6/queue/%s.tsv'%P,'w').write(HDR+''.join(lines))
    print(P,'lines',len(lines),'bytes',sum(len(l) for l in lines),'est',sum(int(l.split('\t')[4]) for l in lines))
# codex: unordered
rs=[r for r in out if r['own']=='codex']
byu=collections.defaultdict(list)
for r in rs: byu[r['unit']].append(r)
lines=[]
band=collections.defaultdict(list)
for u,urs in byu.items():
    if u.startswith('address:'): band[(urs[0]['family'],urs[0]['address'][:4])]+=urs
    else:
        d=collections.Counter(r['q'] for r in urs).most_common(1)[0][0]
        lines.append((u,d,len(urs),est(urs),mix(urs)))
for (f,b),urs in band.items():
    d=collections.Counter(r['q'] for r in urs).most_common(1)[0][0]
    lines.append(('module:%s:0x%sxxxx'%(f,b.upper()),d,len(urs),est(urs),'single-record units of family %s in this address band (addresses: plan5/assign/codex); mix %s'%(f,mix(urs))))
lines.sort(key=lambda t:t[0])
txt='unit\troute\tcount\test_moves\tnotes\n'+''.join('%s\t%s\t%d\t%d\t%s\n'%(u,d,n,round(e),m) for u,d,n,e,m in lines)
open(N+'/plan6/queue/codex.tsv','w').write(txt)
print('codex lines',len(lines),'bytes',len(txt),'records',sum(l[2] for l in lines),'est',round(sum(l[3] for l in lines)))
pk=[r for r in out if r['own']=='parked']
print('parked',collections.Counter((r['q'],r['family']) for r in pk))
summ['multi_lane_units']=multi; summ['held']=len([r for r in out if r['q']=='HELD'])
json.dump(summ,open(S+'/summ.json','w'),indent=1)
pickle.dump(out,open(S+'/open2.pkl','wb'))
