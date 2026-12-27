# rd.py of C_AISTATE_5 (exec'd by tabreadme.py; M = r/KIT/)
import re,os,glob
_u=lambda a:'0x'+a.upper(); _g=open(M+'gen5.py').read(); _n={}
for _x in ('A','OWN','CT','G0','D1'): exec(re.search(r'^%s=\{.*\}$'%_x,_g,re.M)[0],_n)
A,CT,G0,D1=_n['A'],_n['CT'],_n['G0'],_n['D1']; CT=dict(CT,MinionReactToCrimeFromSleep='00900b81')   # 2026-12-27: moved here from C_AISTATE_2
for _x in (A,CT,G0,_n['OWN'],D1): _x.pop('WorkInWarehouse',None)   # 2026-12-27: moved to C_AISTATE_3
_H=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
_n0=sum(q[2].startswith('??_G') for q in _H)
TITLE=SUBJECT='constructors, class tables and destructors of %d more AI state groups come from their Alloc files, NROWS rows'%len(CT)
BODY='The default constructors of these AI state groups are compiler-generated in both PDBs, so their classes no longer declare one (rule R1). The object of an Alloc function writes the constructor, the class table with all slots of Fable.exe, the deleting destructor in slot 0 and the destructor; the rows of these functions include that file.'
PROBLEM='The rows of the constructors wrote their class as a small local model, so the class table in the object had fewer slots than in Fable.exe. Now the file of the `Alloc` function writes the table, on the shared header. The rows of the constructor, the deleting destructor and the destructor include it and have no code of their own.'
OPEN='Base classes without an `Alloc` factory (`MeleeCombatNearbyBase` and others) and constructors that the PDBs mark as written follow in C_AISTATE_2.'
ITEMS=['**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor\'s own row is a thin row of it. All %d constructors of this kit fulfil it; the flags were read from the class records (type streams) of both PDBs.\n\n| Class | Constructor | Ego_r.pdb | FableWin.pdb | `Alloc` row that writes it | Class table | Slot 0 | Destructor |\n|---|---|---|---|---|---|---|---|\n'%len(CT)+''.join('| `CAIStateGroup_%s` | %s | compiler-generated | compiler-generated | %s | %s | %s | %s |\n'%(c,_u(CT[c]) if c in CT else 'expanded in `Alloc`, no function of its own',_u(A[c]),_u(t),_u(z),_u(D1[c]) if c in D1 else 'expanded in slot 0') for c,(z,t) in G0.items()),
'**Three `Alloc` files write two classes.** 0x00901DC5 (`SkillPractice`) also writes the constructor, the table and the destructor of its base `ApprenticeHero`; 0x009028E3 (`MinionReactToCrimeFromSleep`) those of `MinionReactToCrime`; 0x00902ACC (`DeedReactionRootFromSleep`) those of `DeedReactionRoot`. In size mode the compiler expands a destructor into the deleting destructor when only one uses it. Fable.exe calls these three destructors, because two deleting destructors use them; so the file of the derived class is the one that gives the bytes.',
'**%d destructors, implicit in their classes.** Both PDBs mark them as compiler-generated: %s. Before, they were local structs with made-up names or, for 0x009017F2, had the name of another class: HEAD calls it `~CAIStateGroup_CarryCrateAndFollow`, but the caller is slot 0 of the table 0x0128CD50 (0x009017D6), so it is `~CAIStateGroup_TavernKeeper`. The destructor of `CarryCrateAndFollow` is 0x009016B6 (called from 0x0090169A, table 0x0128CCD8).'%(len(D1),', '.join('%s `~CAIStateGroup_%s`'%(_u(a),c) for c,a in D1.items())),
'**%d deleting destructors get their names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; where no PDB lists it, the class name comes from the RTTI of the table.'%_n0,
'**Seven homes of functions that the tables or these homes use.** 0x00903134 and 0x00903137 (`HoverHornetQueen::IsCombatStateGroup`, `GetStateGroupType`), 0x0090292B (`HoverWanderAroundThing::IsCombatStateGroup`), 0x0095AB30 (`HoverHornetQueen::OnReplace`), 0x00966930 (`TavernServer::InitStateGroup`) and 0x009685C0 (`TavernKeeper::InitStateGroup`) had a stand-in class or a free function; they now have the names of both PDBs and stand on the shared headers. 0x0095AA00 is `?ClearUpBabies@CAIStateGroup_HoverHornetQueen@@IAEXXZ` (both PDBs), not `KillBossHelpers`: its only caller is `OnReplace`, it only passes the job on to `CTCBoss::KillHelpers`, it stands before `OnReplace` in Ego_r.pdb as in Fable.exe, and no other method of the class without arguments and result is left for it.',
'**Six classes had a header, and their `Alloc` file had a local class all the same.** 0x008FED9B, 0x00901FD1, 0x00902302, 0x0090243A, 0x0090248A and 0x0090256C stand on engine/CAIStateGroup_<class>.h now. Four of these headers get the missing declarations behind a switch.',
'**The own virtual functions of the classes.** Some headers left out virtual functions of the class, so the table held the function of the base class in these slots. They are declared now behind a switch, with the names and the access of the PDBs.',
'**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>`, `<const CThing>`, `<const CThingCreatureBase>`, `<const CThingGameObject>` and `<CThingBuilding>` are speed-mode code; the `Alloc` files are size-mode code. %d files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home.'%sum('SPEED_DELETING' in open(p).read() for p in glob.glob(M+'e/*.cpp')),
'**`~CDefPointer<const CSummonerDef>`.** 0x00902EBD and 0x00902F17 hold an unused copy of 0x008CBF90, which is speed-mode code. The two files write the destructor and `Release` out before their size-mode line, so the copies equal the homes; this is scaffolding, marked as such.']
def _sw(f):
    h=open(f).read(); hd=os.path.basename(f)[:-2]
    for m in re.finditer(r'(?ms)^#if(n?)def (FABLE_RETAIL_\w+?_(IMPLICIT_CTOR|OVERRIDES|ALLOC_UNIT))\b(.*?)^#(?:else|endif)',h):
        s,k,b=m[2],m[3],m[4]
        v=', '.join('`%s`'%x for x in dict.fromkeys(re.findall(r'(?m)^\s+(?:virtual|static) [^(]*?(\w+)\(',b)))
        if k=='IMPLICIT_CTOR':
            t=re.findall(r'(?m)^\s+(?:std::vector<.*> >|CIntelligentPointer<[^>]+>) (\w+);',b)
            WHAT.setdefault(s,'takes the declaration of the constructor away (rule R1)')
            if t: WHAT[s]+=('; `%s` get%s the PDB type, same offset and size'%('`, `'.join(t),'s' if len(t)==1 else '')) if 'PDB type' not in WHAT[s] else ''
        else: WHAT[s]=('the own virtual functions ' if k=='OVERRIDES' else 'the missing members ')+v+'; declarations only'
WHAT={}
for f in sorted(glob.glob(M+'inc/engine/CAIStateGroup_*.h')): _sw(f)
WHAT['FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ONREPLACE']='`OnReplace` and `ClearUpBabies`; declarations only'
_al=[l.split() for l in open(M+'alignchk.txt') if l.startswith('ALIGN ')] if os.path.exists(M+'alignchk.txt') else []
if _al:
    _z=[_u(x[1][2:].zfill(8)) for x in _al if int(x[1],16)%16==0]
    ITEMS.append('**Section alignment.** %d rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. %s'%(len(_al),'None of the addresses is a multiple of 16.' if not _z else 'Multiples of 16 among them: %s.'%', '.join(_z)))
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='Notes on the local model of a row went together with the model.'
ITEMS=list(ITEMS)+['''**Two rows without an edit.** 0x008FD288 (`~CAIStateGroupBase`) includes the file of 0x008FE862, and 0x008FE105 (slot 0 of HoverMovementBase) that of 0x0090292E. The kit changes both files, so the two rows are in it; their own files are not in the stage. 0x008FD288 is an edited row of C_AISTATE_3 too, where it becomes a thin row of 0x008FD255. If C_AISTATE_3 lands first, the row leaves this kit.''']
