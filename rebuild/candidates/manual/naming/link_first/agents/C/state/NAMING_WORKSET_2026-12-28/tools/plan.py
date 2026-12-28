"""plan.py: units -> kits -> lanes. Writes ORDER.tsv, KIT_FILES.tsv, LATER.tsv, plan.pkl"""
from planA import *
CAP={'T':110,'G':80,'M':60,'H':55,'K':65,'X':24}
HOUR={'T':.5,'G':.5,'M':.75,'H':1.0,'K':.75,'X':.75}
NEWH='rebuild/include/engine/CIntelligentPointer_SizeDeletingDtor.h'
def eff(t):return max([D[x]['effort'] for x in t if x in D] or [2])
def kind(t):
    a=[x for x in t if x in D];h=hd(t)-{NEWH}
    if any(x not in D for x in t):return 'X' if eff(t)==3 and len(rows(t))<=CAP['X'] and 2*sum(x not in D for x in t)<len(t) else 'K'
    if eff(t)==3:return 'X' if len(rows(t))<=2*CAP['X'] or not h else 'H'
    if h:return 'H'
    if all(D[x]['grp']=='thin ??_G rows' for x in a):return 'G'
    return 'T' if eff(t)==1 else 'M'
fx={};                                      # file -> fixed kits
for k,v in FIXED.items():
    for f in v:fx.setdefault(f,[]).append(k)
fixneed=lambda t:{k for x in t for f in ifiles(x) for k in fx.get(f,())}|{n for x in t if x in D for n in D[x]['needs'] if n in FIXED}|{INKIT[n] for x in t if x in D for n in D[x]['needs'] if n in INKIT}
AW=W+'rebuild/candidates/manual/naming/link_first/agents/A/WIP/'
DR=C.defaultdict(set)                       # row address -> draft folders
for k in('ED4/INVSTAT_1','ED4/STATICS_2','ED4/GUIDEF_1','ED1/THIN_3','ED1/DEL_3'):
    for a in re.findall(r'(?<![0-9a-f])0[01][0-9a-f]{6}(?![0-9a-f])',open(AW+k+'/rows.txt').read().lower()):DR[a].add('A/WIP/'+k)
def drafts(t):
    o=C.Counter()
    for x in t:
        if x in D:
            for a in {x}|{fa(f) for f in ifiles(x) if row(f)}:
                for q in DR.get(a,()):o[q]+=1
            for q in re.findall(r'\bR1_[A-Z0-9]+_\d+',D[x].get('risk','')):o['r2/R1/patches/'+q]+=1
            for q in {q for e in D[x]['edits'] for q in re.findall(r'R2/(R\d/patches/\w+)\.patch',e.get('how',''))}:o['C/plans/R2/'+q]+=1
            if 'C_SHARED_1C' in D[x]['needs']+[D[x]['why']] or 'C_SHARED_1C' in D[x]['why']+D[x].get('risk',''):o['C_SHARED_1C']+=1
        else:o['CB2/r/'+x[0]]+=1
    return o
KITS=[]                                     # dict(name kind units needs lane pri)
def mk(units,k,tag,pri,chain=None):
    items=[x for u in units for x in u];d={'items':items,'kind':k,'tag':tag,'pri':pri,'needs':set(),'fix':fixneed(items),'chain':chain,'lane':None};KITS.append(d);return d
loose=C.defaultdict(list);chains=[]
for t in atoms():
    n=len(rows(t))
    if n>65 or (eff(t)==3 and n>CAP['X']) :
        z=subs(t)
        if len(z)>1:chains.append((t,z));continue
    loose[kind(t)].append(t)
def tagof(t):
    c=C.Counter(D[x]['grp'] if x in D else x[0] for x in t);g=c.most_common(1)[0][0]
    kk=[x[0] for x in t if x not in D]
    if kk:return C.Counter(kk).most_common(1)[0][0][2:].replace('_','')
    s=' '.join(D[x]['right']+D[x]['grp'] for x in t if x in D)
    return 'SOUND' if re.search('CSoundSystem|CASyncDecoder|PKCWide|CODA',s) else 'ENGINE' if re.search('CEngine|CRenderState',s) else 'STL' if re.search('std',g+s) else 'MIX'
# --- chains: pieces in an order that respects needs, easy kinds first, cut into kits
for t,z in sorted(chains,key=lambda c:-len(rows(c[0]))):
    own={x:i for i,q in enumerate(z) for x in q}
    pre=[{own[n] for x in q if x in D for n in D[x]['needs'] if n in own}-{i} for i,q in enumerate(z)]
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
                rr=rows(z[i]);return (-len(rr&r),{'K':0,'T':1,'G':1,'H':2,'M':3,'X':4}[kd[i]],-len(rr))
            ready.sort(key=score);took=False
            for i in ready:
                nr=r|rows(z[i]);kk=[kd[j] for j in cur+[i]]
                K='X' if ph else 'K' if 'K' in kk else 'H' if 'H' in kk else 'M' if 'M' in kk or 'X' in kk else 'T'
                if not cur or len(nr)<=CAP[K]:cur.append(i);r=nr;base=K;took=True;break
            if not took:break
        assert cur
        left-=set(cur);placed|=set(cur)
        k=mk([z[i] for i in cur],base,tag,1,chain=id(z))
        if prev:k['needs'].add(prev['tag'] and id(prev))
        prev=k
# --- loose units, grouped by family, families in address order; what waits for a fixed kit apart
def first(t):return min((x if x in D else x[1]) for x in t)
def bundle(us):
    b=C.defaultdict(list)
    for t in us:
        c=C.Counter(D[x]['grp'] if x in D else x[0] for x in t).most_common(1)[0][0];b[c].append(t)
    return sorted(b.values(),key=lambda v:min(map(first,v)))
for kd,us in loose.items():
    parts=C.defaultdict(list)
    for t in us:
        w=fixneed(t);pk='A' if kd in 'TGM' and any(q.startswith('A/') for q in drafts(t)) else ''
        if kd=='K':pk=C.Counter(x[0] for x in t if x not in D).most_common(1)[0][0]
        parts[('wait' if w else '',pk)].append(t)
    for (w,pk),v in parts.items():
        room=[k for k in KITS if k['kind']==kd and k['chain'] and not k['needs']] if 0 else []
        tot=len({f for t in v for f in rows(t)});n=max(1,round(tot/CAP[kd]+.2));lim=min(CAP[kd]*1.15,tot/n+3)
        bins=[];cur=[];r=set()
        for b in bundle(v):
            for t in sorted(b,key=first):
                nr=r|rows(t)
                if cur and len(nr)>lim:bins.append(cur);cur=[];nr=set(rows(t))
                cur.append(t);r=nr
        if cur:bins.append(cur)
        for b in bins:mk(b,kd,{'T':'TEXT','G':'GDEL','M':'MIX','H':'HEAD','X':'HARD','K':pk[2:].replace('_','')}[kd] if pk!='A' else 'DRAFT',{'K':0,'T':3,'G':4,'M':5,'H':2,'X':6}[kd]+(.5 if w else 0)-(3 if pk=='A' else 0))
# fill small kits together: same kind, both without needs
def size(k):return len(rows(k['items']))
ch=True
while ch:
    ch=False
    for k in sorted(KITS,key=size):
        if k['needs'] or any(id(k) in j['needs'] for j in KITS):
            tgt=[]
        if size(k)>=.45*CAP[k['kind']] or k['needs']:continue
        ok={'K':'K','T':'TM','G':'G','M':'MH','H':'HM','X':'X'}[k['kind']]
        c=[j for j in KITS if j is not k and j['kind'] in ok and size(j)+size(k)<=CAP[j['kind']]*1.2 and (j['fix']>=k['fix'] or not j['chain'])
           and not (j['needs'] and any(id(k) in q['needs'] for q in KITS))]
        if any(id(k) in q['needs'] for q in KITS):continue          # head of a chain keeps its place
        c=[j for j in c if j['kind']==k['kind']] or c
        if c:
            j=min(c,key=lambda j:(j['fix']!=k['fix'],not j['chain'] is None,size(j)))
            j['items']+=k['items'];j['fix']|=k['fix'];KITS.remove(k);ch=True;break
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
FL={'C_LASTTABLES_1':3,'C_LASTTABLES_2':3,'C_ACTIONDTOR_1':4,'C_SHARED_3':4,'C_GETSUBDEF_1':3,'C_GETSUBDEF_2':4,'C_GETSUBDEF_3':3,'C_HOMENAME_4':1,'C_ONEFILE_2':1,'C_WEATHER_1':2,'C_COMPDELETE_1':2}
FN={k:set() for k in FIXED};FN['C_COMPDELETE_1']={'C_GETSUBDEF_3'};order=list(FL)
for i,a in enumerate(order):
    for b in order[i+1:]:
        if FIXED[a]&FIXED[b]:FN[b].add(a)
FN['C_GETSUBDEF_2'].add('C_GETSUBDEF_1')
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
    cnt[k['tag']]+=1;k['name']='N_%s_%d'%(k['tag'],cnt[k['tag']]);byid[id(k)]=k['name']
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
# --- schedule: a free lane takes the best ready kit; tail = longest chain behind a kit
suc=C.defaultdict(set)
for k in J:
    for n in J[k]['needs']:suc[n].add(k)
import functools
@functools.lru_cache(None)
def tail(k):return J[k]['h']+max([tail(s) for s in suc[k]] or [0])
FIRST={'C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1'}
if 'N_GDEL_2' in J:J['N_GDEL_2']['needs'].add('N_GDEL_1');suc['N_GDEL_1'].add('N_GDEL_2')
free={1:0.,2:0.,3:0.,4:0.};end={};todo=set(J);SEQ=[];clane={}
while todo:
    l=min(free,key=lambda x:(free[x],x));now=free[l]
    r=[k for k in todo if all(n in end and end[n]<=now+1e-9 for n in J[k]['needs']) and J[k]['lane'] in(None,l) and (J[k]['chain'] is None or clane.get(J[k]['chain'],l)==l)
       and not(l>2 and any(x not in D for x in J[k]['items']))]
    if not r:
        nx=[e for e in end.values() if e>now+1e-9]+[v for v in free.values() if v>now+1e-9]
        free[l]=min(nx);continue
    k=min(r,key=lambda k:(k not in FIRST,J[k]['kind']!='F',J[k]['pri'] if J[k]['kind']=='K' else 0 if 'DRAFT' in k else 1,-tail(k) if J[k]['chain'] or suc[k] else 0,J[k]['pri'],[int(q) if q.isdigit() else q for q in re.split(r'(\d+)',k)]))
    J[k]['lane']=l;J[k]['start']=now;end[k]=free[l]=now+J[k]['h'];todo.discard(k);SEQ.append(k)
    if J[k]['chain'] is not None:clane[J[k]['chain']]=l
LAY={}
def why(k):
    j=J[k];it=j['items'];g=C.Counter(D[x]['grp'] for x in it if x in D);o=[]
    if j['kind']=='F':
        o.append({'C_LASTTABLES_1':'read and accepted, only the checks are missing: first on machine 2','C_LASTTABLES_2':'read and accepted, only the checks are missing','C_ACTIONDTOR_1':'read and accepted, only the checks are missing: first on machine 2',
          'C_SHARED_3':'open kit of machine 2; the sort and list rows behind it wait for it','C_GETSUBDEF_1':'open kit of machine 2; changes CTCEnemy.h; later kits edit the same rows','C_GETSUBDEF_2':'open kit of machine 2; stands on C_GETSUBDEF_1',
          'C_GETSUBDEF_3':'open kit of machine 2; C_COMPDELETE_1 stands on it','C_ONEFILE_2':'finished draft CB2/r/C_ONEFILE_2 (57 files, all apply); changes fable_string.h, so before every other string kit','C_WEATHER_1':'finished draft CB2/r/C_WEATHER_1 (41 files, all apply); changes three engine headers that later kits touch',
          'C_HOMENAME_4':'finished draft CB2/r/C_HOMENAME_4 (9 files, all apply); cures four addresses','C_COMPDELETE_1':'finished draft CB1/k/C_COMPDELETE_1; changes fable_map.h, waits for C_GETSUBDEF_3'}[k])
        return o[0]
    dr=drafts(it);d=[q for q,_ in dr.most_common(6)]
    if j['kind']=='K' or any(x not in D for x in it):o.append('stands on hunks of the prepared kit(s) that still apply, the other hunks are made anew')
    elif suc[k]:o.append('other kits wait for it')
    if j['kind']=='G' :o.append('thin ??_G rows, never compiled: '+('trial of the form, the second kit waits for it' if k=='N_GDEL_1' else 'after the trial kit'))
    if j['kind']=='T':o.append('text only, safest and largest')
    if any('/include/' in f for f in j['files']):o.append('all edits of its headers are here, so their readers are compared once')
    if eff(it)==3 and j['kind']=='X':o.append('hard rows, kept away from the easy ones')
    if any(n[0]=='N' for n in j['needs']):o.append('shares rows with the kit it needs')
    if d:o.append('drafts: '+', '.join(d)+(' and %d more, named in the edits'%(len(dr)-6) if len(dr)>6 else ''))
    b=[l for l in KN if l[0] in {x[0] for x in it if x not in D} and any(x not in D and x[1]==l[1] for x in it)]
    if b:o.append('correct the prepared text of '+' '.join(l[1] for l in b)+' (KITNAMES.tsv)')
    o.append('families: '+'; '.join('%s (%d)'%x for x in g.most_common(3)))
    return '. '.join(o)
KN=[l.split('\t') for l in open(ORD+'KITNAMES.tsv').read().split('\n')[1:] if l]
if __name__=='__main__':
    pickle.dump((J,SEQ,end,LATER,INKIT),open(ORD+'plan.pkl','wb'))
    with open(ORD+'ORDER.tsv','w') as o, open(ORD+'KIT_FILES.tsv','w') as q:
        o.write('seq\tbuilder lane\tkit\tkind\taddresses\tedited files\tshared headers\teffort\tneeds kits\twhy here\n');q.write('kit\tfile\n')
        KD={'F':'open kit','T':'text only','G':'thin ??_G rows','M':'small models','H':'shared header','K':'prepared name kit, refreshed','X':'hard'}
        for i,k in enumerate(SEQ,1):
            j=J[k];a=sorted([x for x in j['items'] if x in D]+[x for x in INKIT if INKIT[x]==k])
            h=sorted(f.replace('rebuild/include/','') for f in j['files'] if '/include/' in f)
            o.write('\t'.join([str(i),str(j['lane']),k,KD[j['kind']],','.join(a) or '-',str(len(j['files'])),', '.join(h) or '-',str(eff(j['items'])) if j['items'] else '-',', '.join(sorted(j['needs'])) or '-',why(k)])+'\n')
            for f in sorted(j['files']):q.write(k+'\t'+f+'\n')
    with open(ORD+'LATER.tsv','w') as o:
        o.write('address\tright name\treason\n')
        for a in sorted(LATER):o.write('%s\t%s\t%s\n'%(a,D[a]['right'],LATER[a].replace('\n',' ').replace('\t',' ')))
        for l in open(ORD+'STL_RIGHT.tsv').read().split('\n')[1:]:
            if l and l.split('\t')[0] not in D:o.write(l+'\n')
    for k in SEQ:
        j=J[k];print('%5.2f L%d %-15s %s rows %3d addr %3d hunks %2d hdr %2d e%s needs %s'%(j['start'],j['lane'],k,j['kind'],sum(map(row,j['files'])),len([x for x in j['items'] if x in D]),len([x for x in j['items'] if x not in D]),len([f for f in j['files'] if '/include/' in f]),eff(j['items']) if j['items'] else '-',' '.join(sorted(j['needs']))))
    for l in range(1,5):
        ks=[k for k in SEQ if J[k]['lane']==l];print('lane',l,len(ks),'kits',len({f for k in ks for f in J[k]['files'] if row(f)}),'rows',len([x for k in ks for x in J[k]['items'] if x in D])+sum(INKIT[a] in ks for a in INKIT),'addresses',sum(J[k]['h'] for k in ks),'h, ends',free[l])
    c=max(J,key=tail);cp=[c]
    while suc[c]:c=max(suc[c],key=tail);cp.append(c)
    print('critical path',tail(cp[0]),'h:',' -> '.join(cp));idle=sum(free.values())-sum(j['h'] for j in J.values())
    print(len(SEQ),'kits, hours',sum(j['h'] for j in J.values()),'idle',idle,'later',len(LATER),C.Counter(j['kind'] for j in J.values()),'rows',len({f for k in J for f in J[k]['files'] if row(f)}))
    print('needs on LATER',[(a,n,LATER[n][:60]) for a in D if a not in LATER for n in D[a]['needs'] if n in LATER][:20])
