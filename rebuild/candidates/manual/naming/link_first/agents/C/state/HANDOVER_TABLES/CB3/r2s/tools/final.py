"""final.py: writes EDITS.tsv GROUPS.tsv OPEN.tsv PROVEN.tsv FOR_B.tsv for_c/ blocks/ headers/ rows/ from work/ (ver = the final cl pass, inc = the includers)"""
import os,sys,re,csv,pickle,glob,collections,shutil,difflib
import clp,ct,ren,edit,verify,rowfix2 as F
R=F.R; O=os.environ['S']+'/research/RS2/'; W=ct.W
db,tr,slf,fin,LINES,d,tabs=ren.load(); P=pickle.load(open(R+'pick.pkl','rb')); T=db['tables']
rd=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
VER={os.path.basename(p)[:8]:pickle.load(open(p,'rb')) for p in glob.glob(R+'ver/*.pkl')}
INC={os.path.basename(p)[:8]:pickle.load(open(p,'rb')) for p in glob.glob(R+'inc/*.pkl')}
if os.environ.get('FLIP'): VER[os.environ['FLIP']]['good']=False; O=R+'flip/'; os.makedirs(O,exist_ok=True); [shutil.copy(R+'../'+q,O) for q in ('SLOTS.tsv','TABLES.tsv')]
good=lambda a:a in VER and VER[a]['good']
CHG=set(re.findall(r'compiled/\S*_([0-9a-f]{8})\.cpp',open(R+'changed.txt').read()))
terr=lambda a: verify.territory(a) or ('B' if a in CHG and a in P and P[a][1] is not None else '')
def fam(t):
    c=F.virt.tcls((F.real.get(t) or (None,))[0] or t) or t
    if 'NUISystem' in t or 'CMenu' in t or 'Pop' in c: return 'UI'
    if 'AIState' in c: return 'AISTATE'
    if 'CreatureAction' in c or 'CombatAction' in c or 'ActionEvent' in c or 'MeleeAttack' in c: return 'ACTION'
    if c.startswith(('CTC','NThingShot','NInventory','NGraphicAppearance')) or 'CTC' in c: return 'CTC'
    if 'Transferable' in t: return 'PERSIST'
    return 'OTHER'
hdr=sorted(os.listdir(R+'ov/engine')); inc=pickle.load(open(R+'incl.pkl','rb'))
hs=pickle.load(open(R+'hsites.pkl','rb')); hx=pickle.load(open(R+'hextra.pkl','rb')); cls=collections.defaultdict(list)
for f,l,c in list(hs)+list(map(tuple,hx)): cls[os.path.basename(f)].append(c)
# a header-only copy goes to the changed header whose class is nearest above the table's class
def nearest(t):
    c=F.virt.tcls((F.real.get(t) or (None,))[0] or t); ch=[c]+F.allbases(c) if c else []
    for x in ch:
        for h in hdr:
            if x in cls.get(h,()): return h
    return 'several'
CONLY={h for h in hdr if inc.get('engine/'+h) and all(terr(a)=='C' for a in inc['engine/'+h])}|{'CEngineResourceManager.h'}
CL={}
for r in csv.reader(open(R+'claims_head.tsv',errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if len(r)>4:
        for a in re.findall(r'\b00[0-9a-fA-F]{6}\b',r[2]): CL[a.lower()]=(r[1],r[4],(r[5] if len(r)>5 else '')[:60])
claim=lambda a: '%s: %s'%(CL[a][0],CL[a][2]) if a in CL and CL[a][1] in('claimed','open','active') else ''
def nopdb(a):
    if a in ('00c5d790','00c5da40'): return True                # library rows under the name of an action class
    for k in ('fix2','fn'):
        p=R+k+'/'+a+'.pkl'
        if os.path.exists(p):
            z=pickle.load(open(p,'rb'))
            if not z['ok'] and re.search('no PDB class|no class record for None',str(z.get('why') or z.get('tried'))): return True
    return False
def obj_state(a):
    """what has to happen to the emitter: ('', '') nothing left / header / row / hand / B / C"""
    ter=terr(a)
    if a in P and good(a): return ('header' if P[a][0]=='header' else ter or 'row')
    return ter or ('open' if nopdb(a) else 'hand')
def newlocal(a):
    """the edited text brings a class of its own that the landed row did not have"""
    k,x=P[a][0],P[a][1]
    if k not in('fn','del') or x is None: return False
    return bool(re.search(r'\bMake_[0-9a-f]{8}\b',x)) or k=='fn' and bool(re.search(r'^class \w+[^;\n]*\{',x,re.M)) and not re.search(r'^(class|struct) \w+[^;\n]*\{',open(ct.path(a),errors='replace').read(),re.M)
def ren_state(a):
    if a not in d: return ''
    ter=terr(a)
    if ter: return ter
    return 'ren' if a in P and P[a][0] in('fn','del') and good(a) else 'hand'
G={'header':'H1_HEADERS'}
def group_obj(a,t):
    s=obj_state(a)
    if s=='header' and nearest(t) in CONLY: return 'FOR_C'
    if s=='row' and newlocal(a): return 'Q1_LOCAL_CLASS'
    if s=='row' and P[a][0] in('fn','del'): return 'D_DELETING_DTORS' if P[a][0]=='del' else 'F_FUNCTIONS'
    return {'header':'H1_HEADERS','row':'R_'+fam(t),'hand':'HAND_ROWS','open':'OPEN','B':'FOR_B','C':'FOR_C'}[s]
def group_ren(a):
    s=ren_state(a)
    if s=='ren' and newlocal(a): return 'Q1_LOCAL_CLASS'
    if s=='ren': return 'D_DELETING_DTORS' if P[a][0]=='del' else 'F_FUNCTIONS'
    return {'hand':'HAND_NAMES','B':'FOR_B','C':'FOR_C'}[s]
RANK={'N_CALLEES':8.5,'Q1_LOCAL_CLASS':8.7,'H1_HEADERS':0,'R_ACTION':1,'R_UI':2,'R_CTC':3,'R_AISTATE':4,'R_PERSIST':5,'R_OTHER':6,'D_DELETING_DTORS':7,'F_FUNCTIONS':8,'HAND_ROWS':9,'HAND_NAMES':10,'FOR_B':11,'FOR_C':12,'OPEN':13}
closes=collections.Counter(); ent=[]; opn=[]
def put(key,g,what): closes[(g,key)]+=1; ent.append((what,g,key))
REVEM=collections.defaultdict(set)
for x in rd(O+'SLOTS.tsv'):
    o,t,a=x['object'],x['table'],x['retail_address']; what='slot %s %s +%s'%(t,o,x['offset'])
    c=[(RANK[group_obj(o,t)],group_obj(o,t),o)]
    if a in d: c.append((RANK[group_ren(a)],group_ren(a),a))
    r=max(c); put(r[2],r[1],what)
    if r[1]=='OPEN': opn.append((what,'row %s: no PDB class stands behind the table (%s); the row\'s own class name may be wrong'%(r[2],slf.get(r[2])),'find retail\'s class: RTTI and the module of the address, or the library the bytes come from; then rename the row'))
for x in rd(O+'TABLES.tsv'):
    t=x['table']; what='table '+t
    if t not in T or len(T[t]['addr'])!=1 or t not in tr:
        why='the table has %s addresses in retail'%(len(T[t]['addr']) if t in T else 'no'); 
        put(t,'OPEN',what); opn.append((what,why,'')); continue
    c=[]
    for o,v in T[t]['verdict'].items():
        if v[0]!='right' or o in P and P[o][0]!='header': g=group_obj(o,t); c.append((RANK[g],g,o))
    for a in {s[0] for s in tr[t]['slots']}:
        if a in d: c.append((RANK[group_ren(a)],group_ren(a),a))
    if not c: put(t,'OPEN',what); opn.append((what,'no wrong copy found at HEAD','')); continue
    r=max(c); put(r[2],r[1],what)
    if r[1]=='OPEN': opn.append((what,'row %s: no PDB class stands behind the table (%s); the row\'s own class name may be wrong'%(r[2],slf.get(r[2])),'find retail\'s class: RTTI and the module of the address, or the library the bytes come from; then rename the row'))
def hint(why):
    for p,h in (('del: .*(call target: BAD|length \\d)','retail inlines the destructor of a base that its shared header declares out of line (or the other way round): change that one base destructor (opt-in), then a thin row of the constructor row or a leaf over the base gives the function'),('del: no object','write the class over its shared base first (R_ groups), then a thin row'),
      ('compile: extraneous|too few template|_Destroy|unqualified-id|no template named','replace the row\'s own std containers by stlport/fable_containers.h, then the generated class body applies'),
      ('no room|cl own: bytes differ|cl own: length','member offsets or an inline destructor change under the shared base: compare the base\'s members with the row\'s local model'),
      ('own function missing','the object no longer emits the function: keep the scaffolding that calls it'),
      ('call target','the destructor or constructor of the shared base is another function than the one retail calls here'),
      ('no PDB|no class record','no PDB class record: model class or anonymous namespace; find retail\'s class name first'),
      ('constructor|default construct','give the shared base the constructor the row calls'),
      ('abstract','the row creates an object of an abstract class: let the constructor write the table'),
      ('table:|cl table','one or more slots still differ: see the note'),
      ('definition not found','function body stands inside a class: write the class member out of line by hand')):
        if re.search(p,why): return h
    return 'see the note'
def why(a):
    out=[]
    for k in ('fix2','fn','del'):
        p=R+k+'/'+a+'.pkl'
        if os.path.exists(p):
            z=pickle.load(open(p,'rb'))
            if not z['ok'] and k=='del':
                q=[x if isinstance(x,str) else '%s: %s'%(('thin row of '+x[0]) if re.fullmatch('[0-9a-f]{8}',x[0]) else x[0],x[2] or x[3] or x[4]) for x in z.get('tried',[])]; out.append('del: '+(' / '.join(x[:150] for x in (q[:1]+q[-2:] if len(q)>3 else q)) if q else 'no object holds the table and no shared base header is complete'))
            elif not z['ok']: out.append(k+': '+str(z.get('why') or (z.get('tried') or [''])[0])[:260])
    if a in VER and not VER[a]['good']: out.append('final pass: '+(VER[a]['msg'] or VER[a]['own'] if not VER[a]['own'].startswith('same') else str([k for k in VER[a]['tabs'].items() if not k[1].startswith('right')][:2]))[:260])
    return re.sub(r'\s+',' ',' | '.join(out))
ed=[]; cln=lambda s:re.sub(r'[\t\n\r]+',' ',str(s))
for q in ('rows','rows_claimed','rows_question1','blocks','headers','for_c','for_b'): shutil.rmtree(O+q,ignore_errors=True); os.makedirs(O+q)
# headers
hc=collections.Counter()
for what,g,key in ent:
    if g=='H1_HEADERS': hc[nearest(what.split(' ')[1])]+=1
os.makedirs(O+'for_c/headers')
for h in CONLY&set(hdr): shutil.copy(R+'ov/engine/'+h,O+'for_c/headers/'+h)
hdr=[h for h in hdr if h not in CONLY]
for h in hdr:
    new=open(R+'ov/engine/'+h,encoding='utf-8',errors='surrogateescape').read(); shutil.copy(R+'ov/engine/'+h,O+'headers/'+h)
    cs=sorted(set(cls.get(h,[])) or {h[:-2]})
    for c in cs:
        bl=[]
        for a,o,e in edit.finds(new,c): bl.append(new[a:e+1]+';\n')
        open(O+'blocks/'+c.replace('::','_')+'.h','w',encoding='utf-8',errors='surrogateescape').write('// %s: class body of headers/%s (complete header there)\n'%(c,h)+'\n'.join(bl))
    nw=not os.path.exists(W+'/rebuild/include/engine/'+h)
    ed.append(('H1_HEADERS','auto_header','rebuild/include/engine/'+h,'' if nw else 'whole file at the fixed commit','headers/%s; blocks/%s'%(h,' '.join(c.replace('::','_')+'.h' for c in cs)),'','FableWin.pdb class record against retail\'s tables (one PDB; table names FableWin+Ego_r)'+('; new header' if nw else ''),hc[h]))
if hc.get('several'): ed.append(('H1_HEADERS','auto_header','(more than one header)','','','','closed by the headers of this group together',hc['several']))
prov=[]
for a in sorted(set(P)|set(VER)):
    v=VER.get(a); k=P[a][0] if a in P else '?'
    prov.append((a,k,'yes' if v and v['rc']==0 else 'no',v['own'] if v else 'not run',' '.join('%s=%s'%x for x in (v['tabs'].items() if v else ())),'proven' if good(a) else 'FAILS: '+(v['msg'] if v else '')))
for a in sorted(INC):
    if a in P and P[a][1] is not None: continue
    v=INC[a]; prov.append((a,'includer (no own edit)','yes' if v['rc']==0 else 'no',v['own'],' '.join('%s=%s'%x for x in v['tabs'].items()),'proven' if v['rc']==0 and v['own'].startswith('same') else 'FAILS: '+v['msg']))
rowgroup={}
for what,g,key in ent: rowgroup.setdefault(key,collections.Counter())[g]+=1
forb=[]; src_rel=lambda a:'rebuild/src/compiled/'+ct.path(a).split('/compiled/')[1]
fam1={}
for t,x in T.items():
    for o in x['emit']: fam1.setdefault(o,fam(t))
for a in sorted(P):
    k,txt,new,no,how=P[a]
    if k=='header' or not good(a): continue
    ter=terr(a); g=('D_DELETING_DTORS' if k=='del' else 'F_FUNCTIONS' if k=='fn' else 'R_'+fam1.get(a,'OTHER')); g='Q1_LOCAL_CLASS' if newlocal(a) else g; g={'B':'FOR_B','C':'FOR_C'}.get(ter,g)
    n=closes[(g,a)]; dst='for_c/' if ter=='C' else 'rows_question1/' if newlocal(a) else 'rows_claimed/' if claim(a) else 'rows/'
    ev={'fix2':'class body from FableWin.pdb\'s class record; retail table read slot by slot','fn':'slot name in '+(d[a][2] if a in d else ''),'del':'slot name in '+(d[a][2] if a in d else '')+'; '+how}[k]
    if a=='006c3c30': continue                              # B writes this declaration (claimed kit)
    if ter=='B': forb.append((a,', '.join(sorted(LINES.get(a,())) or ['landed on main after the fixed commit: merge']),'proven text of mine in for_b/%s.cpp: '%a+''+cln('; '.join(no) if no else how)+(' ; own name '+new if new!=slf.get(a) else ''),n)); open(O+'for_b/'+a+'.cpp','w',encoding='utf-8',errors='surrogateescape').write(txt); continue
    open(O+dst+a+'.cpp','w',encoding='utf-8',errors='surrogateescape',newline='').write(txt.replace('\n','\r\n') if '\r\n' in open(ct.path(a),newline='',errors='replace').read(4000) else txt)
    if ter=='C': continue
    rn=new and clp.E(new)!=clp.E(slf.get(a) or '')
    if claim(a): ev+='; CLAIMED by '+claim(a)
    if rn and '?A0x' in new: rn=False; ev+='; own name becomes '+new+', the ?A0x hash is made by the compiler from the file path: no respell by script'
    if re.search(r'\bMake_[0-9a-f]{8}\b',txt): ev+='; NEW ROW-LOCAL CLASS over the shared base with a scaffolding function (owner question 1)'
    elif k=='fn' and P[a][3] is not None and re.search(r'^class \w+[^;\n]*\{',txt,re.M) and not re.search(r'^(class|struct) \w+[^;\n]*\{',open(ct.path(a),errors='replace').read(),re.M): ev+='; NEW ROW-LOCAL CLASS over the shared base (owner question 1)'
    ed.append((g,'hand' if g=='Q1_LOCAL_CLASS' else 'auto_respell' if rn else 'auto_row',src_rel(a),slf.get(a) if rn else '',(new+' ; ' if rn else '')+dst+a+'.cpp',a,ev,n))
done={(e[0],e[5]) for e in ed}
hand=collections.Counter()
for (g,key),n in closes.items():
    if g in('HAND_ROWS','HAND_NAMES'): ed.append((g,'hand',src_rel(key) if ct.path(key) else key,slf.get(key,''),(d[key][1]+' ; ' if g=='HAND_NAMES' else '')+hint(why(key)),key,cln(why(key))[:700],n))
    elif g=='FOR_B' and not any(q[0]==key for q in forb): forb.append((key,', '.join(sorted(LINES.get(key,()))),('retail name of the slot: '+d[key][1]+' ('+d[key][2]+')') if key in d else 'its class table is wrong: '+cln(why(key))[:300],n))
    elif g not in('OPEN','FOR_C','FOR_B') and g!='H1_HEADERS' and (g,key) not in done: print('NOT WRITTEN',g,key,n)
cal=collections.defaultdict(set)
for a,v in VER.items():
    if not v['good']: continue
    for x,y,t in re.findall(r'ok (\S+) -> (\S+) @([0-9a-f]{8})',v['own']):
        s=slf.get(t)
        if s and not y.startswith('??_7') and clp.E(y)!=clp.E(s) and s not in clp.PDBN and y in clp.PDBN and t not in d: cal[(t,s,y)].add(a)
for (t,s,y),r in sorted(cal.items(),key=lambda z:-len(z[1])):
    if claim(t).startswith('B') or t in LINES: forb.append((t,claim(t),'own name '+s+' is in no PDB set; retail and the edited callers have '+y,0)); continue
    ed.append(('N_CALLEES','hand',src_rel(t) if ct.path(t) else t,s,y,t,'the edited rows call this address by its PDB name; the row\'s own name is in no PDB set; for respell_batch.py, not compiled by me; edited callers: %d (%s)'%(len(r),' '.join(sorted(r)[:6])),0))
ed.append(('H1_HEADERS','hand','rebuild/include/engine/CCombatActionBase.h','virtual void OnAnimationLoaded(); (first branch, behind FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30: public)','the same line under protected:','00859ef0','both PDBs: ?OnAnimationLoaded@CCombatActionBase@@MAEXXZ; row 008b8050 writes ??_7CCreatureAction_PlayCombatAnimation with the public name in slot 68 (before and after my edit); not changed or compiled by me',0))
ed.sort(key=lambda e:(RANK[e[0]],-int(e[7] or 0),e[5]))
def out(f,h,L):
    with open(O+f,'w',encoding='utf-8',errors='replace') as fh: fh.write('\t'.join(h)+'\n'); [fh.write('\t'.join(cln(z) for z in l)+'\n') for l in L]
out('EDITS.tsv',['group','method','file_or_row','old','new','retail_address','evidence','closes'],ed)
out('PROVEN.tsv',['row','edit','compiled','own_function','tables','result'],prov)
fc=[(key,n) for (g,key),n in closes.items() if g=='FOR_C']
out('for_c/LIST.tsv',['row','closes','state','landed_name','name_of_the_slot'],[(k,n,'edited source for_c/%s.cpp, proven'%k if os.path.exists(O+'for_c/'+k+'.cpp') else cln(why(k))[:300],slf.get(k,''),d[k][1] if k in d else '') for k,n in sorted(fc,key=lambda z:-z[1])])
fb='006c3c30'
forb.append(('006c3c30 (claimed kit B_CALLERNAMES_2, engine/CTCFadeOutAndIn.h)','B_CALLERNAMES_2','table ??_7CTCFadeOutAndIn@@6B@ 0x0125DA0C, 28 slots, base CTCBase; what the class must declare: '+'; '.join(('virtual ' if 'virtual' in m['prop'] or m['prop'].endswith('intro') else '')+m['access']+' '+m['text'] for m,k,w in (F.V.decl('CTCFadeOutAndIn') or []) if k)+' ; slot by slot: '+' '.join('%d:%s:%s'%(i,s[0],s[2] or s[1]) for i,s in enumerate(tr['??_7CTCFadeOutAndIn@@6B@']['slots'])),0))
out('FOR_B.tsv',['row','plan_of_B','found','closes'],forb)
gr=collections.OrderedDict()
for g in RANK:
    n=sum(v for (q,k),v in closes.items() if q==g); E=[e for e in ed if e[0]==g]
    if not n and not E: continue
    rows={e[5] for e in E if e[5]}; cl=[a+' '+claim(a) for a in sorted(rows) if claim(a)]
    if g=='H1_HEADERS':
        rec=set()
        for h in hdr:
            if h!='CTCDriverBase.h': rec|=set(inc.get('engine/'+h,()))
        nrec=len(rec); cl=[a+' '+claim(a) for a in sorted(rec) if claim(a)][:40]
    else: nrec=len(rows)
    RISK={'H1_HEADERS':'the includers: slot numbers of a row\'s own virtual calls, tables written with constructors; see REPORT for what cl said about them','D_DELETING_DTORS':'thin rows compile the home row under their own flags; the home must be landed first','F_FUNCTIONS':'signature and class change, body kept; callers that spell the old name need the respell tool','N_CALLEES':'rows and all other callers of the old spelling (respell_batch.py finds them)','Q1_LOCAL_CLASS':'proven, but each row gets a new class of its own: waits for owner question 1','HAND_ROWS':'not proven','HAND_NAMES':'not proven'}
    FIRST={'H1_HEADERS':'nothing','D_DELETING_DTORS':'H1_HEADERS and the R_ groups (homes)','HAND_ROWS':'H1_HEADERS','HAND_NAMES':'H1_HEADERS','N_CALLEES':'together with the groups whose rows call them'}
    gr[g]=(g,n,len(E),nrec,RISK.get(g,'member offsets behind a changed base, inline destructors; every row proven with cl' if g.startswith('R_') else ''),'; '.join(cl)[:1500],FIRST.get(g,'H1_HEADERS' if g[0] in 'RF' and g[1]=='_' else ''))
out('GROUPS.tsv',['group','closes','files_touched','rows_to_recompile','risk','claims','must_come_first'],gr.values())
opn+=[('extra (no input entry; from account B): row 0x008664F0','the table of NCreatureMode::CModeKnockedDown lacks the GetAnimFilter override: FableWin.pdb declares it in the class, the header at the fixed commit has only GetType, OnActivate, OnDeactivate; not compiled by me','add `virtual const CAnimFilterBase &GetAnimFilter() const;` to engine/NCreatureMode_CModeKnockedDown.h, then compile the row and the includers'),
      ('extra (no input entry; from account B): row 0x00506940','engine/CIDrawWorldMap.h of the fixed commit already declares the eleven pure slots in FableWin.pdb\'s order (and the row includes it with FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR), so nothing is missing there; what else is wrong with the row\'s tables was not examined','compile the row at HEAD and compare the CWorldMap tables; the CWorldMap side of the declaration is the next suspect')]
out('OPEN.tsv',['entry','reason','what_would_settle_it'],[(a,b,c or 'see REPORT') for a,b,c in opn])
tot=sum(closes.values()); m=collections.Counter()
for (g,k),n in closes.items(): m['open' if g=='OPEN' else 'hand' if g.startswith(('HAND','Q1')) else g if g.startswith('FOR') else 'auto']+=n
print('entries',tot,'expected',len(rd(O+'SLOTS.tsv'))+len(rd(O+'TABLES.tsv')),dict(m))
for g,x in gr.items(): print(x[:4])
c=0; A=[e for e in ed if e[1]!='hand']; cum=[]
for e in sorted(A,key=lambda e:-int(e[7] or 0)): c+=int(e[7] or 0); cum.append(c)
print('curve',[(n,'%.0f%%'%(100*cum[min(n,len(cum))-1]/tot)) for n in (10,25,50,100,200,400,800,len(cum))])
print('NO',collections.Counter(p[-1][:5] for p in prov))
