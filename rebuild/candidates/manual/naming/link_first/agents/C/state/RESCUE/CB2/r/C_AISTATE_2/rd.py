TITLE='eleven AI state groups write whole class tables, NROWS rows'
SUBJECT='eleven AI state groups write whole class tables, NROWS rows'
BODY='The default constructors of CAIStateGroup_ServeFood, _MinionBehaviourCrowdBase and _VersusEnemyBase, of six classes over them and _JackOfBladesBase, and of _VillageTaskPickCrops and _IceTrollIcicleAttack stand on the shared headers, and the class tables they write have all slots of Fable.exe. Five deleting destructors and ~CAIStateGroup_VersusEnemyBase get their real names.'
PROBLEM='The constructors wrote their class as a small local model with one or two virtual functions, so the class table in the object had one or two slots where Fable.exe has 14 to 18. Five deleting destructors were hand-written functions with a made-up name, and the destructor of CAIStateGroup_VersusEnemyBase stood under `FableDestVal_008fe477`.'
OPEN='Nothing of this kit. The other state groups whose header declares a compiler-generated constructor follow in kits of their own.'
WHAT={'FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
'FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
'FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_IMPLICIT_CTOR':'takes the declaration of the constructor away (rule R1); the tracked pointer gets its real type, CIntelligentPointer<CVillageTaskPickCrops>',
'FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_IMPLICIT_CTOR':'takes the declaration of the constructor away (rule R1)',
'FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
'FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING_IMPLICIT_CTOR':'takes the declaration of the constructor away (rule R1)'}
_T='''| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row | Class table stored at |
|---|---|---|---|---|---|
| 0x008FE65C | `CAIStateGroup_ServeFoodAtTavern` | compiler-generated | compiler-generated | 0x00901A49 | 0x00901A61 |
| 0x00901A18 | `CAIStateGroup_ServeFoodAtHome` | compiler-generated | compiler-generated | 0x00902CB8 | 0x00902CD0 |
| 0x00902873 | `CAIStateGroup_MinionBehaviourPodiumEmoteNeutral` | compiler-generated | compiler-generated | 0x00902E3B | 0x00902E53 |
| 0x009030B9 | `CAIStateGroup_JackOfBladesStage3` | compiler-generated | compiler-generated | 0x009032BC | 0x009032D4 |
| 0x00902B74 | `CAIStateGroup_VersusRockTroll` | compiler-generated | compiler-generated | 0x00902E75 | 0x00902E8D |
| 0x0090143E | `CAIStateGroup_VersusScorpionKing` | compiler-generated | compiler-generated | 0x00902BA2 | not expanded: jump to the constructor at 0x00902BB0 |
| 0x008FFAD0 | `CAIStateGroup_VillageTaskPickCrops` | compiler-generated | compiler-generated | 0x009023F8 | not expanded: jump to the constructor at 0x00902406 |
| 0x00901310 | `CAIStateGroup_IceTrollIcicleAttack` | compiler-generated | compiler-generated | 0x00902B32 | not expanded: jump to the constructor at 0x00902B40 |
'''
_B='''| Constructor | Class | Ego_r.pdb | FableWin.pdb | Slots of the class table | Calls in Fable.exe |
|---|---|---|---|---|---|
| 0x008FE616 | `CAIStateGroup_ServeFood` | compiler-generated | compiler-generated | 0x0128AA1C, 17, slots 14 to 16 pure | none; the two flags alone are the proof |
| 0x009009EA | `CAIStateGroup_MinionBehaviourCrowdBase` | compiler-generated | compiler-generated | 0x0128C494, 18, slots 14 to 17 pure | 0x00902876, 0x00902E4C |
| 0x009013FA | `CAIStateGroup_VersusEnemyBase` | compiler-generated | compiler-generated | 0x0128CBA4, 15, slot 12 pure | 0x00901442, 0x00902B77, 0x00902E86 |
'''
ITEMS=['**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06), eight constructors.** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor\'s own row is a thin row of it. The flags were read from the class records of both PDBs, the places in Fable.exe from the code section.\n\n'+_T,
'**Three base classes without an `Alloc` factory.** R1 does not cover them, so their constructors have a written body, `X() { }`, in the class, behind a switch that is off by default. No object at HEAD changes by it. The constructors of the derived classes call them in Fable.exe too. 0x009013FA is pick-any at HEAD already, the other two change with this kit.\n\n'+_B,
'**Deleting destructors and one destructor.** 0x008FFAF4, 0x00901338, 0x00901422, 0x00901466 and 0x00902B86 are slot 0 of 0x0128BADC, 0x0128CAEC, 0x0128CBA4, 0x0128CBE4 and 0x0128D21C; they are thin rows of an `Alloc` file whose object writes them. The first two names stand in FableWin.pdb, the others in Ego_d.pdb. 0x008FE477, ~CAIStateGroup_VersusEnemyBase, is called by the last three and by nothing else in Fable.exe (0x00901425, 0x00901473, 0x00902B89); both PDBs mark it compiler-generated.',
'**Section alignment.** 0x008FFAD0 and 0x00901310 had 16-byte alignment and have 1 now, because their files are size-mode code like the functions around them. Both addresses are a multiple of 16; the owner\'s rule of 2026-12-26 for such a start holds ("accept spacing rule as long as it doesnt cause the code to be different from retail"; leafeq.py R1d, rebuild/oracles/size_stretch.tsv). Size, bytes, relocations, every other section flag and the step-4 grade of the two rows are the same as at HEAD; only the alignment goes from 16 to 1. The three conditions: no filler byte stands before the function, at least ten starts off 16 without a filler byte lie on each side of it (0x008FD21F to 0x009034EF has 1,048 functions and no filler at all), and the function has alignment 1 in FableWin.pdb and 16 in neither PDB.',
'**Five `Alloc` rows are edited.** 0x009023F8 takes the implicit constructor. 0x00902B32, 0x00902BA2, 0x00902E3B and 0x009032BC take it too, and the right mode for the deleting destructor of the tracked pointers they write: speed-mode code for `CThing` (0x004A9710) and `const CThing`, size-mode code for `CThingCreatureBase` (0x004D6915). The `Alloc` functions themselves are unchanged, byte for byte.',
'**Scaffolding.** The rows of the three base constructors hold a small local class over the abstract base. It exists only so that the compiler writes the constructor of the base out of line; it has no class table.']
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='The head comments of 0x008FE616, 0x009009EA and 0x009013FA are new and name the class table, the callees and the class header. The six rows with a new name got new head comments. Notes on the local model of a row went together with the model. The `Alloc` rows and the rows of the derived classes keep theirs, with the `// Leaf:` line where it was missing.'

ITEMS+=['''**0x009621F0 and the table 0x012960C4.** `CAIStateGroup_IceTrollIcicleAttack::Update()` builds a `CCreatureAction_IceTrollIcicleAttack` in place, and its local copy of that class wrote a table with 13 slots in place of 81. The row now takes every class from its shared header, so the table 0x012960C4 is right in every object that holds it. The constructor 0x00962920 has its body in the class, and Fable.exe expands it here (table store at 0x0096238A). With whole classes the compiler leaves it a call at its default threshold; `/d2inlT160` in `CATALOG_EDITS.tsv` gives retail's bytes without a keyword (82, 95, 110 and 130 were tried and leave the call).''']
