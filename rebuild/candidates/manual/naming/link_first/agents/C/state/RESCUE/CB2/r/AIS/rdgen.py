# rd.py of C_AISTATE_3/_4: exec'd by tabreadme.py; M = r/KIT/. Every number from the kit's lists and texts.
import re,os,glob
C=[dict(zip(h,l.rstrip('\n').split('\t'))) for h in [open(M+'CLAIMLIST.tsv').readline().rstrip('\n').split('\t')] for l in open(M+'CLAIMLIST.tsv').readlines()[1:]]
_u=lambda a:'0x'+a.upper(); _K=M.rstrip('/').split('/')[-1]; _T='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
_txt=lambda a:open(M+'e/%s.cpp'%a).read()
_named={l.split('\t')[0] for l in open(M+'HAND0.tsv') if l.strip()}; _n0=sum(c['slot0_row'] in _named for c in C)
_loc=sum(bool(re.search(r'(?m)^\s*(struct|class)\s+\w+[^;{()]*\{',re.sub(r'//[^\n]*','',open(glob.glob(_T+'src/compiled/*/*/*_%s.cpp'%a)[0]).read()))) for a in open(M+'in.txt').read().split())
_sp=[a for a in open(M+'in.txt').read().split() if 'SPEED_DELETING' in open(M+'e/%s.cpp'%a).read()]; _mem=[]; WHAT={}
for c in C:
    s='FABLE_RETAIL_'+c['class'].upper()+'_IMPLICIT_CTOR'; h=open(M+'inc/'+c['header']).read(); own=[]
    for b in re.findall(r'(?ms)^#ifdef %s\n(.*?)^#(?:else|endif)'%s,h): own+=re.findall(r'(?m)^\s+(CIntelligentPointer<[^>]+>) (\w+);',b)
    for x,y in own: _mem.append((c['class'],x,y))
    WHAT[s]='takes the declaration of the constructor away (rule R1)'+(', and gives '+', '.join('`%s`'%y for _,y in own)+' its own type `CIntelligentPointer<...>`; same offset and size' if own else '')
N=len(C); _al=[l.split() for l in open(M+'alignchk.txt') if l.startswith('ALIGN ')] if os.path.exists(M+'alignchk.txt') else []
TITLE=SUBJECT='constructors, class tables and deleting destructors of %d more AI state groups come from their Alloc files, NROWS rows'%N
BODY='The default constructors of %d AI state groups are compiler-generated in both PDBs, so their classes no longer declare one (rule R1). The object of each class\'s Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor in slot 0; the rows of these two functions include that file.'%N
PROBLEM='%d of the rows wrote their class as a small local model, so the class table in the object had fewer slots than in Fable.exe. Now each class has one file: the one of its `Alloc` function, on the shared header. The rows of the constructor and of the deleting destructor include it and have no code of their own.'%_loc
_K3='C_AISTATE_3' in M
OPEN='Nothing of this kit. State groups with a derived class in the same source file, groups without an `Alloc` factory and the constructors that the PDBs mark as written follow in C_AISTATE_5. '+('VillageTaskPickCrops (0x008FFAD0, 0x008FFAF4, 0x009023F8)' if _K3 else 'IceTrollIcicleAttack (0x00901310, 0x00901338, 0x00902B32)')+' stays as it is at HEAD and comes with the kit of the constructors whose section alignment changes at an address that is a multiple of 16.'
_hn=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]; _s0={c['slot0_row'] for c in C}; _vh=[q for q in _hn if q[0] not in _s0 and q[2][:3] not in ('??0','??1','??_')]
_ovc=[c['class'] for c in C if '_OVERRIDES' in open(M+'inc/'+c['header']).read()]
for c in _ovc:
    s='FABLE_RETAIL_'+c.upper()+'_OVERRIDES'; h=open(M+'inc/engine/%s.h'%c).read(); b=re.search(r'(?ms)^#ifdef %s\b.*?^#endif'%s,h)[0]
    WHAT[s]='the own virtual functions '+', '.join('`%s` (slot %s, %s)'%(f,n,ad) for f,n,ad in re.findall(r'(?m)^\s+virtual [^(]*?(\w+)\(.*?// slot (\d+)\s+(0x\w+)',b))+'; declarations only'
for c in ('WorkSawingWood','WorkHammerAnvil'): WHAT['FABLE_RETAIL_CAISTATEGROUP_%s_ACTIONPOINTRHSET'%c.upper()]='`ActionPointRHSet` in its PDB type `CRightHandedSet`; same offset'
_OV='**The own virtual functions of the classes.** %d headers left some of them out, so the table held the base class\'s function in these slots. They are declared now behind a switch, with the names and the access of the PDBs, which are the names of their homes.%s'%(len(_ovc),(' %d homes had a stand-in name and get theirs: %s. They stand on the shared headers now, in place of a stand-in function or class; nothing calls them but the class tables%s.'%(len(_vh),' '.join(_u(q[0]) for q in _vh),', except 0x0094B730, which 0x00900216 jumps to' if any(q[0]=='0094b730' for q in _vh) else '')) if _vh else '')
ITEMS=['**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor\'s own row is a thin row of it. All %d constructors of this kit fulfil it. No `Alloc` here expands the constructor, each one jumps to it: the proof is the two flags alone. They were read from the class records (type streams) of both PDBs.\n\n| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row, jumps to the constructor | Class table | Slot 0 |\n|---|---|---|---|---|---|---|\n'%N+''.join('| %s | `%s` | %s | %s | %s | %s | %s |\n'%(_u(c['ctor_row']),c['class'],c['Ego_r.pdb'],c['FableWin.pdb'],_u(c['Alloc_row']),_u(c['table']),_u(c['slot0_row'])) for c in C),
'**%d class headers get one switch each, off by default.** The headers declare the constructor; the switch takes the declaration away for the `Alloc` row and the rows that include it. No header line outside a switch changes.'%N+(' %d members that the headers hold as raw bytes get their PDB type behind the same switch, because the implicit constructor has to construct them: %s.'%(len(_mem),', '.join('`%s::%s`'%(a,z) for a,_,z in _mem)) if _mem else ''),
'**%d deleting destructors get their names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; where no PDB lists it, the class name comes from the RTTI of the table.'%_n0,
_OV,
'**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>`, `<const CThing>`, `<CThingBuilding>`, `<CThingPlayerCreature>` and `<const CThingPlayerCreature>` are speed-mode code; the `Alloc` files are size-mode code. %d files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home. The `Alloc` functions themselves are unchanged, byte for byte.'%len(_sp)]
if _al:
    _z=[_u(x[1][2:].zfill(8)) for x in _al if int(x[1],16)%16==0]
    ITEMS.append('**Section alignment.** %d rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. %s'%(len(_al),'None of the addresses is a multiple of 16.' if not _z else 'Of their addresses only %s %s a multiple of 16, by chance: they stand in the same run of unpadded functions.'%(', '.join(_z),'is' if len(_z)==1 else 'are')))
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='Notes on the local model of a row went together with the model.'
