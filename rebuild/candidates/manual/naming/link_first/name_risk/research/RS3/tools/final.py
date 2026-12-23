"""final.py: writes EDITS.tsv, GROUPS.tsv, OPEN.tsv, FOR_B.tsv, NAMES_ALL.tsv and diffs/<group>.diff from plan.pkl, work/handplan.pkl, PROVEN*.tsv, TABLES.tsv, SLOTS.tsv; prints the counts for REPORT.md.
Every input line (class table, slot) lands in exactly one of auto / hand / open / B / C / NE4."""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from common import *; from plan0 import VQ; import pickle,glob,subprocess,difflib,shutil,hashlib
from slots import slf,rowname; from rowfix import chain_of
THUNKS=[('0042982f','??_ECControllerDisconnect@NUISystem@@W3AEPAXI@Z'),('00429837','??_ECControllerDisconnect@NUISystem@@WBI@AEPAXI@Z'),('0042983f','??_ECYesNo@NUISystem@@W3AEPAXI@Z'),('00429847','??_ECYesNo@NUISystem@@WBI@AEPAXI@Z'),
 ('0042984f','??_ECOk@NUISystem@@W3AEPAXI@Z'),('00429857','??_ECOk@NUISystem@@WBI@AEPAXI@Z')]   # 0x00B4A480 (CEngineLightingManager, WM@) and 0x00BDAEC0 (CEngineLandscapeMemoryManager, W3) lie in account C's range
G='/home/user/FableDecomp'; os.chdir(ME)
P=pickle.load(open('plan.pkl','rb')); HP_=pickle.load(open('work/handplan.pkl','rb')); P.update(HP_)
PR={}
for f in ('PROVEN.tsv','for_c/PROVEN.tsv','work/PROVEN_chunk.tsv','work/PT2.tsv'):
    if os.path.exists(f):
        for q in R(f): PR[q['row']]=q
def sha(o): return hashlib.sha1(P[o]['new'].encode()).hexdigest()[:12]
names,bad,where=pickle.load(open('rownames.pkl','rb'))
rng=lambda o:'NE4' if '00c00000'<=o<'00c20000' else 'lib' if '00c20000'<=o<'00c60000' else 'C' if '00980000'<=o<'00c00000' or '00cd0000'<=o<'00f40000' else 'game'
changed=set(open('work/changed_since.txt').read().split('\n'))
L_=G+'/rebuild/candidates/manual/naming/link_first/agents/B/plans/lines/'; BL=C.defaultdict(set)
for f in glob.glob(L_+'*.tsv'):
    for q in R(f):
        if q['kind']=='source': BL[q['row']].add(os.path.basename(f)[:-4])
K1=set(q['row'] for q in R(L_+'K1_20.tsv')); EARLY={q['file_or_row'][-8:] if re.fullmatch(r'[0-9a-f]{8}',q['file_or_row'][-8:]) else '' for q in R('EARLY.tsv')}; CH=set(q['row'] for q in R('work/PROVEN_chunk.tsv'))
PMAN={'CEnginePrimitiveManagerDecal','CEnginePrimitiveManagerWeatherMask','CEnginePrimitiveManagerLines','CEnginePrimitiveManagerWeaponTrails','CEnginePrimitiveChangerManager','CEnginePrimitiveGroupManager'}
cls=lambda t:(re.match(r'\?\?_7((?:[^@]+@)+)@6B',t) or re.match(r'\?\?_7(.*)$',t)).group(1).rstrip('@')
rel=lambda o:'rebuild/'+P[o]['src'].split('/rebuild/')[1] if P.get(o,{}).get('src') else 'row '+o
import src as SRC_; SF=SRC_.SRC if hasattr(SRC_,'SRC') else {}
def path(o):
    if P.get(o,{}).get('src'): return rel(o)
    return 'rebuild/'+SF[o].split('/rebuild/')[1] if o in SF else 'row '+o
STAND=re.compile(r'CVtable_|CBase_|^T$|CBase$|_[0-9a-f]{8}|_Retail|Retail$|Stub|ThingPointer|PointerThing')
def instr(w,o):
    m=re.search(r'needs base header (\S+): (.*)',w)
    if 'no PDB class' in w: return 'the class has no PDB record: take the list of functions from the landed rows (tools/gen.py <table address> prints it) and declare them in this order'
    if w.startswith('the class') and 'CTypedListBase' in w: return 'the list class comes from libpk/PKCTRList.h: declare its functions there (work of the libpk headers)'
    if w.startswith('the class') and 'not in the row' in w: return 'the class comes from a shared header: add the missing virtual functions there (tools/gen.py <class> prints the block) or set the opt-in macro of the header'
    if 'bytes differ' in w: return 'the text written by the script changes the bytes of the own function; start from rows/ and change the destructor or the member declaration (see the row)'
    if w.startswith('compile:'): return 'the text written by the script does not compile: '+w[9:170]
    if m: return 'the shared header of the base lacks functions: %s'%m.group(0)[:150]
    if 'needs base' in w: return 'the row leaves out a base class: '+w[:140]
    if 'not a base in retail' in w: return 'the row derives the class from a wrong base: '+w[:150]
    return w[:200]
OPENW=re.compile(r'no PDB class|PDB has no function|one table name for')
cp={}                                                          # copy -> (category, group, reason)
CEV='CEventExpressionPerformedTo'
for q in VQ:
    t,o=q['table'],q['object']; r=P[o]; pr=PR.get(o); left={x[0]:x[2] for x in r.get('left',())}; g=rng(o); w=''
    if o in HP_: left={}
    good=pr and pr['verdict'].startswith('proven') and 'new' in r and pr['sha']==sha(o) and t not in left
    if o in EARLY: c=('B','0_early','')
    elif o in CH: c=('B','CHUNKEDFILE','')
    elif o in K1 or cls(t) in PMAN: c=('B','K1_20','')
    elif g=='C': c=('C','C','' if good else (left.get(t) or r.get('why') or (pr or {}).get('why','') or 'not compiled'))
    elif o in BL: c=('B','B_PLANS','')
    else:
        w=left.get(t) or r.get('why') or (pr['why'] if pr and pr['verdict']=='hand' else '') or ('' if good else 'not compiled')
        cat='auto' if good else 'open' if OPENW.search(w) else 'hand'
        if good and rel(o) in changed: cat,w='hand','the row changed on FullDecomp after the snapshot: run tools/rowfix.py on the new text'
        c=(cat,g,w)
    cp[(t,o)]=c
def fam(o):
    for n in P[o].get('classes',[]):
        c=n[1] if isinstance(n,(tuple,list)) else n
        ch=chain_of(c)
        ch=[x for x in ch if x not in('CBaseClass','CBaseObject','CBaseClassNonCopyable')]
        if ch: return ch[-1].split('::')[-1]
    return 'misc'
def group(o):
    g=rng(o)
    if g=='NE4': return 'NE4'
    if g=='lib': return 'LIBPK'
    if any('CIntelligentPointer' in t for t,_ in P[o].get('tabs',[])): return 'POINTERS'
    f=fam(o); return 'F_'+f
rows_=C.defaultdict(list)
for (t,o),c in cp.items():
    if c[0]=='auto': rows_[group(o)].append(o)
big={g for g,v in rows_.items() if len(set(v))>=8}
gname=lambda o:group(o) if group(o) in big or group(o) in('NE4','LIBPK','POINTERS') else 'F_other'
# ---- input lines
T=R('TABLES.tsv'); S_=R('SLOTS.tsv'); byt=C.defaultdict(list)
for (t,o),c in cp.items(): byt[t].append(c)
RK={'B':0,'C':1,'open':2,'hand':3,'auto':4}
def tabcat(t):
    cs=byt[t['table']]; co=t['closest_object']
    if co and rng(co)=='C': return 'C'
    k={c[0] for c in cs}
    if k<={'B'}: return 'B'
    if k<={'C'}: return 'C'
    k-={'B','C'}
    if not k: return 'B'
    return 'open' if 'open' in k else 'hand' if 'hand' in k else 'auto'
TC=[tabcat(t) for t in T]; slot1={}
dup=C.Counter(v[0] for v in bad.values() if len(v)==1 and v[0]!='None')
ALL={}
for (a,n),v in bad.items():
    if len(v)!=1 or v[0]=='None': continue
    new=v[0]
    ALL[a]=(n,new)
back=C.defaultdict(set)
for a,n in slf.items(): back[n].add(a)
clash={a for a,(n,new) in ALL.items() if dup[new]>1 or (back[new]-{a})}
OWN=pickle.load(open('work/owners.pkl','rb')); NP={q['row']:q for q in R('work/PROVEN_NAMES.tsv')}; SPL=pickle.load(open('work/nsplit.pkl','rb')); autor={o for (t,o),c in cp.items() if c[0]=='auto'}
def ownnew(o):
    m=re.search(r'own function: (\S+) -> (\S+)',(PR.get(o) or {}).get('respell',''))
    return m.group(2) if m else slf.get(o)
DONE={a for a,(n,new) in ALL.items() if a in autor and ownnew(a)==new}      # the text of the row gives it the right name already
NAUTO={a for a,q in NP.items() if q['verdict']=='proven' and a in ALL and a not in clash and not (q['method']=='thin' and OWN[a][1]=='edited' and q['owner'] not in autor)}
SC=[]; SG=C.Counter()
for s in S_:
    a=s['retail_address']; c=cp.get((s['table'],s['object'])) or (('auto' if a in ALL else 'hand','ROWNAME',''))   # the use is right, only the row is misnamed
    cat=c[0]
    if cat=='auto' and a in ALL:
        if a in clash: cat='B' if a in BL else 'hand'      # B renames that row
        elif rng(a)=='C': cat='C'
        elif a in BL: cat='B'
        elif a not in NAUTO and a not in DONE: cat='hand'
    SC.append(cat); SG[(cat,c[1])]+=1
print('TABLES',len(T),dict(C.Counter(TC)),'SLOTS',len(S_),dict(C.Counter(SC)),'copies',len(cp),dict(C.Counter(c[0] for c in cp.values())))
if __name__=='__main__' and '-n' not in sys.argv:
    def show(p): return subprocess.run(['git','-C',G,'show','FullDecomp:'+p],capture_output=True).stdout.decode('utf-8','replace')
    nl=C.Counter(); tl=C.Counter(); sl=C.Counter()                              # what a row closes: its own copies; a table line counts for the last row it needs
    for t,c in zip(T,TC):
        if c=='auto':
            os_=sorted(o for (x,o),k in cp.items() if x==t['table'] and k[0]=='auto'); 
            if os_: tl[os_[-1]]+=1
    for s,c in zip(S_,SC):
        if c=='auto' and s['retail_address'] in ALL and s['retail_address'] not in BL and s['retail_address'] not in DONE: nl[s['retail_address']]+=1          # closed by the edit of the row and the new name of the function
        elif c=='auto': sl[s['object']]+=1
    E=[]; D=C.defaultdict(list); shutil.rmtree('diffs',ignore_errors=True); os.makedirs('diffs')
    hdr_={}
    def diff(g,p,new):
        old=show(p); assert old.replace('\r\n','\n')==open(W.rstrip('/')+'/'+p,errors='replace').read(),'changed since the snapshot: '+p      # never undo somebody's landing
        new=new.replace('\r\n','\n'); new=new.replace('\n','\r\n') if '\r\n' in old else new
        for l in difflib.unified_diff(old.splitlines(True),new.splitlines(True),'a/'+p,'b/'+p): D[g].append(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
    for q in R('EARLY.tsv'): E.append((q['group'],q['method'],q['file_or_row'],q['old'],q['new'],q['retail_address'],q['evidence']+' [claimed by B]',q['closes']))
    autorows=sorted({o for (t,o),c in cp.items() if c[0]=='auto'})
    need=set()
    for o in autorows:
        g=gname(o); t=P[o]['new']; q=PR[o]
        if 'FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS' in t and 'FABLE_RETAIL_CMODEBASE_VIRTUALS' in t: need.add(g)
        if o=='009041a0':                                       # only the header changes
            h='rebuild/include/engine/NEntityEvents_CEventExpressionPerformedTo.h'
            E.append(('F_CEventBase','auto_header',h,'','blocks/NEntityEvents_CEventExpressionPerformedTo.h (declares virtual long GetLifeTime() const in the FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS branch)','0x00810EE0','slot 3 of 0x01274240 in Fable.exe; Ego_r.pdb + FableWin.pdb; B released the header; row 0x009041A0 and the 9 other rows that use this branch compiled: own functions equal',sl[o]+tl[o])); diff('F_CEventBase',h,open('blocks/NEntityEvents_CEventExpressionPerformedTo.h',newline='').read()); continue
        n=sl[o]+tl[o]; rs=q['respell']; ow=re.search(r'own function: (\S+) -> (\S+)',rs)
        E.append((g,'auto_text',rel(o),ow.group(1) if ow else '',ow.group(2) if ow else 'text rows/%s = diffs/%s.diff'%(os.path.basename(P[o]['src']),g+('_copy' if 'copy differs' in q['verdict'] else '')),'0x'+o.upper(),'tables %s in Fable.exe; virtual records of the PDBs; compiled: %s%s'%(' '.join('0x%08X'%a for _,a in P[o]['tabs']),q['verdict'],'; uses renamed: '+rs if rs and not (ow and ';' not in rs) else ''),n))
        diff(g+('_copy' if 'copy differs' in q['verdict'] else ''),rel(o),t)
    if need:
        h='rebuild/include/engine/CTCCreatureModeManager.h'
        E.append(('1_HEADER','auto_header',h,'','blocks/CTCCreatureModeManager.h (FABLE_RETAIL_CMODEBASE_VIRTUALS works in the _NO_CONTAINERS view too)','0x012673CC','the same declarations as the typed view; 12 slots read in Fable.exe; needed by '+' '.join(sorted(need)),0)); diff('1_HEADER',h,open('blocks/CTCCreatureModeManager.h',newline='').read())
    def writed():
      for g,v in D.items(): open('diffs/%s.diff'%g,'w',newline='').write(''.join(v))
    VA={(q['table'],q['object']):q['retail'].split() for q in VQ}
    from slots import owner,retail
    def real(t,o):
        a=VA.get((t,o)) or []
        if len(a)!=1: return cls(t)+': the row has one name for %d tables, split it'%len(a)
        c=C.Counter(owner(rowname(f) or '') or '' for f in retail(int(a[0],16))); s0=[owner(rowname(f) or '') for f in retail(int(a[0],16)) if (rowname(f) or '').startswith(('??_G','??_E'))]
        own=(s0[0] if s0 else '') or ''
        if own and not STAND.search(own.split('@')[0]): return ('%s: the real class is %s'%(cls(t),own) if own!=cls(t) else own+': the name is right, only the PDB record is missing')
        if rng(o) in('lib','NE4'): return cls(t)+': libpk, no name source; a descriptive name stays (question 4)'
        q=[x for x,_ in c.most_common() if x and not STAND.search(x.split('@')[0])]
        return cls(t)+(': slots are named after %s; '%q[0] if q else ': ')+('the name is consistent, keep it' if not STAND.search(cls(t).split('@')[0]) else 'a descriptive name stays')
    H=C.defaultdict(list)
    for (t,o),c in cp.items():
        if c[0] in('hand','open'): H[(c[0],o,c[2])].append(t)
    hs=C.Counter(); hsl=C.Counter()
    for s,c in zip(S_,SC):
        if c=='hand' and cp.get((s['table'],s['object']),('',))[0]=='auto' and s['retail_address'] not in BL: nl[s['retail_address']]+=1   # only the name of the row stays to be done
        elif c in('hand','open'): hsl[s['object']]+=1
    for t,c in zip(T,TC):
        if c in('hand','open'):
            x=[o for (y,o),k in cp.items() if y==t['table'] and k[0]==c]; hs[x[-1]]+=1
    seen=set(); OP=[]
    for (k,o,w),ts in sorted(H.items()):
        n=0
        if o not in seen: n=hsl[o]+hs[o]; seen.add(o)
        ln=('H_'+gname(o)[2:] if gname(o)[:2]=='F_' else 'H_'+gname(o),'hand',path(o),slf.get(o,''),instr(w,o).replace('\t',' '),'0x'+o.upper(),'tables '+' '.join(ts)[:300],n)
        if k=='hand': E.append(ln)
        else: OP.append((path(o),' '.join(ts),w[:200],n,' ; '.join(real(t,o) for t in ts)))
    for a,new,n in (('004455d0','??_GCInputTypeBase@@UAEPAXI@Z',10),('009d5110','??_GCMovableResource@@UAEPAXI@Z',27)):
        E.append(('H_NAMES','hand',path(a),slf.get(a,''),new,'0x'+a.upper(),'nothing is wrong in the source: uses and row have this name; only the generator of the lists calls the pick-any copy __lkfn_*. Teach the generator (or list the row as done)',n))
    for a,nw in THUNKS: E.append(('H_NAMES','hand','row '+a,slf.get(a,''),nw,'0x'+a.upper(),'Fable.exe: sub ecx,n ; jmp to the deleting destructor, slot 0 of the second table; write it as a thin row like early/ 0x00A55400',0))
    # names
    N=[]
    NC=[]
    for a,(n,new) in sorted(ALL.items()):
        g='N_C' if rng(a)=='C' else 'N_NE4' if rng(a)=='NE4' else 'N_NAMES'
        if a in DONE: continue
        q=NP.get(a,{}); w='one name in the PDB virtual records of its slot'+(' in '+' '.join(where.get(a,[])[:3])[:120] if where.get(a) else '')
        if a in clash: me,no='hand','another address has the new name already: decide which of the two is it'
        elif a in NAUTO: me,no=('auto_thin' if q['method']=='thin' else 'auto_respell'),'text names/%s compiled: name and bytes right%s'%(os.path.basename(SF[a]),'; thin row of 0x'+q['owner'].upper() if q['owner'] else '')
        else: me,no='hand',(q.get('why') or '') + ('; ' if q.get('why') else '')+(SPL[a][1] if SPL[a][0]!='auto_respell' else 'change the class or function name in the row')
        if a in autor: no+='; apply it on top of the new text of this row (diffs/)'
        if g=='N_NAMES' and me=='hand' and a not in BL: g='H_NAMES'
        x=(g,me,path(a) if a in SF else 'row '+a,n,new,'0x'+a.upper(),w+'; '+no,nl[a])
        if me.startswith('auto') and g=='N_NAMES' and a not in BL: diff('N_NAMES',path(a),open('names/'+os.path.basename(SF[a])).read())
        N.append(x)
        if g!='N_C' and a not in BL: E.append(x)
    gi={}
    for e in E: gi.setdefault(e[0],len(gi))
    E.sort(key=lambda e:(gi[e[0]],e[1]!='auto_header',-int(e[7] or 0)))
    writed()
    order=C.Counter(); f_=C.defaultdict(set)
    for e in E: order[e[0]]+=int(e[7] or 0); f_[e[0]].add(e[2])
    def wr(p,h,rows):
        with open(p,'w') as f:
            f.write('\t'.join(h)+'\n'); [f.write('\t'.join(str(x).replace('\t',' ').replace('\n',' ') for x in r_)+'\n') for r_ in rows]
    HD=['group','method','file_or_row','old','new','retail_address','evidence','closes']
    wr('EDITS.tsv',HD,E); wr('NAMES_ALL.tsv',HD,N); wr('for_c/NAMES.tsv',HD,[x for x in N if x[0]=='N_C'])
    pickle.dump(dict(E=E,OP=OP,order=order,files=f_,SG=SG,TC=TC,SC=SC,cp=cp),open('work/final.pkl','wb'))
    OPT=open('work/open_topics.tsv').read().rstrip('\n').split('\n'); wr('OPEN.tsv',['what','files_or_tables','reason','what_would_settle_it','closes','real_class_or_name_that_stays'],[x.split('\t')+[''] for x in OPT if x]+[(a,t,w,'the names of the landed functions in the slots (tools/gen.py <address>), or the class from the sources of the library',n,z) for a,t,w,n,z in OP])
    wr('work/open_rows.tsv',['file','tables','reason','closes','real'],OP)
    fb=[]
    for (t,o),c in sorted(cp.items(),key=lambda x:x[0][1]):
        if c[0]=='B' and c[1] in('B_PLANS','K1_20'):
            pr=PR.get(o); ok=pr and pr['verdict'].startswith('proven') and 'new' in P[o] and pr['sha']==sha(o)
            fb.append((o,path(o),t,c[1]+(' '+','.join(sorted(BL[o])) if o in BL else ''),'text ready and proven: rows/'+os.path.basename(P[o]['src']) if ok else 'the table is wrong in this row: '+(P[o].get('why') or (pr or {}).get('why') or 'text in the plan, not compiled')[:220]))
    for a,(n,new) in sorted(ALL.items()):
        if a in BL: fb.append((a,'row '+a,'',','.join(sorted(BL[a])),'name of the row: %s; the PDB virtual records say %s'%(n,new)))
    for a,b in (('00a9a2e0','ScalarDeletingDestructor@C3DAnimFileRootChunk'),('00a9ce20','ScalarDeletingDestructor@C3DMeshFileRootChunk'),('00bc67d0','CEngineInternalPrimitiveGroup_CompositeScalarDeletingDestructor')):
        if a in ALL: fb.append((a,'row '+a,'','FINISHED.tsv','B keeps the name ?%s...; the table slot and the PDB say %s: please use this one'%(b,ALL[a][1])))
    wr('FOR_B.tsv',['row','file','table','plan','finding'],fb)
    print('edits',len(E),C.Counter(e[1] for e in E),'groups',len(order)); print(order.most_common(60)); print(SG); print('for B',len(fb),'open rows',len(OP),'clash',len(clash),'names',len(ALL))
