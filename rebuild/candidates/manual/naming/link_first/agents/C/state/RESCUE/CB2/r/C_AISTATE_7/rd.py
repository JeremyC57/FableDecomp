# rd.py of C_AISTATE_6/_7 (exec'd by tabreadme.py; M = r/KIT/)
import re,os,glob
_u=lambda a:'0x'+a.upper(); _K=M.rstrip('/').split('/')[-1]; _T='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
_C=[l.rstrip('\n').split('\t') for l in open(M+'classes.tsv') if l.strip()]; _in=open(M+'in.txt').read().split()
_txt=lambda a:open(M+'e/%s.cpp'%a).read()
_H=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]; _s0=[q for q in _H if q[2].startswith('??_G') and q[1]]
_thin=[a for a in _in if '#include "../src/compiled/' in _txt(a)]
_new=sorted(os.path.basename(p) for p in glob.glob(M+'inc/engine/CAIStateGroup_*.h') if not os.path.exists(_T+'include/engine/'+os.path.basename(p)))
TITLE=SUBJECT='%d AI state groups get their PDB classes in shared headers, and their class tables come from the Alloc files, NROWS rows'%len(_C)
BODY='Each of these AI state groups now has one shared header with its base class, its own virtual functions and its members as in Ego_r.pdb. Every row of the class uses it. The object of the Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor; the rows of these functions include that file.'
PROBLEM='The classes had no shared header. Each row wrote its own small local model, so the class table in the object had fewer slots than in Fable.exe.'
OPEN='The base classes without an `Alloc` factory and the constructors that the PDBs mark as written follow in a later kit.'
ITEMS=['**%d new headers, one per class.** %s. Base class, own virtual functions with slot and access, members and names come from Ego_r.pdb; the slots were read from the class tables in Fable.exe by script. The offsets are those of Ego_r.pdb and of Fable.exe; FableWin.pdb has every member 4 bytes later. A static assertion holds the size. Functions that no row and no table needs are left out.'%(len(_new),', '.join('engine/'+x for x in _new)),
'**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** Both PDBs mark the default constructor and the destructor of these classes as compiler-generated, and each class has an `Alloc` factory. So the headers declare neither, the `Alloc` row relies on the implicit constructor, and the constructor\'s own row is a thin row of it. The flags were read from the class records of both PDBs.\n\n| Class | Constructor | Ego_r.pdb | FableWin.pdb | `Alloc` row that writes it | Class table | Slot 0 |\n|---|---|---|---|---|---|---|\n'+''.join('| `CAIStateGroup_%s` | %s | compiler-generated | compiler-generated | %s | %s | %s |\n'%(c[5],_u(c[0]),_u(c[1]),_u(c[3]),_u(c[2])) for c in _C),
'**%d deleting destructor%s the name%s.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; the class comes from the RTTI of the table.'%(len(_s0),' gets' if len(_s0)==1 else 's get','' if len(_s0)==1 else 's'),
'**%d rows leave their local classes.** They include the shared headers of the state group, the brain, the creature and the components they read; their own functions keep their bytes.'%(len(_in)-len(_thin)),
'**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>` and `<const CThing>` are speed-mode code; the `Alloc` files are size-mode code. %d files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home.'%sum('SPEED_DELETING' in _txt(a) for a in _in)]
WHAT={'FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_WRITTEN_CTOR':'the default constructor 0x009009A7 with its empty body in the class','FABLE_RETAIL_CTCNYMPH_FLOATAROUND':'public members of `CTCNymph` that 0x0091C3D0 calls or expands','FABLE_RETAIL_CTHINGCREATUREBASE_PEEKINITIALPOS':'`PeekInitialPos`, expanded in 0x00911F80',
'FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IDLE_BASE':'the base class `CAIStateGroup_CreatureIdleUnderground`, as in the RTTI of Fable.exe and in both PDBs',
'FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER':'the protected accessor `GetCreatureModeManager`, expanded in 0x0096F020 and 0x0096F030',
'FABLE_RETAIL_CTCVILLAGE_SCHOOLTIMES':'`GetSchoolTimes`, `IsTimeToGoToSchool` and `IsTeacherTeaching`'}
if _K.endswith('6'):
    ITEMS+=['**Two functions of `CAIStateGroup_CreatureSeekEnemyUnderground`.** 0x00920990 and 0x00920DC0 use the shared header of this class. Its base there is `CAIStateGroupBase`; the RTTI of the table 0x0128C90C and both PDBs give `CAIStateGroup_CreatureIdleUnderground`. A switch gives the right base.',
    ]
else:
    ITEMS+=['**Two functions of `MinionBehaviourSad`.** 0x00902849 is `?GetLeafConfrontationSpeech@CAIStateGroup_MinionBehaviourSad@@UBE?AW4EReactionSpeechType@@XZ` in both PDBs; the home had a free function name. 0x0096F180 `FoundDeadSpouse` calls the search 0x0096F260 with its body in view, as in the header of retail: VC7.1 then knows that the call keeps no pointer to the local variable and reads it after the constructor of the pointer object, as Fable.exe does.',
    '**The base class `CAIStateGroupBehaviourBase`.** Slot 0 of its table 0x0128C444 (0x009009CE) and its destructor 0x008FE006 had free function names. Both are compiler-generated in the PDBs; the object of 0x00902E25 writes them, and their rows include that file. The two callers of 0x008FE006 are 0x009009CE and 0x0090284D, both in this kit.',
    '**Constructor of the base class.** 0x009009A7 is `CAIStateGroupBehaviourBase::CAIStateGroupBehaviourBase()`. Both PDBs mark it as compiler-generated, but the class has no `Alloc` factory, so rule R1 does not cover it: its body is written in the shared header behind a switch that only 0x00902E25 sets, and the row is a thin row of that file.',
    '**0x008FDA2E** is the deleting destructor of `CAIStateGroup_WorkBase<CAIStateGroupBase>`; the object of 0x008FFE18 writes it, and the row is a thin row of that file.',
    '**`CThingFilter_IsRelatedTo` stays a class of the row 0x0096F180.** `local_models.py` asks about it. There is no shared header for this filter; at HEAD the home of its operator 0x006A8880 has it as a class of its own too. Its record is the same in Ego_r.pdb and FableWin.pdb and the row follows it: 4 bytes, one member `const CThing& Thing` at +0, a written constructor from `const CThing&`, and `operator()`. The two other rows with the class (0x006A8880, 0x0096F260) are not changed; a shared header for all three is later work.',
    '**One PDB.** `IsTeacherTeaching`, `GetVillageTime` and `GetDaySpeed` stand in FableWin.pdb only; 0x0090FDB0 expands them.']
_al=[l.split() for l in open(M+'alignchk.txt') if l.startswith('ALIGN ')] if os.path.exists(M+'alignchk.txt') else []
if _al:
    _z=[_u(x[1][2:].zfill(8)) for x in _al if int(x[1],16)%16==0]
    ITEMS.append('**Section alignment.** %d rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. %s'%(len(_al),'None of the addresses is a multiple of 16.' if not _z else 'Multiples of 16 among them: %s.'%', '.join(_z)))
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='Notes on the local model of a row went together with the model.'
