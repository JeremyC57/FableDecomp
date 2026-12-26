TITLE='AI state groups over four abstract bases write whole class tables, NROWS rows'
SUBJECT='AI state groups over four abstract bases write whole class tables, NROWS rows'
BODY='The default constructors of CAIStateGroup_ServeFood, _MinionBehaviourCrowdBase, _JackOfBladesBase and _VersusEnemyBase and of six classes derived from them stand on the shared headers, and the class tables they write have all slots of Fable.exe. Three deleting destructors and ~CAIStateGroup_VersusEnemyBase get their real names.'
PROBLEM='The constructors wrote their class as a small local model with one or two virtual functions, so the class table in the object had one or two slots where Fable.exe has 14 to 18. Three deleting destructors were hand-written functions with a made-up name, and the destructor of CAIStateGroup_VersusEnemyBase stood under `FableDestVal_008fe477`.'
OPEN='Nothing of this kit. The other state groups whose header declares a compiler-generated constructor follow in kits of their own.'
WHAT={'FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
'FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
'FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE_CTOR_INLINE':'the default constructor with its body `{ }`, in the class',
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
'''
_B='''| Constructor | Class | Ego_r.pdb | FableWin.pdb | Slots of the class table | Calls in Fable.exe |
|---|---|---|---|---|---|
| 0x008FE616 | `CAIStateGroup_ServeFood` | compiler-generated | compiler-generated | 0x0128AA1C, 17, slots 14 to 16 pure | none; the two flags alone are the proof |
| 0x009009EA | `CAIStateGroup_MinionBehaviourCrowdBase` | compiler-generated | compiler-generated | 0x0128C494, 18, slots 14 to 17 pure | 0x00902876, 0x00902E4C |
| 0x00902FE8 | `CAIStateGroup_JackOfBladesBase` | compiler-generated | compiler-generated | 0x0128D384, 15, slot 12 pure | 0x00903099, 0x009030BC, 0x0090321B, 0x009032CD |
| 0x009013FA | `CAIStateGroup_VersusEnemyBase` | compiler-generated | compiler-generated | 0x0128CBA4, 15, slot 12 pure | 0x00901442, 0x00902B77, 0x00902E86 |
'''
ITEMS=['**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06), six constructors.** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor\'s own row is a thin row of it. The flags were read from the class records of both PDBs, the places in Fable.exe from the code section.\n\n'+_T,
'**Four base classes without an `Alloc` factory.** R1 does not cover them, so their constructors have a written body, `X() { }`, in the class, behind a switch that is off by default. No object at HEAD changes by it. The constructors of the derived classes call them in Fable.exe too. 0x009013FA is pick-any at HEAD already, the other three change with this kit.\n\n'+_B,
'**Deleting destructors and one destructor.** 0x00901422, 0x00901466 and 0x00902B86 are slot 0 of 0x0128CBA4, 0x0128CBE4 and 0x0128D21C; they are thin rows of an `Alloc` file whose object writes them. The names stand in Ego_d.pdb. 0x008FE477, ~CAIStateGroup_VersusEnemyBase, is called by these three and by nothing else in Fable.exe (0x00901425, 0x00901473, 0x00902B89); both PDBs mark it compiler-generated.',
'**Three `Alloc` rows are edited.** 0x00902BA2, 0x00902E3B and 0x009032BC take the implicit constructor and the right mode for the deleting destructor of the tracked pointers they write: speed-mode code for `CThing` (0x004A9710) and `const CThing`, size-mode code for `CThingCreatureBase` (0x004D6915). The `Alloc` functions themselves are unchanged, byte for byte.',
'**Scaffolding.** The rows of the four base constructors hold a small local class over the abstract base. It exists only so that the compiler writes the constructor of the base out of line; it has no class table.']
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='The head comments of 0x008FE616, 0x009009EA, 0x00902FE8 and 0x009013FA are new and name the class table, the callees and the class header. The four rows with a new name got new head comments. Notes on the local model of a row went together with the model. The `Alloc` rows and the rows of the derived classes keep theirs, with the `// Leaf:` line where it was missing.'
