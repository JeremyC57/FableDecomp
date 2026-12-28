"""plan2.py: units -> kits -> lanes, for N and W together (from the draft planner's plan.py). Writes ORDER.tsv, KIT_FILES.tsv, KIT_ITEMS.tsv, LATER.tsv, ORDER.md, plan.pkl.
Kinds: S scripted cures, C cures with a proved draft of an agent, T text, G thin ??_G rows, M small models, H shared header, K prepared name kit, X hard, F open kit / header kit."""
from model2 import *
ST={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(ORD+'APPLY.tsv').read().split('\n')[1:] if l}
HOWN=C.Counter()                            # rows and headers / tests with something left for a hand
for l in open(ORD+'HOW.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2] in('how','check','not applicable'):HOWN[q[0]]+=1
def rdy(fs):
    """('a' all done / 'b' some free text left, rows+headers left, tests left)"""
    r=[f for f in fs if HOWN[f] and '/tests/' not in f];t=[f for f in fs if HOWN[f] and '/tests/' in f];return ('a' if not r and not t else 'b',len(r),len(t))
easy=lambda t:not rdy({f for x in t for f in ifiles(x)})[1]
def subs(t):
    """strongest links only: one header, needs both ways or in a circle, hunks of one kit's rename"""
    u=UF()
    for x in t:u.f(x)
    F=C.defaultdict(list)
    for x in t:
        for f in ifiles(x):
            if '/include/' in f and 'SizeDeletingDtor' not in f or fa(f) is None:F[f].append(x)
        if isH(x):
            for f in ifiles(x):F[f].append(x)
        if isW(x):
            for f in ifiles(x):F['W '+f].append(x)                        # rows that one draft cures
    for v in F.values():
        for y in v[1:]:u.u(v[0],y)
    for g in TOGETHER:
        v=[x for x in t if adr(x) in g.split()]
        for y in v[1:]:u.u(v[0],y)
    s=set(t)
    while 1:   # contract circles of needs
        E=C.defaultdict(set)
        for x in t:
            for n in ineeds(x):
                if n in s and u.f(n)!=u.f(x):E[u.f(x)].add(u.f(n))
        idx={};low={};st=[];on=set();scc=[]
        sys.setrecursionlimit(9999)
        def go(v):
            idx[v]=low[v]=len(idx);st.append(v);on.add(v)
            for w in E[v]:
                if w not in idx:go(w);low[v]=min(low[v],low[w])
                elif w in on:low[v]=min(low[v],idx[w])
            if low[v]==idx[v]:
                c=[]
                while 1:
                    w=st.pop();on.discard(w);c.append(w)
                    if w==v:break
                scc.append(c)
        for v in {u.f(x) for x in t}:
            if v not in idx:go(v)
        m=[c for c in scc if len(c)>1]
        if not m:break
        for c in m:
            for y in c[1:]:u.u(c[0],y)
    g=C.defaultdict(list)
    for x in t:g[u.f(x)].append(x)
    return list(g.values())
CAP={'T':110,'G':80,'M':60,'H':55,'K':65,'X':24,'S':110,'C':80}
HOUR={'T':.5,'G':.5,'M':.75,'H':1.0,'K':.75,'X':.75,'S':.5,'C':.75}
NEWH='rebuild/include/engine/CIntelligentPointer_SizeDeletingDtor.h'
def eff(t):return max([D[x]['effort'] for x in t if isN(x)] or [2 if any(map(isH,t)) else 1])      # a proved draft of W is only to be landed: it does not make a kit hard
def kind(t):
    a=[x for x in t if isN(x)];w=[x for x in t if isW(x)];u=[x for x in t if isH(x)];h=hd(t)-{NEWH}
    if u:return 'X' if eff(t)==3 and len(rows(t))<=CAP['X'] and 2*len(u)<len(t) else 'K'
    if h&set(HBAD) and not a:return 'H'
    if not a:return 'S' if all(WI[x]['by']=='script' for x in w) else 'C' if not any(WI[x]['how'] for x in w) else 'M'
    if eff(t)==3:return 'X' if len(rows(t))<=2*CAP['X'] or not h else 'H'
    if h:return 'H'
    if all(D[x]['grp']=='thin ??_G rows' for x in a) and not w:return 'G'
    if w:return 'C' if eff(t)==1 else 'M'
    return 'T' if eff(t)==1 else 'M'
fx={};                                      # file -> fixed kits
for k,v in FIXED.items():
    for f in v:fx.setdefault(f,[]).append(k)
fixneed=lambda t:{k for x in t for f in ifiles(x) for k in fx.get(f,())}|{k for x in t for k in fxneeds(x)}|{k for x in t for f in ifiles(x) if row(f) for h in [f]+[SX[q] for q in thin().get(fa(f),[])+hosts().get(fa(f),[]) if q in SX] for k in fx.get(h,())}      # also: its thin rows or its host stand in a fixed kit
AW=W+'rebuild/candidates/manual/naming/link_first/agents/A/WIP/'
DR=C.defaultdict(set)                       # row address -> draft folders
for k in('ED4/INVSTAT_1','ED4/STATICS_2','ED4/GUIDEF_1','ED1/THIN_3','ED1/DEL_3'):
    for a in re.findall(r'(?<![0-9a-f])0[01][0-9a-f]{6}(?![0-9a-f])',open(AW+k+'/rows.txt').read().lower()):DR[a].add('A/WIP/'+k)
def drafts(t):
    o=C.Counter()
    for x in t:
        if isN(x):
            for a in {x}|{fa(f) for f in ifiles(x) if row(f)}:
                for q in DR.get(a,()):o[q]+=1
            for q in [] if isW(x) else re.findall(r'\bR1_[A-Z0-9]+_\d+',D[x].get('risk','')):o['r2/R1/patches/'+q]+=1
            for q in {q for e in D[x]['edits'] for q in re.findall(r'R2/(R\d/patches/\w+)\.patch',e.get('how',''))}:o['C/plans/R2/'+q]+=1
            if 'C_SHARED_1C' in D[x]['needs']+[D[x]['why']] or 'C_SHARED_1C' in D[x]['why']+D[x].get('risk',''):o['C_SHARED_1C']+=1
        elif isH(x):o['CB2/r/'+x[0]]+=1
    return o
KITS=[]                                     # dict(name kind units needs lane pri)
def mk(units,k,tag,pri,chain=None):
    items=[x for u in units for x in u];d={'items':items,'kind':k,'tag':tag,'pri':pri,'needs':set(),'fix':fixneed(items),'chain':chain,'lane':None};KITS.append(d);return d
loose=C.defaultdict(list);chains=[]
for t in atoms():
    n=len(rows(t))
    if n>(65 if kind(t) not in 'SC' else CAP['C']) or (eff(t)==3 and n>CAP['X']) :
        z=subs(t)
        if len(z)>1:chains.append((t,z));continue
    loose[kind(t)].append(t)
KSH={'C_R4NAMES_01':'R401','C_R4NAMES_02':'R402','C_R4NAMES_03':'R403','C_R4NAMES_07':'R407','C_R4NAMES_08':'R408','C_R3PLAIN_3':'R3P3','C_IPTR_2':'IPT2'}
def tagof(t):
    c=C.Counter(map(grp,t));g=c.most_common(1)[0][0];kk=[x[0] for x in t if isH(x)]
    if kk:return KSH[C.Counter(kk).most_common(1)[0][0]]
    if not any(map(isN,t)):return 'CURE'
    s=' '.join(D[x]['right']+D[x]['grp'] for x in t if x in D)
    return 'SOUND' if re.search('CSoundSystem|CASyncDecoder|PKCWide|CODA',s) else 'ENGINE' if re.search('CEngine|CRenderState',s) else 'STL' if re.search('std',g+s) else 'MIX'
# --- chains: pieces in an order that respects needs, easy kinds first, cut into kits
for t,z in sorted(chains,key=lambda c:-len(rows(c[0]))):
    own={x:i for i,q in enumerate(z) for x in q}
    pre=[{own[n] for x in q for n in ineeds(x) if n in own}-{i} for i,q in enumerate(z)]
    kd=[kind(q) for q in z];left=set(range(len(z)));placed=set();tag=tagof(t);prev=None
    # a hard piece that nobody needs goes last, else pieces keep one stream of mixed kind
    late={i for i in left if kd[i]=='X'}
    ch=True
    while ch:
        ch=False
        for i in left-late:
            if pre[i]&late:late-=pre[i]&late;ch=True
    while left:
        phase=[i for i in left if i not in late] or list(left);ph=phase[0] in late
        cur=[];r=set();base=None;cap=0
        # links by common files keep neighbours together
        while 1:
            ready=[i for i in phase if i in left and i not in cur and pre[i]<=placed|set(cur)]
            if not ready:break
            def score(i):
                rr=rows(z[i]);return (-len(rr&r),{'K':0,'T':1,'S':1,'C':2,'G':1,'H':2,'M':3,'X':4}[kd[i]],-len(rr))
            ready.sort(key=score);took=False
            for i in ready:
                nr=r|rows(z[i]);kk=[kd[j] for j in cur+[i]]
                K='X' if ph else 'K' if 'K' in kk else 'H' if 'H' in kk else 'M' if 'M' in kk or 'X' in kk else 'C' if 'C' in kk else 'T'
                if not cur or len(nr)<=CAP[K]:cur.append(i);r=nr;base=K;took=True;break
            if not took:break
        assert cur
        left-=set(cur);placed|=set(cur)
        k=mk([z[i] for i in cur],base,tag,1,chain=id(z))
        if prev:k['needs'].add(prev['tag'] and id(prev))
        prev=k
# --- loose units, grouped by family, families in address order; what waits for a fixed kit apart
def first(t):return min(map(adr,t))
def bundle(us):
    b=C.defaultdict(list)
    for t in us:
        c=C.Counter(map(grp,t)).most_common(1)[0][0];b[c].append(t)
    return sorted(b.values(),key=lambda v:min(map(first,v)))
for kd,us in loose.items():
    parts=C.defaultdict(list)
    for t in us:
        if any(adr(x) in EARLY for x in t):mk(t if 0 else [t],kd,'FAULT',-1);continue
        w=fixneed(t);w='H' if w and w<=set(HK) else 'wait' if w else '';pk='A' if kd in 'TGM' and any(q.startswith('A/') for q in drafts(t)) else ''
        if kd=='K':pk=C.Counter(x[0] for x in t if isH(x)).most_common(1)[0][0]
        parts[(w,pk,easy(t))].append(t)
    for (w,pk,ez),v in parts.items():
        room=[k for k in KITS if k['kind']==kd and k['chain'] and not k['needs']] if 0 else []
        tot=len({f for t in v for f in rows(t)});n=max(1,-(-tot//CAP[kd]) if kd in 'SC' else round(tot/CAP[kd]+.2));lim=min(CAP[kd]*(1 if kd in 'SC' else 1.15),tot/n+3)
        bins=[];cur=[];r=set()
        for b in bundle(v):
            for t in sorted(b,key=first):
                nr=r|rows(t)
                if cur and len(nr)>lim:bins.append(cur);cur=[];nr=set(rows(t))
                cur.append(t);r=nr
        if cur:bins.append(cur)
        for b in bins:mk(b,kd,{'T':'TEXT','G':'GDEL','M':'MIX','H':'HEAD','X':'HARD','K':KSH.get(pk,''),'S':'SCRIPT','C':'CURE'}[kd] if pk!='A' else 'DRAFT',{'K':0,'S':1,'C':2,'T':1.5,'G':4,'M':5,'H':3,'X':6}[kd]+(.3 if w else 0)+(0 if ez else 1)-(3 if pk=='A' else 0))
# fill small kits together: same kind, both without needs
def size(k):return len(rows(k['items']))
ch=True
while ch:
    ch=False
    for k in sorted(KITS,key=size):
        if k['needs'] or any(id(k) in j['needs'] for j in KITS):
            tgt=[]
        if size(k)>=.45*CAP[k['kind']] or k['needs'] or k['tag']=='FAULT':continue
        ok={'K':'K','T':'TM','G':'G','M':'MH','H':'HM','X':'X','S':'SC','C':'CS'}[k['kind']]
        c=[j for j in KITS if j is not k and j['kind'] in ok and j['tag']!='FAULT' and size(j)+size(k)<=CAP[j['kind']]*(1 if j['kind'] in 'SC' else 1.2) and (j['fix']>=k['fix'] or not j['chain'])
           and not (j['needs'] and any(id(k) in q['needs'] for q in KITS))]
        if any(id(k) in q['needs'] for q in KITS):continue          # head of a chain keeps its place
        c=[j for j in c if j['kind']==k['kind']] or c
        if c:
            j=min(c,key=lambda j:(j['fix']!=k['fix'],easy(j['items'])!=easy(k['items']),not j['chain'] is None,size(j)))
            j['items']+=k['items'];j['fix']|=k['fix'];j['kind']='C' if 'C' in(j['kind'],k['kind']) and j['kind'] in 'SC' else j['kind'];KITS.remove(k);ch=True;break
# small ends of chains that nobody waits for: together, and filled with hard loose kits
def succ(k):return any(id(k) in j['needs'] for j in KITS)
ch=True
while ch:
    ch=False
    small=[k for k in sorted(KITS,key=size) if k['kind'] in'XK' and k['needs'] and not succ(k) and size(k)<15]
    for k in small:
        c=[j for j in KITS if j is not k and j['kind'] in 'X' and not succ(j) and size(j)+size(k)<=34 and id(j) not in k['needs']]
        # the kit just before it, when that is hard or small too
        pv=[j for j in KITS if id(j) in k['needs'] and size(j)+size(k)<=85 and (j['kind'] in 'XK' if k['kind']=='X' and size(k)<10 or k['kind']=='K' else j['kind']=='X' or size(j)<15) and sum(id(j) in q['needs'] for q in KITS)==1]
        if pv:j=pv[0];j['needs']-={id(j)};k['needs']-={id(j)};j['kind']='X' if 'X' in(j['kind'],k['kind']) else j['kind']
        elif c:j=max(c,key=lambda j:(bool(j['needs']),size(j)))
        else:continue
        j['items']+=k['items'];j['fix']|=k['fix'];j['needs']|=k['needs'];j['pri']=6 if j['kind']=='X' else j['pri'];j['chain']=j['chain'] if j['chain']==k['chain'] else None;KITS.remove(k);ch=True;break
for k in [k for k in KITS if k['chain'] and size(k)<15]:   # a small link goes into the one kit that waits for it
    q=[j for j in KITS if id(k) in j['needs']]
    if len(q)==1 and size(k)+size(q[0])<=70:
        j=q[0];j['needs']-={id(k)};j['needs']|=k['needs'];j['items']+=k['items'];j['fix']|=k['fix'];KITS.remove(k)
# --- names and fixed kits
FL={'C_WHDR_STL':1,'C_WHDR_ENG':2,'C_LASTTABLES_1':3,'C_LASTTABLES_2':3,'C_ACTIONDTOR_1':4,'C_SHARED_3':4,'C_GETSUBDEF_1':3,'C_GETSUBDEF_2':4,'C_GETSUBDEF_3':3,'C_HOMENAME_4':1,'C_ONEFILE_2':1,'C_WEATHER_1':2,'C_COMPDELETE_1':2}
FL={k:v for k,v in FL.items() if k in FIXED}
FN={k:set() for k in FIXED};order=list(FL)
if 'C_COMPDELETE_1' in FN and 'C_GETSUBDEF_3' in FN:FN['C_COMPDELETE_1']={'C_GETSUBDEF_3'}
for i,a in enumerate(order):
    for b in order[i+1:]:
        if FIXED[a]&FIXED[b]:FN[b].add(a)
if {'C_GETSUBDEF_1','C_GETSUBDEF_2'}<=set(FN):FN['C_GETSUBDEF_2'].add('C_GETSUBDEF_1')
J={}
for k in order:J[k]={'name':k,'kind':'F','items':[],'files':set(FIXED[k]),'needs':set(FN[k]),'lane':FL[k],'pri':-1,'h':1.0 if any('/include/' in f for f in FIXED[k]) else .5 if k in('C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1') else .75,'chain':None}
cnt=C.Counter();byid={}
KITS.sort(key=lambda k:(k['pri'],min(map(str,k['items']))) if not k['chain'] else (1,str(k['chain'])))
seen=set();owner={}
def chainpos(k):
    return max([1+chainpos(byk[q]) for q in k['needs']] or [0])
byk={id(k):k for k in KITS}
KITS.sort(key=lambda k:(k['pri'],k['tag'],str(k['chain']),chainpos(k)))
for k in KITS:
    cnt[k['tag']]+=1;k['name']='C_%s%s_%d'%('W' if not any(isN(x) or isH(x) for x in k['items']) else 'N',k['tag'],cnt[k['tag']]);byid[id(k)]=k['name']
for k in KITS:
    k['files']={f for x in k['items'] for f in ifiles(x)}
    J[k['name']]={'name':k['name'],'kind':k['kind'],'items':k['items'],'files':k['files'],'needs':{byid[n] for n in k['needs']}|k['fix'],'lane':None,'pri':k['pri'],'h':HOUR[k['kind']]+(.25 if k['kind']!='H' and any('/include/' in f and f!=NEWH for f in k['files']) else 0),'chain':k['chain']}
# the new header is made by the first kit that wants it
nk=[k for k in J if NEWH in J[k]['files']];hc=sorted(nk,key=lambda k:(-len(J[k]['files']) if not J[k]['needs'] else 1))
if hc:
    def anc(k,s=None):
        s=set() if s is None else s
        for n in J[k]['needs']:
            if n not in s:s.add(n);anc(n,s)
        return s
    h0=min(nk,key=lambda k:(len(anc(k)),-len(J[k]['files'])))
    for k in nk:
        if k!=h0:
            J[k]['files'].discard(NEWH)
            if h0 not in anc(k):J[k]['needs'].add(h0)
# a header whose text changes for every reader: it goes with the kit that holds most of its readers, the other readers' kits come after it (DECISIONS.md 2, 35)
def anc_(k,s=None):
    s=set() if s is None else s
    for n in J[k]['needs']:
        if n not in s:s.add(n);anc_(n,s)
    return s
for l_ in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:]:
    q_=l_.split('\t')
    if len(q_)<3 or q_[2]!='NO':continue
    h_='rebuild/include/'+q_[0];ho=[k for k in J if h_ in J[k]['files'] and k not in FIXED]
    rk=C.Counter(k for k in J if k not in FIXED for f in J[k]['files'] if row(f) and os.path.exists(ORD+'ready/'+f) and any(w_ in rd(ORD+'ready/'+f) for w_ in ['"'+q_[0]+'"']+[s_ for s_ in q_[3].split(',') if len(s_)>5]))
    if len(ho)!=1 or not rk:continue
    b_=max(rk,key=lambda k:(rk[k],k==ho[0]));n_=any(isN(x) and h_ in ifiles(x) for x in J[ho[0]]['items'])
    if n_ or rk[b_]<=rk[ho[0]]:b_=ho[0]                                              # naming edits of the header keep it where they are
    else:J[ho[0]]['files'].discard(h_);J[b_]['files'].add(h_)
    for k in rk:
        if k!=b_ and b_ not in anc_(k):
            if k in anc_(b_):print('LOOK: circle',h_,b_,k)
            else:J[k]['needs'].add(b_)
    print('header with text for every reader:',q_[0],'in',b_,'readers',dict(rk))
# --- schedule: a free lane takes the best ready kit; tail = longest chain behind a kit
suc=C.defaultdict(set)
for k in J:
    for n in J[k]['needs']:suc[n].add(k)
import functools
@functools.lru_cache(None)
def tail(k):return J[k]['h']+max([tail(s) for s in suc[k]] or [0])
FIRST={'C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1','C_WHDR_STL','C_WHDR_ENG'}
if 'C_NGDEL_2' in J:J['C_NGDEL_2']['needs'].add('C_NGDEL_1');suc['C_NGDEL_1'].add('C_NGDEL_2')
free={1:0.,2:0.,3:0.,4:0.};end={};todo=set(J);SEQ=[];clane={}
while todo:
    l=min(free,key=lambda x:(free[x],x));now=free[l]
    r=[k for k in todo if all(n in end and end[n]<=now+1e-9 for n in J[k]['needs']) and J[k]['lane'] in(None,l) and (J[k]['chain'] is None or clane.get(J[k]['chain'],l)==l)
       and not(l>2 and any(map(isH,J[k]['items'])))]
    if not r:
        nx=[e for e in end.values() if e>now+1e-9]+[v for v in free.values() if v>now+1e-9]
        free[l]=min(nx);continue
    k=min(r,key=lambda k:(k not in FIRST,'FAULT_' not in k,J[k]['kind']!='F',J[k]['pri'] if J[k]['kind']=='K' else 0 if 'DRAFT' in k else 1,-tail(k) if J[k]['chain'] or suc[k] and tail(k)>J[k]['h']+1 else 0,J[k]['pri'],[int(q) if q.isdigit() else q for q in re.split(r'(\d+)',k)]))
    J[k]['lane']=l;J[k]['start']=now;end[k]=free[l]=now+J[k]['h'];todo.discard(k);SEQ.append(k)
    if J[k]['chain'] is not None:clane[J[k]['chain']]=l
KN=[l.split('\t') for l in open(OD+'KITNAMES.tsv').read().split('\n')[1:] if l]
JOIN={}                                                                   # kit -> unedited thin rows that come along because their host is changed
for k in SEQ:
    ed={fa(f) for f in J[k]['files'] if row(f)};JOIN[k]={t for h in ed for t in hosts().get(h,()) if t not in ed and t in SX}
FIXWHY={'C_WHDR_STL':'only the new switches and new files of the STLport headers (hdr/): off by default, no reader changes; the cures with these switches wait for it',
 'C_WHDR_ENG':'only the new switches and new files of the engine headers (hdr/): off by default, no reader changes; the cures with these switches wait for it',
 'C_LASTTABLES_1':'read and accepted, only the checks are missing: first on machine 2','C_LASTTABLES_2':'read and accepted, only the checks are missing','C_ACTIONDTOR_1':'read and accepted, only the checks are missing: first on machine 2',
 'C_SHARED_3':'open kit of machine 2; the sort and list rows behind it wait for it','C_GETSUBDEF_1':'open kit of machine 2; changes CTCEnemy.h; later kits edit the same rows','C_GETSUBDEF_2':'open kit of machine 2; stands on C_GETSUBDEF_1',
 'C_GETSUBDEF_3':'open kit of machine 2; C_COMPDELETE_1 stands on it','C_ONEFILE_2':'finished draft (57 files) in ready_fixed/; changes fable_string.h, so before every other string kit','C_WEATHER_1':'finished draft (41 files) in ready_fixed/; changes engine headers that later kits touch',
 'C_HOMENAME_4':'finished draft (9 files) in ready_fixed/; cures four addresses','C_COMPDELETE_1':'finished draft in ready_fixed/; changes fable_map.h, waits for C_GETSUBDEF_3'}
def grade(k):
    if J[k]['kind']=='F':return ('a' if k in HK or k in PFILE or k in FIRST else 'own draft'),0,0
    g,r,t=rdy(J[k]['files']);return ('c' if J[k]['kind']=='X' else g),r,t
def why(k):
    j=J[k];it=j['items'];g=C.Counter(grp(x) for x in it if not isH(x));o=[]
    if j['kind']=='F':return FIXWHY[k]
    d=[q for q,_ in drafts(it).most_common(4)]
    if j['kind']=='K' or any(map(isH,it)):o.append('stands on hunks of prepared kits; those that still apply are in ready/')
    elif suc[k]:o.append('other kits wait for it')
    if j['kind']=='S':o.append('scripted cures, every draft compiled and proved')
    if j['kind']=='C':o.append('cures with proved drafts'+(' and the naming edits of the same files' if any(map(isN,it)) else ''))
    if j['kind']=='G':o.append('thin ??_G rows, never compiled: '+('trial of the form, the second kit waits for it' if k=='C_NGDEL_1' else 'after the trial kit'))
    if j['kind']=='T':o.append('text only')
    if any('/include/' in f for f in j['files']):o.append('all naming edits of its headers are here, so their readers are compared once')
    if j['kind']=='X':o.append('hard rows, kept away from the easy ones')
    if any(n not in FIXED for n in j['needs']):o.append('shares rows with the kit it needs')
    if d:o.append('drafts: '+', '.join(d))
    b=[l for l in KN if any(isH(x) and x==(l[0],l[1]) for x in it)]
    if b:o.append('correct the prepared text of '+' '.join(l[1] for l in b)+' (KITNAMES.tsv of the draft plan)')
    o.append('families: '+'; '.join('%s (%d)'%x for x in g.most_common(3)));return '. '.join(o)
if __name__=='__main__':
    pickle.dump(dict(J=J,SEQ=SEQ,end=end,JOIN=JOIN),open(ORD+'plan.pkl','wb'))
    KD={'F':'open kit','S':'scripted cures','C':'proved cures','T':'text only','G':'thin ??_G rows','M':'small models','H':'shared header','K':'prepared name kit','X':'hard'}
    O=[('seq','lane','kit','kind','N addresses','W rows','edited files','row sources','thin rows that join','shared headers','ready','rows and headers left','tests left','needs kits','check hours','why here')];KF=[('kit','file','how')];KI=[('kit','kind','item')]
    for i,k in enumerate(SEQ,1):
        j=J[k];a=sorted([x for x in j['items'] if isN(x)]+[x for x in INKIT if INKIT[x]==k]);w=sorted(x[1] for x in j['items'] if isW(x));h=sorted(f.replace('rebuild/include/','') for f in j['files'] if '/include/' in f);g,r,t=grade(k)
        O.append((i,j['lane'],k,'header switches' if k in HK else KD[j['kind']],','.join(a) or '-',','.join(w) or '-',len(j['files']),sum(map(row,j['files'])),len(JOIN[k]),', '.join(h) or '-',g,r,t,', '.join(sorted(j['needs'])) or '-',j['h'],why(k)))
        for f in sorted(j['files']):KF.append((k,f,'new' if wt(f) is None else 'edit' if os.path.exists(ORD+'ready/'+f) or j['kind']=='F' else 'named only: a needed row without a decision, look at it'))
        for q in sorted(JOIN[k]):KF.append((k,SX[q],'joins unedited (its host changes)'))
        for x in j['items']:KI.append((k,'N' if isN(x) else 'W' if isW(x) else 'hunk '+x[0],adr(x)))
        for x in a:
            if x in INKIT:KI.append((k,'N',x))
    tsv(ORD+'ORDER.tsv',O);tsv(ORD+'KIT_FILES.tsv',KF);tsv(ORD+'KIT_ITEMS.tsv',KI)
    L=[('work','address','name / rows','reason')]+[('N',a,D[a]['right'],LATER[a]) for a in sorted(LATER)]
    for l in open(OD+'STL_RIGHT.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if l and q[0] not in D:L.append(('N, library name',q[0],q[1],q[2]))
    L+=[('W',r,'%d copies'%WR[r]['n'],WLATER[r]) for r in sorted(WLATER)];tsv(ORD+'LATER.tsv',L)
    ln=[];wk={}
    for l in range(1,5):
        ks=[k for k in SEQ if J[k]['lane']==l];rs={f for k in ks for f in J[k]['files'] if row(f)}
        ln.append((l,1 if l<3 else 2,len(ks),len(rs),sum(isN(x) for k in ks for x in J[k]['items'])+sum(INKIT[a] in ks for a in INKIT),sum(isW(x) for k in ks for x in J[k]['items']),sum(J[k]['h'] for k in ks),free[l]))
    c=max(J,key=tail);cp=[c]
    while suc[c]:c=max(suc[c],key=tail);cp.append(c)
    gr=C.Counter(grade(k)[0] for k in SEQ);idle=sum(free.values())-sum(j['h'] for j in J.values());big=sorted(((len({f for f in J[k]['files'] if row(f)}),k) for k in SEQ),reverse=True)[:3]
    kc=C.Counter(O[i+1][3] for i in range(len(SEQ)));fr={}
    for kd in kc:fr[kd]=(kc[kd],sum(O[i+1][7] for i in range(len(SEQ)) if O[i+1][3]==kd))
    pend=sum(v.startswith('PENDING') for v in WLATER.values())
    free0=[k for k in SEQ if not J[k]['needs'] and J[k]['kind']!='F'];dbl=C.Counter(f for k in SEQ for f in J[k]['files']);dbl=[f for f,n in dbl.items() if n>1]
    open(ORD+'ORDER.md','w').write('''# Order of the work for four builders: names (N) and wrong copies (W)

Made by `run_all.sh` (plan2.py). Files: `ORDER.tsv` (the order), `KIT_FILES.tsv` (files of each kit), `KIT_ITEMS.tsv` (addresses and rows of each kit), `LATER.tsv` (no work, or not yet, with the reason),
`HOW.tsv` (what is left for a hand, per file), `CATALOG.tsv` (changed compiler flags), `PROOF.txt`.

**Size.** %d kits. %d addresses of N and %d rows of W stand in kits; %d lines in LATER%s. %d row sources, %d files.

| Lane | Machine | Kits | Row sources | N addresses | W rows | Check hours |
|---|---|---|---|---|---|---|
%s

| Kind | Kits | Row sources |
|---|---|---|
%s

**Ready.** a = only build and test: %d kits. b = some free-text edits left: %d. c = hard: %d. Open kits of machine 2 with their own drafts: %d.

**Hours** count only the checks, as planned figures (0.5 to 1 hour a kit), not as measurements. Idle time by this plan: %.2f h. Longest chain: %.2f h: %s.

## How a builder works

1. Take the next kit of your lane. `./stage.sh KIT DIR` puts the finished texts into DIR, prints what is left for a hand, and writes CATALOG_EDITS.tsv. With a third argument (a tree) the texts are merged with that tree: always do this when a needed kit has landed since `ready/` was made.
2. `python3 trycheck.py KIT` compiles every row source of the kit and says: own bytes equal, wrong used copies left, calls whose name does not fit the address.
3. A kit that is held up is passed over. Take the next kit with "-" under "needs kits": it shares no file with any other kit (%d of them).
4. %d files stand in more than one kit. The later kit names the earlier one under "needs kits"; `ready_kit/KIT/` holds the text for each step.
5. Thin rows whose host changes join unedited (`KIT_FILES.tsv`, third column).
6. `%s` only gets lines at its end. It is left out of the file lists.
7. Lines of state `auto` in HOW.tsv were written by script and proved by a compile (`AUTO.tsv`: per file what was done and the proof; made by `auto.sh`, laid over by `run_all.sh`). A line that begins with `[script: ...]` was tried by script: the bracket says what failed.
'''%(len(SEQ),sum(x[4] for x in ln),sum(x[5] for x in ln),len(L)-1,' (%d of them PENDING: research not finished)'%pend if pend else '',len({f for k in J for f in J[k]['files'] if row(f)}),len({f for k in J for f in J[k]['files']}),
      '\n'.join('| %d | %d | %d | %d | %d | %d | %.2f |'%x[:7] for x in ln),'\n'.join('| %s | %d | %d |'%(a,b[0],b[1]) for a,b in sorted(fr.items(),key=lambda q:-q[1][1])),gr['a'],gr['b'],gr['c'],gr['own draft'],idle,tail(cp[0]),', '.join(cp),len(free0),len(dbl),DN))
    for k in SEQ:
        j=J[k];g,r,t=grade(k);print('%5.2f L%d %-15s %s %-9s rows %3d thin %3d N %3d W %3d hunks %2d hdr %2d left %d+%d needs %s'%(j['start'],j['lane'],k,j['kind'],g,sum(map(row,j['files'])),len(JOIN[k]),sum(map(isN,j['items'])),sum(map(isW,j['items'])),sum(map(isH,j['items'])),len([f for f in j['files'] if '/include/' in f]),r,t,' '.join(sorted(j['needs']))))
    for x in ln:print('lane %d machine %d: %d kits, %d rows, %d N, %d W, %.2f h, ends %.2f'%x)
    print(len(SEQ),'kits',dict(kc),'ready',dict(gr),'idle %.2f'%idle,'longest chain %.2f'%tail(cp[0]),' -> '.join(cp));print('largest',big,'no needs',len(free0),'files in two kits',len(dbl))
