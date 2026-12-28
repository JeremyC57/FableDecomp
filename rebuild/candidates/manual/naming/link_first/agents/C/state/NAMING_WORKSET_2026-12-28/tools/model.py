"""model.py: the work items. address items (jsonl), hunk items (row files of the prepared name kits), fixed prepared kits. Atoms = what must be built together."""
from common import *
import pickle
P,H=pickle.load(open(S+'tmp1/na/P.pkl','rb'));IT=pickle.load(open(S+'tmp1/ws/items.pkl','rb'))
R=load();D={d['a']:d for d in R}
SKIPF={'rebuild/oracles/descriptive_names.tsv'}
row=lambda f:'/src/compiled/' in f
fa=lambda f:(re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f) or [None,None])[1]
NAMEKITS=['C_R4NAMES_01','C_R4NAMES_02','C_R4NAMES_03','C_R4NAMES_07','C_R4NAMES_08','C_R3PLAIN_3','C_IPTR_2']
FIXED=C.OrderedDict((k,set()) for k in ['C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1','C_GETSUBDEF_1','C_GETSUBDEF_2','C_GETSUBDEF_3','C_SHARED_3','C_COMPDELETE_1','C_HOMENAME_4','C_ONEFILE_2','C_WEATHER_1'])
DONE={'C_FILLINSERT_1','C_EMPTYSCRIPT_1','C_PKTABLES_1','C_PKTABLES_2','C_PKTABLES_5','C_PKLISTS_1','C_DRIVERTAB_1','C_CODASOURCE_1','C_CODASOURCE_2','C_LHNET_2'}
def allsrc(a):
    f=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))+glob.glob(W+'rebuild/tests/%s/%s/*_%s_test.cpp'%(a[:2],a[2:4],a));return [x[len(W):] for x in f]
KP=C.defaultdict(dict)
for l in open(ORD+'KITPATCH.tsv').read().split('\n')[1:]:
    if l:k,f,s=l.split('\t');KP[k][re.sub(r'^b/','',f)]=s
# --- fixed kits: patch files where a patch is here, else the claimed rows (newest claim of a row wins) plus the brief's rows
last={}
for l in open(W+'rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    x=l.rstrip('\n').split('\t')
    if len(x)>5:
        for a in re.findall(r'(?<![0-9a-f])[0-9a-f]{8}(?![0-9a-f])',x[2].lower()):last[a]=(x[1],x[4].strip(),x[5])
        for h in re.findall(r'(?:rebuild/include/)?((?:engine|stlport|libpk)/\w+\.h)',x[2]):last['rebuild/include/'+h]=(x[1],x[4].strip(),x[5])
REST=C.defaultdict(set)
for a,(w,st,n) in last.items():
    if w=='C' and st=='claimed':
        m=re.search(r'C_[A-Z0-9]+_\d+[A-Z]?',n)
        if m:
            fs=[a] if a.endswith('.h') else allsrc(a)
            if m.group(0) in FIXED and m.group(0) not in KP:FIXED[m.group(0)].update(fs)
            else:REST[m.group(0)].update(fs)
for a in('00557340','00557350','006f89f0'):
    for f in allsrc(a):FIXED['C_LASTTABLES_1'].discard(f);FIXED['C_LASTTABLES_2'].add(f)
for a in('00d907b0','00d90b30'):FIXED['C_LASTTABLES_1'].update(allsrc(a))
for k in FIXED:
    if k in KP:FIXED[k]={f for f,s in KP[k].items() if s!='already in'}
# --- hunk items
HI=C.OrderedDict()   # id -> dict(files, kit, a, state)
for k in NAMEKITS:
    t=''
    for f,s in KP[k].items():
        if s=='already in':continue
        a=fa(f)
        if not a:continue
        it=HI.setdefault((k,a),{'kit':k,'a':a,'files':set(),'state':set()});it['files'].add(f);it['state'].add(s)
    txt=open(S+'lanes/CB2/r/%s/ktest.patch'%k,errors='replace').read()
    for part in re.split(r'(?m)^diff --git ',txt)[1:]:
        f=re.match(r'a/(\S+)',part).group(1);a=fa(f)
        if (k,a) in HI and row(f):
            HI[(k,a)]['leaf']=bool(re.search(r'^\+// Leaf:',part,re.M))
            for h in re.findall(r'^\+\s*#\s*include "([^"]+)"',part,re.M):
                if 'SizeDeletingDtor' in h:HI[(k,a)]['files'].add('rebuild/include/engine/CIntelligentPointer_SizeDeletingDtor.h')
# --- where an address goes when a fixed kit cures it, and what is not work
INKIT={};LATER={}
for d in R:
    a=d['a'];ks=[n for n in d['needs'] if n[0]=='C' and '_' in n]
    if d['kind']=='no-change':LATER[a]='no change needed: '+d['why'][:160]
    elif d['conf']=='low':LATER[a]='low confidence: '+d['why'][:160]
    elif d['kind']=='research-failed':LATER[a]='research failed'
    elif d['kind']=='in-kit':
        fx=[k for k in ks if k in FIXED]
        w=re.findall(r'C_[A-Z0-9]+_\d+[A-Z]?',d['why'])
        fx=fx or [k for k in w if k in FIXED]
        if fx:INKIT[a]=fx[0]
        elif ('C_FILLINSERT_1' in ks or 'C_FILLINSERT_1' in w) and not any('nothing to do' not in e.get('how','x') for e in d['edits']):LATER[a]='landed with C_FILLINSERT_1: check only'
    elif a=='00b83b00':LATER[a]='landed with C_FILLINSERT_1: check only'
_fc={}
def files(a):                               # edited files, changed headers, and the source of a needed row that has no decision of its own
    if a not in _fc:
        x={e['f'] for e in D[a]['edits']}-SKIPF|set(D[a]['hdr'])
        for n in D[a]['needs']:
            if n not in D and re.fullmatch('[0-9a-f]{8}',n):x|={f for f in allsrc(n) if row(f)}
        _fc[a]=x
    return _fc[a]
class UF(dict):
    def f(s,x):
        s.setdefault(x,x)
        while s[x]!=x:s[x]=s[s[x]];x=s[x]
        return x
    def u(s,a,b):s[s.f(a)]=s.f(b)
def atoms():
    u=UF();FI=C.defaultdict(list)
    for a in D:
        if a in LATER or a in INKIT:continue
        u.f(a)
        for f in files(a):FI[f].append(a)
        for n in D[a]['needs']:
            if n in D and n not in LATER and n not in INKIT:u.u(a,n)
    for i,it in HI.items():
        u.f(i)
        for f in it['files']:FI[f].append(i)
        if it.get('leaf'):                                    # a hunk that renames a function goes with the hunks of its users
            for us in P.get(it['a'],{}).values():
                for r in us:
                    if (it['kit'],r) in HI:u.u(i,(it['kit'],r))
    for f,v in FI.items():
        for x in v[1:]:u.u(v[0],x)
    for a,d in D.items():                                     # an address that a name kit cures goes with that kit's hunks of its rows
        if a in LATER or a in INKIT:continue
        for k in d['needs']+re.findall(r'C_[A-Z0-9]+_\d+',d['why'] if d['kind']=='in-kit' else ''):
            if k in NAMEKITS:
                rs={a}|{r for s,us in P.get(a,{}).items() if s!=d['right'] for r in us}
                for r in rs:
                    if (k,r) in HI:u.u(a,(k,r))
    g=C.defaultdict(list)
    for x in list(u):g[u.f(x)].append(x)
    return list(g.values())
def ifiles(x):return files(x) if x in D else HI[x]['files']
if __name__=='__main__':
    print({k:len(v) for k,v in FIXED.items()},'later',len(LATER),'inkit',C.Counter(INKIT.values()));print('resting kits',{k:len(v) for k,v in REST.items()})
    A=atoms();sz=sorted(((len({f for x in t for f in ifiles(x) if row(f)}),len([x for x in t if x in D]),len([x for x in t if x not in D])) for t in A),reverse=True)
    print(len(A),'atoms (rows, addresses, hunks):',sz[:25])
    allf={f for t in A for x in t for f in ifiles(x)};print('files',len(allf),'rows',sum(map(row,allf)))
    for k,v in REST.items():
        x=v&allf
        if x:print('resting kit',k,'shares',len(x),sorted(map(os.path.basename,x))[:6])
    for k,v in FIXED.items():
        x=v&allf;print('fixed kit',k,'files',len(v),'shared with the work',len(x),'atoms',sum(any(ifiles(i)&v for i in t) for t in A),[os.path.basename(f) for f in x if '/include/' in f])
    big=sorted(A,key=lambda t:-len({f for x in t for f in ifiles(x) if row(f)}))[:6]
    for t in big:print(C.Counter(D[x]['grp'] if x in D else x[0] for x in t).most_common(8),C.Counter(D[x]['effort'] for x in t if x in D))
