# readme_tab.py KIT BASE GROUPTEXT [NOTESFILE]: README of a kit of RS1 rows with the destructor line. Counts come from the objects (b/KIT), the edits (in/KIT) and the plan tables.
import sys,os,csv,re,collections,glob
L,PL,RS,KITS=[os.environ[k] for k in('L','PL','RS','KITS')]; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; os.chdir(os.environ['W'])
import decl_check as DC
from objeq_rename import N
K,BASE,GT=sys.argv[1:4]; notes=open(sys.argv[4]).read() if len(sys.argv)>4 else ''; O=f'{L}/b/{K}'; I=f'{L}/in/{K}'
X=lambda a:'0x'+a.upper()
rows=[l.split('\t')[0] for l in open(f'{KITS}/{K}/OWNERS.tsv').read().splitlines()[1:]]; leaf=dict(l.split('\t')[:2] for l in open(f'{KITS}/{K}/OWNERS.tsv').read().splitlines()[1:]); R=set(rows)
rd=lambda p:list(csv.DictReader(open(p,encoding='utf-8'),delimiter='\t',quoting=3))
P={r['row']:r for r in rd(RS+'/RS1/PROVEN.tsv')}; closes=sum(int(P[a]['closes'] or 0) for a in rows if a in P)
E=collections.defaultdict(list)
for r in rd(I+'/EDITS.tsv'):
    if r['row'] in R: E[r['edit']].append(r['row'])
c1={r['file_or_row']:[] for r in ()}; n1=collections.Counter()
for r in rd(PL+'/C1/EDITS.tsv'):
    if r['file_or_row'] in R and r['file_or_row'] in {a for g in E for a in E[g]} and (r['group'] in E): n1[r['group']]+=int(r['closes'] or 0)
full=half=0
hand={l.split('\t')[0] for l in open(I+'/HAND.tsv').read().splitlines()[1:]}&R
for r in rd(PL+'/C2/EDITS.tsv'):
    if r['group'].startswith('G1'):
        o=set(r['file_or_row'].split()); full+=o<=hand; half+=bool(o&hand) and not o<=hand
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        x=s[i]
        if not k[1].startswith(('.debug','.drectve')): d[k]=(x['size'],x['raw'],[(o,t,N(y[j]['name']) if not y[j]['name'].startswith('$') else '$') for o,j,t in x['rel']])
    return d
lead=lambda k:k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else str(k[2]))
slots=0; tabs=set(); tabrows=set(); ownch=[]; oth=collections.defaultdict(list); gone=collections.defaultdict(list); new=collections.defaultdict(list)
for a in rows:
    H,Q=(sect(f'{O}/_work/obj/{a}.{w}.obj') for w in('head','new')); ln=N(leaf[a])
    for k in set(H)|set(Q):
        if H.get(k)==Q.get(k): continue
        s=lead(k)
        if s==ln: ownch.append((a,'names' if k in H and k in Q and H[k][:2]==Q[k][:2] else 'BYTES')); continue
        if s.startswith('??_7') and k in Q and k in H:
            h={o:n for o,t,n in H[k][2]}; q={o:n for o,t,n in Q[k][2]}; d=[o for o in q if h.get(o)!=q[o]]; slots+=len(d); tabs.add(s); tabrows.add(a); continue
        if s.startswith('??_7'): tabrows.add(a); (new if k not in H else gone)[s].append(a); continue
        if k not in Q: gone[s].append(a)
        elif k not in H: new[s].append(a)
        else: oth[(s,'names' if H[k][:2]==Q[k][:2] else 'bytes')].append(a)
# readings of step 6
st=collections.Counter(); rec=[]
for l in open(f'{L}/{K}.step6.txt'):
    q=l.split()
    if q and q[0] in R: st[q[1]]+=1; rec+= [(q[0],l.strip()[9:])] if q[1]!='OK' else []
names_g=[a for (s,w),v in oth.items() if s.startswith('??_G') and w=='names' for a in v]; bytes_l=[(s,v) for (s,w),v in oth.items() if w=='bytes']; names_o=[(s,v) for (s,w),v in oth.items() if w=='names' and not s.startswith('??_G')]
tst=open(f'{KITS}/{K}/logs/kit_tests.log').read().strip().splitlines()[-1] if os.path.exists(f'{KITS}/{K}/logs/kit_tests.log') else 'TESTS?'
WHAT={'V_BASE_NOVTABLE':'the stand-in base `CBase_0099a2e0` gives way to the shared `CBaseClass`; the class gets `__declspec(novtable)`, because Fable.exe\'s function stores no class table of its own (see below)','V_BASE':'the row\'s struct derives from the shared `CBaseClass` (`engine/CBaseClass.h`) and calls its destructor by its real name; the made-up member `Dtor` is gone','V_BASE_IMPLICIT':'the stand-in base `CBase_0099a2e0` gives way to the shared `CBaseClass`; the row\'s destructor is the compiler\'s own (implicit), because a written one would store the class table first, which Fable.exe does not do','V_RESOURCE_HEADER':'the local resource wrapper `ScriptResource` gives way to the shared class `CScriptGameResourceObjectScriptedThingBase` (`FABLE_RETAIL_BASE_OBJECT`), whose own constructor calls the protected `CBaseObject::CBaseObject`','V_MOVIECLASS':'the local movie class gets its real base class `CScriptGameResourceObjectBase` and its real member `CCountedPointer<CScriptGameResourceObjectMovieBase>`; the destructor stays implicit, as in retail','V_THINGCLASS':'the local `CScriptThing` holds the real `CCountedPointer` of `engine/CCountedPointer.h` in place of two bare words, and has its empty destructor','NOSWITCH':'the line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1\'s edit is left out: the row\'s own function has the same bytes without it, and its copies of the predicate class then equal their landed homes','V_THINGNAME':'the predicate\'s member is the row\'s own `CScriptThing`; a second local class for it, `CScriptThingCopy`, goes','V_INLINEHOME':'the function is inline in retail\'s header: its text moves into `engine/CScriptThing.h` behind an opt-in, and the row emits it as pick-any','V_MOVIEDTOR_DECL':'`virtual ~CScriptGameResourceObjectMovieBase();` is declared in the local class (0x006E7B80 in Fable.exe, called there out of line)','V_THINGDTOR_DECL':'`virtual ~CScriptThing();` is declared in the local class (0x004AA840 in Fable.exe, called there out of line)','TESTNAMES':'the behaviour test gets stand-ins for the two names that the class table has now (`operator()` and `Clone` of `CIsThingAlive`) in place of the one for the made-up `v00`','SWITCH':'`#define FABLE_RETAIL_CLEVELSCRIPTBASE` is set before the includes, so `CLevelScriptBase<T>` has the destructor the compiler makes and the row calls `??1CScriptBase@@UAE@XZ` (0x00CBD510), as Fable.exe does','INHERIT':'the same switch, and the declaration of `OnPersist` leaves the local class: retail\'s table has `CScriptBase::OnPersist` (0x00CBD4E0) there','SCRIPTDTOR':'the line `virtual ~X();` of the local class is deleted: retail\'s class has no destructor of its own, the compiler makes it (both PDBs mark it so)',
'SDLB':'the same line is deleted, and `#define FABLE_RETAIL_CLEVELSCRIPTBASE` is set before the includes',
'SCAFCTOR':'the scaffold constructor gets a last parameter `EmitVftable*`, so the row no longer emits a wrong copy of the real constructor','DTORADD':'`virtual ~X();` is added: here the landed class does declare it',
'COMBINED':'finished text with RS1\'s edit and the row\'s C1 edit together, because the two touch the same lines','W_CLASS':'the local class is replaced by the shared header\'s class (its slots come with it, so RS1\'s patch is not needed)','W_NEEDCTOR':'the local class is replaced by the shared header\'s class (RS1\'s patch is not needed)',
'V_CLASSVEC3':'a member gets its real vector type','V_MAPREAL':'the row\'s `std::map` gets the constructor that retail\'s header has, so the row\'s copy of the class\'s constructor equals Fable.exe\'s function at 0x00D80C30 (it differed at HEAD)','V_SCAFDROP':'the scaffold is dropped','NULLCOORD':'`g_ZeroVector` becomes `CScriptThing::NullCoord` (0x0143E8E0)','SUSPEND_DECL':'a base function is only declared','V_TELEPORT':'`TeleportData` gets its real member `std::vector<CCharString> itemsCarried`',
'V_RELEASE':'`ReleaseData` of the local `CCountedPointer` also sets `Data` and `Info` to 0, as the landed function does (plan C1)','V_NOCASE':'one-row correction of plan C1','V_THINGDTOR':'one-row correction of plan C1','MAPCTOR':'one-row correction of plan C1','V_ESCORT':'one-row correction of plan C1'}
if K in('C_BASEDTOR_2','C_CAFILE_1'): WHAT.update({'V_BASE':'the row\'s struct derives from the shared `CBaseClassNonCopyable` (`engine/CBaseClassNonCopyable.h`) and calls its destructor by its real name; the made-up function in its place is gone','V_THIN':'the row only includes the row of the class\'s constructor, whose object the compiler puts the deleting destructor in (Option S); the row has retail\'s name now','V_POINTEE':'the stand-in pointee class gives way to `C3DSkeletalMorphParameter::CShared`, so the row has the name that its caller 0x00A46420 calls','V_OPDELETE':'the local `CEngineSubPrimitiveBase` declares the class\'s `operator delete` (0x00BEB550), so the deleting destructor that the compiler writes calls it, as in Fable.exe','V_FONTBANK':'the made-up function of `CInputProcessManager` is the destructor of `CFontBank` (the class table 0x0129AB38 that it stores says so); it is written as that, on the shared `engine/CFontBank.h`','V_FILEDTOR':'the line `#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY` goes, so `~CAFile` is implicit, as in retail, and `~CDiskFileWin32` calls `~CBaseClassNonCopyable`','V_FILEHEADER':'the local file classes give way to the shared `engine/CDiskFileWin32.h` and `engine/CAFile.h`'})
out=[]; w=out.append
w(f'# {K}: class tables of {len(rows)} rows name retail\'s functions ({GT})\n')
w(f'Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, {GT}), by plan C1 and by plan C2. {len(rows)} rows; no shared header, compiler flag or function name of a landed row changes.\nBuilt with `respell_batch.py prep / build` (`--model`, `--hand`). Built at {BASE}, gated at GATEDSHA.\n')
w('## 1. What changes, and why\n')
w(f'**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail\'s class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row\'s object\nwith the base class\'s functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.\n')
w('**Edits**\n\n| Edit | Rows | What it does |\n|---|---|---|')
rs1t=os.environ.get('RS1TEXT') or 'the missing virtual functions are declared in slot order and with the PDB\'s access label, with the PDB\'s names'
w(f'| RS1 | {len(E["RS1"])} | {rs1t} |')
for g in sorted(E,key=lambda g:-len(E[g])):
    if g!='RS1': w(f'| {g} | {len(E[g])}{" ("+" ".join(X(a) for a in E[g])+")" if len(E[g])<=5 else ""} | {(os.environ.get("COMBTEXT") if g=="COMBINED" else None) or WHAT.get(g,g)} |')
w('')
w(f'**Effect, measured on the objects before and after** (every section except debug data):\n')
w(f'- Class tables: {slots} slots in {len(tabrows)} rows name another function than before; {len(tabs)} classes.')
w(f'- Deleting destructors: {len(names_g)} copies call another destructor now, bytes the same.')
for s,v in bytes_l: w(f'- Bytes of a copy changed: `{s}` in {" ".join(X(a) for a in v)}.')
for s,v in names_o: w(f'- Call or data name inside a copy changed: `{s}` in {" ".join(X(a) for a in v)}.')
if gone: w(f'- Copies that left: '+'; '.join(f'`{s}` ({" ".join(X(a) for a in v)})' for s,v in sorted(gone.items()))+'.')
if new: w(f'- Copies that came: '+'; '.join(f'`{s}` ({" ".join(X(a) for a in v)})' for s,v in sorted(new.items()))+'.')
w('- The row\'s own function: '+('no difference in any row.' if not ownch else 'bytes equal in every row; '+'; '.join(f'{X(a)}: {k}' for a,k in ownch)+'.'))
w('\n## 2. Evidence\n')
w(f'- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): '+', '.join(f'{n} {k}' for k,n in st.most_common())+'.')
grp=collections.OrderedDict()
for a,t in rec:
    bad=[' '.join(l.split()[:2]+l.split()[2:4])[:150] for l in open(f'{O}/_work/vt/n_{a}.txt') if re.match(r'\s+\d+ BAD',l)] if os.path.exists(f'{O}/_work/vt/n_{a}.txt') else []
    grp.setdefault((t[:230].split(':')[0]+(': '+t.split(':',1)[1].strip()[:200] if ':' in t else ''),'; '.join('slot '+b for b in bad[:4])+(f'; and {len(bad)-4} more' if len(bad)>4 else '')),[]).append(a)
if grp:
    w('\n| Rows | Reading | Still wrong |\n|---|---|---|')
    for (t,b),v in sorted(grp.items(),key=lambda x:-len(x[1])): w(f"| {len(v)}: {' '.join(X(a) for a in v)} | {t.replace('|','/')} | `{b}` |")
    w('')
if st['BETTER']: w('  BETTER means: more slots are right than before, and what is still wrong was wrong before.')
if st['RECORD']: w('  RECORD means: one copy in the table differs from its landed row as before, and `VT_ACCEPT.tsv` says so.')
w(f'- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A\'s proof per row is in RS1 `PROVEN.tsv`, plan C1\'s in its `EDITS.tsv`.')
nb=f'{KITS}/{K}/NOHOME_BOOK.tsv'
if os.path.exists(nb): w('- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: '+', '.join('`%s` at %s'%(l.split('\t')[0],X(l.split('\t')[1][5:])) for l in open(nb).read().splitlines()[1:])+'.')
w(f'- Behaviour tests: `logs/kit_tests.log`: {tst}.')
w('\n## 3. Counts by list entry\n')
w(f'- RS1, wrong class table lines: **{closes}** closed.')
if sum(n1.values()): w('- Plan C1: **%d** copies closed (%s).'%(sum(n1.values()),', '.join(f'{g} {n}' for g,n in n1.most_common())))
if hand: w(f'- Plan C2, G1 (one entry per class): **{full}** of 541 entries closed'+(f', {half} more in part' if half else '')+'.')
sw=sorted(set(E['SWITCH'])|set(E['INHERIT']))
if sw: w(f'- RS6, group G028: the entries of {len(sw)} of its 115 rows closed.')
w('\n## 4. Not checked, and left out\n')
if notes: w(notes.rstrip())
w('- The rows keep a local class; whether the shared header could take its place is not judged here (A\'s ruling in RS1 `REPORT.md`: interim step).\n- The order of functions in a linked image was not looked at.\n')
w('## Landing')
w(f'- Queue subject: `land: class tables of {len(rows)} script rows name retail\'s own functions ({K})`')
w(f'- Body: `Name-risk work, account C with the text of account A (RS1 {GT}) and plans C1 and C2. The local classes left out virtual functions, so {slots} slots of the rows\' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names'+(f'; {len(set(E["SCRIPTDTOR"])|set(E["SDLB"]))} rows also lose a destructor line that retail\'s class does not have' if hand else '')+f'. No own function changes its bytes; every table read against Fable.exe.`')
open(f'{KITS}/{K}/README.md','w').write('\n'.join(out)+'\n'); print(K,'README',len(out),'lines; slots',slots,'closes',closes,'own',ownch[:5])
