TITLE='27 AI state groups write whole class tables, NROWS rows'
SUBJECT='27 AI state groups write whole class tables, NROWS rows'
BODY='The default constructors of CAIStateGroup_ServeFood, _MinionBehaviourCrowdBase and _VersusEnemyBase, of six classes over them and _JackOfBladesBase, and of _VillageTaskPickCrops and _IceTrollIcicleAttack stand on the shared headers, and the class tables they write have all slots of Fable.exe. Eight written constructors (OpinionReactionRoot, StealStealableItem, RecoverStealableItem, UsesSeat, three Gaze groups and ShopkeeperWatchPlayer) and more implicit ones join them. Deleting destructors and implicit destructors of these classes get their real names.'
PROBLEM='The constructors wrote their class as a small local model with one or two virtual functions, so the class table in the object had one or two slots where Fable.exe has 14 to 18. The deleting destructors were hand-written functions with a made-up name. Four implicit destructors stood under stand-in names: `FableDestVal_008fe477`, `CAggregate_00901596`, `CAggregate_00901635` and `_Dest_val(SymPair*)` (0x00927BE0).'
OPEN='The other state groups whose header declares a compiler-generated constructor follow in kits of their own.'
WHAT={
'FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_INITCREATUREPOSITION':'the override of slot 3, InitCreaturePosition 0x00918B50',
'FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_VIRTUALS':'the overrides of slots 2, 6, 10, 11 and 13',
'FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_VIRTUALS':'the override of slot 5, IsStillValid 0x009643D0',
'FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_VIRTUALS':'the overrides of slots 5 and 11, IsStillValid 0x00965520 and IsRunnable 0x00965320',

'FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_IMPLICIT_CTOR':'takes the declaration of the constructor away (rule R1); the tracked pointer gets its real type, CIntelligentPointer<CVillageTaskPickCrops>',
'FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_IMPLICIT_CTOR':'takes the declaration of the constructor away (rule R1)',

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
| 0x008FF98E | `CAIStateGroup_MeleeCombatNearby2` | compiler-generated | compiler-generated | 0x0090236E | 0x00902384 |
| 0x008FF9C0 | `CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` | compiler-generated | compiler-generated | 0x00902392 | 0x009023A8 |
| 0x009019EA | `CAIStateGroup_EatAtTavern` | compiler-generated | compiler-generated | 0x00902C83 | 0x00902C99 |
| 0x0090233C | `CAIStateGroup_MeleeCombatNearby` | compiler-generated | compiler-generated | 0x00902DB9 | 0x00902DCF |
| 0x00902C55 | `CAIStateGroup_EatAtHome` | compiler-generated | compiler-generated | 0x00902E99 | 0x00902EAF |
'''
_B='''| Constructor | Class | Ego_r.pdb | FableWin.pdb | Slots of the class table | Calls in Fable.exe |
|---|---|---|---|---|---|
| 0x008FE616 | `CAIStateGroup_ServeFood` | compiler-generated | compiler-generated | 0x0128AA1C, 17, slots 14 to 16 pure | none; the two flags alone are the proof |
| 0x009009EA | `CAIStateGroup_MinionBehaviourCrowdBase` | compiler-generated | compiler-generated | 0x0128C494, 18, slots 14 to 17 pure | 0x00902876, 0x00902E4C |
| 0x009013FA | `CAIStateGroup_VersusEnemyBase` | compiler-generated | compiler-generated | 0x0128CBA4, 15, slot 12 pure | 0x00901442, 0x00902B77, 0x00902E86 |
| 0x008FF247 | `CAIStateGroup_MinionSitOnSeatBase` | compiler-generated | compiler-generated | 0x0128B584, slot 16 pure | 12, in the constructors and `Alloc` functions of MinionSitAtWork, -AtInn, -AtSchool, -AtHome, -OnSeat and -Outside |
| 0x008FF94E | `CAIStateGroup_MeleeCombatNearbyBase` | compiler-generated | compiler-generated | 0x0128B954, slot 12 pure | 0x008FF991, 0x008FF9C3, 0x0090233F, 0x0090237F, 0x009023A3, 0x00902DCA |
| 0x009019AA | `CAIStateGroup_EatAtTable` | compiler-generated | compiler-generated | 0x0128CE6C, slots 14 and 15 pure | 0x009019ED, 0x00902C58, 0x00902C94, 0x00902EAA |
'''
ITEMS=['**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06), 13 constructors.** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor\'s own row is a thin row of it. The flags were read from the class records of both PDBs, the places in Fable.exe from the code section.\n\n'+_T,
'**Six base classes without an `Alloc` factory.** Ego_r.pdb and FableWin.pdb both mark the constructor compiler-generated, so the class declares none (the rule for all classes of 2026-12-26): ServeFood (0x008FE616), MinionBehaviourCrowdBase (0x009009EA) and VersusEnemyBase (0x009013FA) stand on the shared headers; MinionSitOnSeatBase (0x008FF247), MeleeCombatNearbyBase (0x008FF94E) and EatAtTable (0x009019AA) are thin rows of an `Alloc` file whose object writes them. The landed rows had local models with a written empty body; the kit takes it out. The constructors of the derived classes call them in Fable.exe too. 0x009013FA is pick-any at HEAD already, the others change with this kit (HOME_CHANGE.tsv). A has it on the MAY list by rule R1.\n\n'+_B,
'**Deleting destructors and one destructor.** 0x008FFAF4, 0x00901338, 0x00901422, 0x00901466 and 0x00902B86 are slot 0 of 0x0128BADC, 0x0128CAEC, 0x0128CBA4, 0x0128CBE4 and 0x0128D21C; they are thin rows of an `Alloc` file whose object writes them. The first two names stand in FableWin.pdb, the others in Ego_d.pdb. 0x008FE477, ~CAIStateGroup_VersusEnemyBase, is called by the last three and by nothing else in Fable.exe (0x00901425, 0x00901473, 0x00902B89); both PDBs mark it compiler-generated.',
'**Section alignment.** 0x008FFAD0 and 0x00901310 had 16-byte alignment and have 1 now, because their files are size-mode code like the functions around them. Both addresses are a multiple of 16; the owner\'s rule of 2026-12-26 for such a start holds ("accept spacing rule as long as it doesnt cause the code to be different from retail"; leafeq.py R1d, rebuild/oracles/size_stretch.tsv). Size, bytes, relocations, every other section flag and the step-4 grade of the two rows are the same as at HEAD; only the alignment goes from 16 to 1. The three conditions: no filler byte stands before the function, at least ten starts off 16 without a filler byte lie on each side of it (0x008FD21F to 0x009034EF has 1,048 functions and no filler at all), and the function has alignment 1 in FableWin.pdb and 16 in neither PDB.',
'**Five `Alloc` rows are edited.** 0x009023F8 takes the implicit constructor. 0x00902B32, 0x00902BA2, 0x00902E3B and 0x009032BC take it too, and the right mode for the deleting destructor of the tracked pointers they write: speed-mode code for `CThing` (0x004A9710) and `const CThing`, size-mode code for `CThingCreatureBase` (0x004D6915). The `Alloc` functions themselves are unchanged, byte for byte.',
'**Scaffolding.** The rows of the three base constructors hold a small local class over the abstract base. It exists only so that the compiler writes the constructor of the base out of line; it has no class table.']
TESTS='No test changes. Every row\'s test was run with the new text and passes.'
COMMENTS='The head comments of 0x008FE616, 0x009009EA and 0x009013FA are new and name the class table, the callees and the class header. The six rows with a new name got new head comments. Notes on the local model of a row went together with the model. The `Alloc` rows and the rows of the derived classes keep theirs, with the `// Leaf:` line where it was missing.'

ITEMS+=['''**0x009621F0 and the table 0x012960C4.** `CAIStateGroup_IceTrollIcicleAttack::Update()` builds a `CCreatureAction_IceTrollIcicleAttack` in place, and its local copy of that class wrote a table with 13 slots in place of 81. The row now takes every class from its shared header, so the table 0x012960C4 is right in every object that holds it. The constructor 0x00962920 has its body in the class, and Fable.exe expands it here (table store at 0x0096238A). With whole classes the compiler leaves it a call at its default threshold; `/d2inlT160` in `CATALOG_EDITS.tsv` gives retail's bytes without a keyword (82, 95, 110 and 130 were tried and leave the call).''']

ITEMS+=['''**Eight written constructors.** Both PDBs mark these constructors as written, so they stay declared and keep their body; they stand on the shared headers now, and each object writes the whole class table and the deleting destructor of slot 0 (a thin row).

| Constructor | Class | Class table | Deleting destructor |
|---|---|---|---|
| 0x008FF1F8 (protected) | `CAIStateGroup_UsesSeat` | 0x0128B53C | 0x008FF22B |
| 0x0090110E | `CAIStateGroup_OpinionReactionRoot` | 0x0128C984 | 0x00901152 |
| 0x0090151A | `CAIStateGroup_StealStealableItem` | 0x0128CC60 | 0x0090157A |
| 0x009015B9 | `CAIStateGroup_RecoverStealableItem` | 0x0128CC9C | 0x00901619 |
| 0x00918230 | `CAIStateGroup_GazeOutside` | 0x0128FE34 | 0x00918F30 |
| 0x009182B0 | `CAIStateGroup_GazeAtHome` | 0x0128FE7C | 0x00918F70 |
| 0x009182D0 | `CAIStateGroup_GazeAtWork` | 0x0128FEC4 | 0x00918F90 |
| 0x00927C00 | `CAIStateGroup_ShopkeeperWatchPlayer` | 0x01291784 | 0x00927DA0 |
''',
'''**Three implicit destructors.** Both PDBs mark ~CAIStateGroup_StealStealableItem (0x00901596), ~CAIStateGroup_RecoverStealableItem (0x00901635) and ~CAIStateGroup_GazeAtWork (0x00927BE0) as compiler-generated, so the classes declare none; the homes change from strong to pick-any. Each has one call in Fable.exe, in a deleting destructor: 0x0090157D in 0x0090157A, 0x0090161C in 0x00901619, 0x00927DA3 in 0x00927DA0.''',
'''**Why 0x00927BE0 is the destructor of GazeAtWork.** Its one caller 0x00927DA0 is the deleting destructor of the derived class ShopkeeperWatchPlayer (slot 0 of 0x01291784), and both destructors are implicit. ShopkeeperWatchPlayer has no member of its own, so its destructor adds nothing and the compiler leaves it out: in the object of 0x00927C00, built from the class as the PDBs have it, the deleting destructor of ShopkeeperWatchPlayer calls `??1CAIStateGroup_GazeAtWork@@UAE@XZ` and there is no destructor of ShopkeeperWatchPlayer. Fable.exe shows the same relation one class higher: the deleting destructor of GazeAtWork itself, 0x00918F90 (slot 0 of 0x0128FEC4), calls ~CAIStateGroup_Gaze (0x00918150), because GazeAtWork adds no member to Gaze. Ego_r.pdb has the function name for neither class; FableWin.pdb and Ego_d.pdb have both.''',
'''**A new header, engine/CAIStateGroup_ShopkeeperWatchPlayer.h.** The base (CAIStateGroup_GazeAtWork), the one override (IsRunnable, slot 11, 0x00927C80), the written constructor and `Alloc` come from the PDBs, the slots from Fable.exe. The implicit destructor is not declared. No row of the kit keeps a local copy of the class.''']



ITEMS+=['''**Seven more deleting destructors and two destructors under their right names.** They were hand-written functions with made-up names; now each is a thin row of an `Alloc` file whose object writes it. All names stand in both PDBs.

| Row | Class | Slot 0 of | Calls |
|---|---|---|---|
| 0x008FF972 | `CAIStateGroup_MeleeCombatNearbyBase` | 0x0128B954 | 0x008FD8D7 |
| 0x008FF9A4 | `CAIStateGroup_MeleeCombatNearby2` | 0x0128B99C | 0x008FD8D7 |
| 0x008FF9D6 | `CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` | 0x0128B9E4 | 0x008FD8D7 |
| 0x00902352 | `CAIStateGroup_MeleeCombatNearby` | 0x0128D05C | 0x008FD8D7 |
| 0x009019CE | `CAIStateGroup_EatAtTable` | 0x0128CE6C | 0x008FE5DD |
| 0x009019FC | `CAIStateGroup_EatAtTavern` | 0x0128CEB4 | 0x008FE5DD |
| 0x00902C67 | `CAIStateGroup_EatAtHome` | 0x0128D25C | 0x008FE5DD |

0x008FD8D7 is ~CAIStateGroup_MeleeCombatNearbyBase and 0x008FE5DD is ~CAIStateGroup_EatAtTable. Nothing else in Fable.exe calls them. Both PDBs mark both as compiler-generated, so the classes declare none and the homes change from strong to pick-any (HOME_CHANGE.tsv). The derived classes add no member, so their deleting destructors call the destructor of the base.''',
'''**Three virtual functions under their right names.** Tables of this kit point to them, and their rows had stand-in names: 0x0095EDE0 is OpinionReactionRoot::GetDebugText (slot 6 of 0x0128C984), 0x009643D0 is StealStealableItem::IsStillValid (slot 5 of 0x0128CC60) and 0x00965520 is RecoverStealableItem::IsStillValid (slot 5 of 0x0128CC9C). The names and the `const` stand in both PDBs. IsStillValid is const and writes `NeedsCleanup`, so the member is `mutable` in the two headers. `CEventHitBySpecialAbility::IsAbilityAggressive`, public and const in both PDBs, comes into engine/NEntityEvents_CEventHitBy.h behind a switch. GetDebugText reads the array `Behaviours` at its own address 0x013BB748.''']
TESTS='The test of 0x00927BE0 is new: the old one used the stand-in `_Dest_val`, which is gone, and did not link. The other tests are unchanged. Every row\'s test was run with the new text and passes.'
ITEMS+=['''**A data reference that changes its name and its offset together (0x0095EDE0, `DATA_ADDEND.tsv`).** GetDebugText returns the address of the member `Name` of an entry of the array `Behaviours`. HEAD named the address of the first `Name` itself, `g_dbgtable` at 0x013BB768; the row now names the array at 0x013BB748 and the compiler adds +0x20, the offset of `Name`: the same address. The full symbol, with type and access, `?Behaviours@CAIStateGroup_OpinionReactionRoot@@0QBVCOpinionReactionBehaviour@@B`, is a symbol of its own in Ego_r.pdb, and it stands inside the names of the initializer (`??__E?Behaviours@...@@YAXXZ`) in FableWin.pdb and Ego_d.pdb (read in the raw PDB files). The landed row 0x01221D20 binds it at 0x013BB748. This is the case R-B2-1 of EXTRA_RULES.md: every other byte is equal, and the step 4 grade is RELOCATION_MATCH as at HEAD. The build tool has no such form, so the row is staged by handown.py. **Open:** the table line `?g_AutoTinyReverseLoopObjects_013bb768@@3PAUAutoTinyReverseLoopTarget@@A` (0x013BB768, row 0x0122A460) is left over: that row is a thin row of 0x01221D20 since its last landing and refers to `Behaviours`; no census file holds the old name. The kit does not touch the row or the line; account A holds the row.''']

ITEMS+=['''**Four rows that carry no new name (0x0090215C, 0x00902C83, 0x00902E99, 0x008FF271).** The first three are the `Alloc` files of MinionSitAtWork, EatAtTavern and EatAtHome, which nine rows of the kit include. Their functions stay byte for byte. In Fable.exe the deleting destructors of `CIntelligentPointer<CThing>` (0x004A9710) and `<const CThing>` (0x0048A4F0) are speed-mode code; these files are size-mode code and wrote the short form (Fable.exe pops the argument of operator delete with `add esp, 4` at both addresses). At HEAD two of the used copies in the kit's objects differ from their homes, in the built objects none. They now name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, and so do the files of 0x0090110E, 0x0090151A and 0x009015B9; the copies in all their objects equal the homes. 0x008FF271 has no edit: it includes the file of 0x0090215C.''']
ITEMS=list(ITEMS)+['''**0x008FD56A without an edit.** `~CAIStateGroup_MinionSitOnSeatBase` has no code of its own: its file includes the one of 0x008FF271, and that one includes 0x0090215C, which this kit changes. So the row is compiled and checked with the kit.''']
