"""model2.py: the work items. N: address (string), hunk of a prepared name kit ('C_..',row); W: ('W',row). Fixed kits = early header kits + open / finished kits.
Atoms = what must be built together. (From the draft planner's model.py; new: W rows, header kits, thin rows.)"""
from conf import *
import pickle,wdata
P,_=pickle.load(open(S+'tmp1/na/P.pkl','rb'))
D=naming();WR,SRC,WDIFF=wdata.load();SX,TX=index()
AUT=set()
for l in open(ORD+'AUTO_THIN.tsv').read().split('\n')[1:] if os.path.exists(ORD+'AUTO_THIN.tsv') else ():        # rows that auto/ makes thin
    if l:wdata.NEWTHIN.setdefault(*l.split('\t'));AUT.add(l.split('\t')[0])
for t,h in wdata.NEWTHIN.items():                                         # rows that their drafts make thin
    if (t in AUT or not WR[t]['later']) and h not in thin().get(t,()):hosts();thin().setdefault(t,[]).append(h);hosts()[h].append(t)
tsv(ORD+'NEWTHIN.tsv',[('thin row','host')]+sorted((t,h) for t,h in wdata.NEWTHIN.items() if t in AUT or not WR[t]['later']))
SKIPF={DN}
NAMEKITS=['C_R4NAMES_01','C_R4NAMES_02','C_R4NAMES_03','C_R4NAMES_07','C_R4NAMES_08','C_R3PLAIN_3','C_IPTR_2']
# --- early header kits: every header that is off by default
HK=C.OrderedDict([('C_WHDR_STL',set()),('C_WHDR_ENG',set())]);HF={};HNEW=C.defaultdict(set);HBAD={}
for l in open(ORD+'HDR_FILES.tsv').read().split('\n')[1:]:
    if l:
        h,new,off,sw,who,_=(l.split('\t')+['']*6)[:6]
        if off=='unchanged':continue
        f='rebuild/include/'+h;HF[f]=off
        if off=='yes':HK['C_WHDR_STL' if h.startswith('stlport/') else 'C_WHDR_ENG'].add(f)
        else:HBAD[f]=who
        for x in sw.split(','):
            if x!='-' and not x.endswith('_H'):HNEW[x].add(f)
        if new=='yes':HNEW[os.path.basename(h)].add(f)
FIXED=C.OrderedDict((k,v) for k,v in HK.items())
NSW=C.defaultdict(set)                                                  # source file of N or of a hunk kit -> suppliers of the switches its patch turns on (nhdr.py): header files and fixed kits
for l in open(ORD+'NHDR.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2] in('header','fixed kit'):NSW[q[0]].add(q[3])
for l in open(ORD+'AUTO.tsv',errors='surrogateescape').read().split('\n')[1:] if os.path.exists(ORD+'AUTO.tsv') else ():        # texts of auto/: the switches and new headers they use
    f=l.split('\t')[0]
    if f and os.path.exists(ORD+'auto/'+f):
        for x in set(re.findall(r'\bFABLE_\w+\b|\b\w+\.(?:h|inl)\b',rd(ORD+'auto/'+f)))&set(HNEW):NSW[f]|=HNEW[x]
for k in ['C_LASTTABLES_1','C_ACTIONDTOR_1','C_LASTTABLES_2','C_GETSUBDEF_1','C_GETSUBDEF_3','C_GETSUBDEF_2','C_SHARED_3','C_COMPDELETE_1','C_HOMENAME_4','C_ONEFILE_2','C_WEATHER_1']:FIXED[k]=set()
def allsrc(a):return [x[a] for x in(SX,TX) if a in x]
KP=C.defaultdict(dict)
for l in open(OD+'KITPATCH.tsv').read().split('\n')[1:]:
    if l:k,f,s=l.split('\t');KP[k][re.sub(r'^b/','',f)]=s
last={}
for l in open(W+'rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    x=l.rstrip('\n').split('\t')
    if len(x)>5:
        for a in re.findall(r'(?<![0-9a-f])[0-9a-f]{8}(?![0-9a-f])',x[2].lower()):last[a]=(x[1],x[4].strip(),x[5])
        for h in re.findall(r'(?:rebuild/include/)?((?:engine|stlport|libpk)/\w+\.h)',x[2]):last['rebuild/include/'+h]=(x[1],x[4].strip(),x[5])
LANDED=set()
for a,(w,st,n) in last.items():
    m=re.search(r'C_[A-Z0-9]+_\d+[A-Z]?',n)
    if w=='C' and m and m[0] in FIXED and m[0] not in KP:
        if st=='claimed':FIXED[m[0]].update([a] if a.endswith('.h') else allsrc(a))
        elif st=='done':LANDED.add(m[0])
if 'C_LASTTABLES_2' not in LANDED:
    for a in('00557340','00557350','006f89f0'):
        for f in allsrc(a):FIXED['C_LASTTABLES_1'].discard(f);FIXED['C_LASTTABLES_2'].add(f)
if 'C_LASTTABLES_1' not in LANDED:
    for a in('00d907b0','00d90b30'):FIXED['C_LASTTABLES_1'].update(allsrc(a))
for k in FIXED:
    if k in KP:FIXED[k]={f for f,s in KP[k].items() if s!='already in'}
for k in FIXED:                                                         # a header that an open kit without a text here changes: its new switches go with their rows, after that kit
    if k not in HK and k not in KP:
        for g in HK:
            for f in HK[g]&FIXED[k]:HK[g].discard(f);HF[f]='late';HBAD.setdefault(f,'after '+k)
for k in [k for k in HK if not HK[k]]:del HK[k]
for k in [k for k in FIXED if not FIXED[k]]:del FIXED[k]                      # landed: gone from the plan
# --- hunk items
HI=C.OrderedDict();PFILE={k:S+'lanes/CB2/r/%s/ktest.patch'%k for k in NAMEKITS+['C_ONEFILE_2','C_WEATHER_1','C_HOMENAME_4']};PFILE['C_COMPDELETE_1']=S+'lanes/CB1/k/C_COMPDELETE_1.patch'
for k in NAMEKITS:
    for f,s in KP[k].items():
        a=fa(f)
        if s=='already in' or not a:continue
        it=HI.setdefault((k,a),{'kit':k,'a':a,'files':set(),'state':{}});it['files'].add(f);it['state'][f]=s
    for part in re.split(r'(?m)^diff --git ',rd(PFILE[k]))[1:]:
        f=re.match(r'a/(\S+)',part)[1];a=fa(f)
        if (k,a) in HI and row(f):
            HI[(k,a)]['leaf']=bool(re.search(r'^\+// Leaf:',part,re.M))
            for h in re.findall(r'^\+\s*#\s*include "([^"]+)"',part,re.M):
                if 'SizeDeletingDtor' in h:HI[(k,a)]['files'].add('rebuild/include/engine/CIntelligentPointer_SizeDeletingDtor.h')
# --- what is no work
INKIT={};LATER={}
for a,d in D.items():
    ks=[n for n in d['needs'] if n[0]=='C' and '_' in n]
    if d['kind']=='no-change':LATER[a]='no change needed: '+d['why'][:160]
    elif d['conf']=='low':LATER[a]='low confidence: '+d['why'][:160]
    elif d['kind']=='research-failed':LATER[a]='research failed'
    elif d['kind']=='in-kit':
        w=re.findall(r'C_[A-Z0-9]+_\d+[A-Z]?',d['why']);fx=[k for k in ks if k in FIXED] or [k for k in w if k in FIXED]
        if fx:INKIT[a]=fx[0]
        elif ('C_FILLINSERT_1' in ks or 'C_FILLINSERT_1' in w) and not any('nothing to do' not in e.get('how','x') for e in d['edits']):LATER[a]='landed with C_FILLINSERT_1: check only'
        elif set(ks+w)&LANDED:LATER[a]='landed with '+sorted(set(ks+w)&LANDED)[0]+': check only'
    elif a=='00b83b00':LATER[a]='landed with C_FILLINSERT_1: check only'
WLATER={r:w['later'] for r,w in WR.items() if w['later']}
WI={('W',r):w for r,w in WR.items() if not w['later']}
isN=lambda x:isinstance(x,str);isW=lambda x:not isN(x) and x[0]=='W';isH=lambda x:not isN(x) and x[0]!='W'
EDITED=set()                                                             # files that some item changes (filled below)
@functools.lru_cache(None)
def wneeds_hdr(r):
    """fixed header kits whose new switches or new files the draft of this row uses; headers of W that change for everybody"""
    k=set();h=set()
    for f in WR[r]['files']:
        if f not in SRC:continue
        w=set(re.findall(r'\bFABLE_\w+\b|\b\w+\.(?:h|inl)\b',rd(SRC[f]['path'])))
        for x in w&set(HNEW):
            for g in HNEW[x]:(k if HF[g]=='yes' else h).add(g)
    b=WR[r].get('b')
    for g,who in HBAD.items():
        if any(os.path.basename(g) in str(x) for x in WR[r]['hdr']) :h.add(g)
    return k,h
def nsw(fs):
    """(fixed kits to wait for, headers to take along) for the switches that the patches of these files turn on"""
    k=set();h=set()
    for f in fs:
        for g in NSW.get(f,()):
            if g in FIXED:k.add(g)
            elif HF.get(g)=='yes':k|={q for q in HK if g in HK[q]}
            elif g in HF and HF[g]!='unchanged':h.add(g)
    return k,h
def _files(x):
    if isN(x):
        d=D[x];o={e['f'] for e in d['edits']}-SKIPF|set(d['hdr'])
        for n in d['needs']:
            if n not in D and re.fullmatch('[0-9a-f]{8}',n):o|={f for f in allsrc(n) if row(f)}
        return o|nsw(o)[1]
    if isH(x):return set(HI[x]['files'])|nsw(HI[x]['files'])[1]
    return set(WI[x]['files'])|wneeds_hdr(x[1])[1]
_fc={}
def ifiles(x):
    if x not in _fc:_fc[x]=_files(x)
    return _fc[x]
def ineeds(x):
    """other items that must come before or together"""
    if isN(x):return [n for n in D[x]['needs'] if n in D and n not in LATER and n not in INKIT]
    if isW(x):
        o=[]
        for n in WI[x]['needs']+WI[x]['names']:
            if n==x[1]:continue
            if n in D and n not in LATER and n not in INKIT:o.append(n)
            if ('W',n) in WI and n in WI[x]['needs']:o.append(('W',n))
        return o
    return []
def fxneeds(x):
    """fixed kits this item waits for (files of theirs come on top in plan2)"""
    if isN(x):return {n for n in D[x]['needs'] if n in FIXED}|{INKIT[n] for n in D[x]['needs'] if n in INKIT}|nsw(ifiles(x))[0]
    if isH(x):return nsw(ifiles(x))[0]
    if isW(x):return {k for k in HK if wneeds_hdr(x[1])[0]&HK[k]}
    return set()
class UF(dict):
    def f(s,x):
        s.setdefault(x,x)
        while s[x]!=x:s[x]=s[s[x]];x=s[x]
        return x
    def u(s,a,b):s[s.f(a)]=s.f(b)
def items():return [a for a in D if a not in LATER and a not in INKIT]+list(HI)+list(WI)
def eff1(x):return D[x]['effort'] if isN(x) else WI[x]['eff'] if isW(x) else 2
def grp(x):return D[x]['grp'] if isN(x) else 'W '+WI[x]['grp'] if isW(x) else x[0]
def adr(x):return x if isN(x) else x[1]
THINPAIR=[]                                                              # (thin row file, host file) where both are changed
def atoms(thin_union=True):
    u=UF();FI=C.defaultdict(list)
    for x in items():
        u.f(x)
        for f in ifiles(x):FI[f].append(x)
        for n in ineeds(x):u.u(x,n)
    for i,it in HI.items():
        if it.get('leaf'):
            for us in P.get(it['a'],{}).values():
                for r in us:
                    if (it['kit'],r) in HI:u.u(i,(it['kit'],r))
    for f,v in FI.items():
        for x in v[1:]:u.u(v[0],x)
    THINPAIR.clear()
    for t,hs in thin().items():                                          # an edited thin row and its edited host: the host's kit holds the thin row too
        ft=SX.get(t)
        for h in hs:
            fh=SX.get(h)
            if ft in FI and fh in FI:
                THINPAIR.append((ft,fh))
                if thin_union:u.u(FI[ft][0],FI[fh][0])
    for g in TOGETHER:
        x=[i for i in items() if adr(i) in g.split()]
        for i in x[1:]:u.u(x[0],i)
    for a,d in D.items():
        if a in LATER or a in INKIT:continue
        for k in d['needs']+re.findall(r'C_[A-Z0-9]+_\d+',d['why'] if d['kind']=='in-kit' else ''):
            if k in NAMEKITS:
                for r in {a}|{r for s,us in P.get(a,{}).items() if s!=d['right'] for r in us}:
                    if (k,r) in HI:u.u(a,(k,r))
    g=C.defaultdict(list)
    for x in list(u):g[u.f(x)].append(x)
    return list(g.values())
rows=lambda t:{f for x in t for f in ifiles(x) if row(f)}
hd=lambda t:{f for x in t for f in ifiles(x) if '/include/' in f}
if __name__=='__main__':
    print({k:len(v) for k,v in FIXED.items()},'landed',LANDED,'N later',len(LATER),'in open kits',C.Counter(INKIT.values()),'W work',len(WI),'W later',len(WLATER))
    for tu in(False,True):
        A=atoms(tu);sz=sorted(((len(rows(t)),sum(map(isN,t)),sum(map(isW,t)),sum(map(isH,t))) for t in A),reverse=True);print('thin union',tu,len(A),'atoms (rows, N, W, hunks)',sz[:16],'thin pairs',len(THINPAIR))
    allf={f for t in A for x in t for f in ifiles(x)};print('files',len(allf),'rows',sum(map(row,allf)))
    for k,v in FIXED.items():
        x=v&allf;print('fixed',k,'files',len(v),'shared with the work',len(x),[os.path.basename(f) for f in x if '/include/' in f])
    print('W rows that wait for a header kit',sum(bool(fxneeds(x)) for x in WI))
