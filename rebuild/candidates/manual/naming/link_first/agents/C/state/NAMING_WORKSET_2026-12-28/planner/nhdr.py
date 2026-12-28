"""nhdr.py: header hunks that the prepared naming patches need but that no edit of N names. A patch that turns on a switch (#define FABLE_x) which no header of the tree, of the W folders or of an
open kit reads is looked up in the whole patch library; the hunks that define the switch go to nhdr/inc_N_*/, from where merge_hdr.py takes them. NHDR.tsv (file, switch, state, supplier, patch)."""
from patches import *
import shutil
SW=re.compile(r'\bFABLE_\w+');DEF=re.compile(r'^\+\s*#\s*define\s+(FABLE_\w+)',re.M);RDM=re.compile(r'^\s*#\s*(?:if|elif|ifdef|ifndef)\b(.*)$',re.M);ADD=re.compile(r'^\+\s*#\s*(?:if|elif|ifdef|ifndef)\b(.*)$',re.M)
PF={k:S+'lanes/CB2/r/%s/ktest.patch'%k for k in ['C_ONEFILE_2','C_WEATHER_1','C_HOMENAME_4']};PF['C_COMPDELETE_1']=S+'lanes/CB1/k/C_COMPDELETE_1.patch'
NK=['C_R4NAMES_01','C_R4NAMES_02','C_R4NAMES_03','C_R4NAMES_07','C_R4NAMES_08','C_R3PLAIN_3','C_IPTR_2']
def reads(t,rx=RDM):return {x for l in rx.findall(t) for x in SW.findall(l)}
def hunksof(h):
    p=re.split(r'(?m)^(?=@@ )',h);return p[0],p[1:]
def main():
    shutil.rmtree(ORD+'nhdr',ignore_errors=True);os.makedirs(ORD+'nhdr');U=C.defaultdict(set)      # switch -> {(file, patch)}
    known=set();IK={};WAIT=set()
    for r in [W+'rebuild/include']+[x for r in INC_ROOT if 'nhdr' not in r for x in glob.glob(r+'inc_*')]:
        for d,_,fs in os.walk(r):
            for f in fs:
                if f.endswith(('.h','.inl')):
                    q=reads(rd(d+'/'+f))
                    if r!=W+'rebuild/include':                               # a switch that only a changed header of W has: the patch waits for that header
                        z=(d+'/'+f)[len(r)+1:].replace('tu/include/','')
                        for x in q-known:IK[x]=z
                    known|=q
    fx={}
    for k,p in PF.items():
        if os.path.exists(p):
            for f,h in parts(p).items():
                if '/include/' in f:
                    for x in reads(h,ADD):fx.setdefault(x,k)
    inctree={x for r in INC_ROOT if 'nhdr' not in r for x in glob.glob(r+'inc_*')};INCL=C.defaultdict(set);seen={}
    def there(h):
        if h not in seen:seen[h]=wt('rebuild/include/'+h) is not None or any(os.path.exists(d+q+h) for d in inctree for q in('/','/tu/include/'))
        return seen[h]
    def use(f,p,h,text=None):
        own=reads(h,ADD)
        for x in re.findall(r'^\+\s*#\s*include\s+"((?:engine|libpk|stlport)/[^"]+)"',h,re.M):
            if not there(x):INCL['rebuild/include/'+x].add(f)
        for x in set(DEF.findall(h)):
            if x in IK:WAIT.add((f,x,'header','rebuild/include/'+IK[x],p))
            if x not in known and x not in own:U[x].add((f,p))
    for a,d in naming().items():
        for e in d['edits']:
            if 'how' in e and 'new' not in e and HUNK.search(e['how']) and '/src/' in e['f']:
                for n in PQ.findall(e['how']):
                    p=patchfile(n)
                    if p and e['f'] in parts(p):use(e['f'],p,parts(p)[e['f']])
            for x in re.findall(r'#\s*include\s+"((?:engine|libpk|stlport)/[^"]+)"',e.get('new','')):
                if not there(x):INCL['rebuild/include/'+x].add(e['f'])
            for x in re.findall(r'#\s*define\s+(FABLE_\w+)',e.get('new','')):
                if x in IK:WAIT.add((e['f'],x,'header','rebuild/include/'+IK[x],'edit of '+a))
                if x not in known:U[x].add((e['f'],'edit of '+a))
    for k in NK:
        p=S+'lanes/CB2/r/%s/ktest.patch'%k
        if os.path.exists(p):
            for f,h in parts(p).items():
                if '/src/' in f:use(f,p,h)
    lib=[p for r in(W+'rebuild/candidates/manual/naming/link_first/agents/',S+'lanes/CB2/r/',S+'lanes/CB1/k/') for p in glob.glob(r+'**/*.patch',recursive=True) if p not in PF.values() and os.path.isfile(p)]
    G=C.defaultdict(list)                                                    # switch -> [(patch, header)]
    for p in lib:
        t=rd(p);w=set(SW.findall(t))&set(U)
        if not w:continue
        for f,h in parts(p).items():
            if '/include/' in f:
                for x in reads(h,ADD)&w:G[x].append((p,f))
    O=[('file','switch','state','supplier','patch')];sel=C.defaultdict(set);why={}
    pre=lambda a,b:len(os.path.commonprefix([a,b]))
    for x in sorted(U):
        if x in fx:why[x]=('fixed kit',fx[x],PF[fx[x]]);continue
        us=[p for _,p in U[x]];c=sorted(set(G.get(x,())),key=lambda q:(-max(pre(q[0],u) for u in us),q));got=None
        for p,f in c:
            if wt(f) is None:continue
            hd,hh=hunksof(parts(p)[f]);n=[i for i,h in enumerate(hh) if x in reads(h,ADD)]
            if patch(wt(f),hd+''.join(hh[i] for i in n)) is not None:got=(p,f,set(n));break
        if got:sel[got[0],got[1]]|=got[2];why[x]=('header',got[1],got[0])
        elif c:why[x]=('BY HAND: the header hunk no longer applies',c[0][1],c[0][0])
        else:why[x]=('no header reads it: no effect','-','-')
    for n,((p,f),ii) in enumerate(sorted(sel.items())):
        hd,hh=hunksof(parts(p)[f]);t=patch(wt(f),hd+''.join(hh[i] for i in sorted(ii)))
        if t is None:                                                        # the hunks do not go together: one folder each
            for i in sorted(ii):
                t=patch(wt(f),hd+hh[i])
                if t is not None:wr(ORD+'nhdr/inc_N_%d_%d/%s'%(n,i,f[len('rebuild/include/'):]),t)
        else:wr(ORD+'nhdr/inc_N_%d/%s'%(n,f[len('rebuild/include/'):]),t)
    # new headers that N names in `hdr`, that are not in the tree and that no edit writes: a patch that makes the file
    want=C.defaultdict(list)
    for a,d in naming().items():
        for h in d['hdr']:
            if wt(h) is None and not any(e['f']==h for e in d['edits']):want[h].append(a)
    by_edit={e['f'] for d in naming().values() for e in d['edits']}
    for h,A in INCL.items():
        if h not in by_edit:want[h]+=sorted({fa(f) or f for f in A}-set(want[h]))
    nn=0
    for h,A in sorted(want.items()):
        c=[(p,parts(p)[h]) for p in lib if h in rd(p) and h in parts(p) and '@@ -0,0' in parts(p)[h]];t=patch('',c[0][1]) if c else None
        if t:wr(ORD+'nhdr/inc_N_new/'+h[len('rebuild/include/'):],t);nn+=1
        if t:
            for f in sorted(INCL.get(h,())):O.append((f,os.path.basename(h),'header',h,c[0][0]))
        O.append((h,'-','new header' if t else 'NEW HEADER WITHOUT A TEXT',h,c[0][0] if c else ' '.join(A)))
    print('new headers named or included by N: %d, with a text in the patch library %d; without: %s'%(len(want),nn,[h.split('/')[-1] for h in want if not os.path.exists(ORD+'nhdr/inc_N_new/'+h[len('rebuild/include/'):])]))
    for x in sorted(U):
        for f,p in sorted(U[x]):O.append((f,x,*why[x]))
    O+=sorted(WAIT);tsv(ORD+'NHDR.tsv',O);print('switches of naming patches that no header reads: %d in %d files:'%(len(U),len({f for v in U.values() for f,_ in v})),dict(C.Counter(v[0] for v in why.values())),'; headers with taken hunks',len({f for _,f in sel}))
    for x,v in why.items():
        if v[0].startswith('BY HAND'):print('  by hand',x,v[1:])
main()
