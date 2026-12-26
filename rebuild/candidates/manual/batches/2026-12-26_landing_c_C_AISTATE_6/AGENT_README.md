# C_AISTATE_6: 8 AI state groups get their PDB classes in shared headers, and their class tables come from the Alloc files, 53 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

53 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 8 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_6.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009005D0 | `void * CAIStateGroup_NymphFloatAround_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_NymphFloatAround::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009005EC | `CAggregate_009005ec::~CAggregate_009005ec(void)` | `CAIStateGroup_NymphFloatAround::~CAIStateGroup_NymphFloatAround(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x0091C3D0 |

**Not a plain rename.** The classes had no shared header. Each row wrote its own small local model, so the class table in the object had fewer slots than in Fable.exe. A call through a missing slot would read the bytes behind the table. The kit has 53 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 0x0090059C 0x009005D0 0x009005EC 0x00902686 0x0091C130 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 0x0090059C 0x009005D0 0x009005EC 0x00902686 0x0091C3D0 |
| 0x01289578 | `CAIStateGroup_FireflyWander` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FD804 0x008FF80E 0x008FF832 |
| 0x012895CC | `CAIStateGroup_SmallBirdWander` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FD829 0x008FF84E 0x008FF872 |
| 0x0128961C | `CAIStateGroup_BirdFlyToFood` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FD84E 0x008FF88E 0x008FF8B2 |
| 0x01289AEC | `CAIStateGroup_CleanWork` | 15 | 1, 15 | 0, 1 | 15 | 0 | 0x008FDB7D 0x008FFF34 0x008FFF58 |
| 0x0128A5D8 | `CAIStateGroup_CreatureGoUnderground` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE30C 0x00900FFA 0x0090101E |
| 0x0128A634 | `CAIStateGroup_CreatureIdleUnderground` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE331 0x0090103A 0x0090105E |
| 0x0128B918 | `CAIStateGroup_ButterflyWander` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FF7E0 0x008FF7F2 0x00902318 |
| 0x0128C134 | `CAIStateGroup_NymphFloatAround` | 14 | 1 | 1 | 14 | 0 | 0x0090059C 0x009005D0 0x009005EC 0x00902686 |

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x009005D0 | `?CAIStateGroup_NymphFloatAround_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_NymphFloatAround@@UAEPAXI@Z` |
| 0x009005EC | `??1CAggregate_009005ec@@QAE@XZ` | `??1CAIStateGroup_NymphFloatAround@@UAE@XZ` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x009005D0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD7D9 | CAIStateGroup_ButterflyWander CCharString | none |
| 0x008FD7F1 | CAIStateGroup_FireflyWander CCharString | none |
| 0x008FD804 | CAIStateGroup_FireflyWander CAIStateGroup_FlyingThingBase | none |
| 0x008FD816 | CAIStateGroup_SmallBirdWander CCharString | none |
| 0x008FD829 | CAIStateGroup_FlyingThingBase CAIStateGroup_SmallBirdWander | none |
| 0x008FD83B | CAIStateGroup_BirdFlyToFood CCharString | none |
| 0x008FD84E | CAIStateGroup_BirdFlyToFood CAIStateGroup_FlyingThingBase | none |
| 0x008FD860 | CAIStateGroup_BirdFlyToFood | none |
| 0x008FDB6A | CAIStateGroup_CleanWork CCharString | none |
| 0x008FDB7D | CAIStateGroup_Clean CAIStateGroup_CleanWork | none |
| 0x008FDE78 | CAIStateGroup_NymphFloatAround CCharString | none |
| 0x008FE2F9 | CAIStateGroup_CreatureGoUnderground CCharString | none |
| 0x008FE30C | CAIStateGroupBase CAIStateGroup_CreatureGoUnderground | none |
| 0x008FE31E | CAIStateGroup_CreatureIdleUnderground CCharString | none |
| 0x008FE331 | CAIStateGroupBase CAIStateGroup_CreatureIdleUnderground | none |
| 0x008FF7E0 | CAIStateGroup_ButterflyWander CAIStateGroup_FlyingThingBase | none |
| 0x008FF80E | CAIStateGroup_FireflyWander | none |
| 0x008FF84E | CAIStateGroup_SmallBirdWander | none |
| 0x008FF88E | CAIStateGroup_BirdFlyToFood | none |
| 0x008FFF34 | CAIStateGroup_CleanWork | none |
| 0x0090059C | CAIStateGroupBase CAIStateGroup_NymphFloatAround | none |
| 0x009005EC | CAIStateGroupBase CAggregate_009005ec | none |
| 0x00900FFA | CAIStateGroup_CreatureGoUnderground | none |
| 0x0090103A | CAIStateGroup_CreatureIdleUnderground | none |
| 0x00902318 | CAIStateGroup_ButterflyWander | none |
| 0x00902686 | CAIStateGroup_NymphFloatAround | none |
| 0x00911F20 | CAIStateGroupBase CAIStateGroup_FireflyWander CAIStateGroup_FlyingThingBase CThingAICreature CThingPhysical | none |
| 0x00911F80 | C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_FireflyWander CAIStateGroup_FlyingThingBase CPlayer CTCLight CThing CThingAICreature CThingPlayerCreature CWorld | none |
| 0x00913EB0 | CAIBrain CAIStateGroupBase CAIStateGroup_FlyingThingBase CAIStateGroup_SmallBirdWander CThingAICreature | none |
| 0x00913F00 | CAIStateGroupBase CAIStateGroup_BirdFlyToFood CAIStateGroup_FlyingThingBase CWorld | none |
| 0x00913F30 | CAIStateGroup_BirdFlyToFood | none |
| 0x009174F0 | CAIStateGroupBase CAIStateGroup_CleanWork CWorld | none |
| 0x00917DB0 | CAIBrain CAIStateGroupBase CAIStateGroup_CleanWork CBaseIntelligentPointer CIntelligentPointer CTCShopKeeper CThingAICreature | CTCShop |
| 0x0091C0D0 | CAIStateGroup_NymphFloatAround | none |
| 0x0091C130 | CAIBrain CAIStateGroupBase CAIStateGroup_NymphFloatAround CBrainOutput CCountBlock CCountedPointer CTCNymph CThingKill | none |
| 0x0091C3D0 | C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_NymphFloatAround CCombatActionBase CCreatureActionBase CCreatureAction_NymphTeleportIntoLimbo CIntelligentPointerCreature CRightHandedSet CTCNymph CTCPhysicsBase CThingCreatureBase CWorld | none |
| 0x00920710 | CAIStateGroup_CreatureGoUnderground | none |
| 0x00920730 | CAIStateGroup_CreatureGoUnderground | none |
| 0x00920770 | CAIStateGroupBase CAIStateGroup_CreatureIdleUnderground | none |
| 0x009208E0 | CAIStateGroup_CreatureIdleUnderground | none |
| 0x00920960 | CAIStateGroup_CreatureIdleUnderground | none |
| 0x00920990 | CAIBrain CAIStateGroupBase CAIStateGroup_CreatureIdleUnderground CAIStateGroup_CreatureSeekEnemyUnderground CThingCreature | none |
| 0x00920DC0 | CAIStateGroup_CreatureIdleUnderground | CAIStateGroup_CreatureSeekEnemyUnderground |
| 0x0093CFE0 | CAIStateGroupBase CAIStateGroup_ButterflyWander CAIStateGroup_EnemyCreatureBase CAIStateGroup_FlyingThingBase CAIStateGroup_HoverAttack CAIStateGroup_HoverMovementBase CBaseIntelligentPointer CCharString CIntelligentPointer CThingAICreature CThingCreatureBase CThingPhysical | none |
| 0x0093D030 | CAIBrain CAIStateGroupBase CAIStateGroup_ButterflyWander CAIStateGroup_FlyingThingBase CCharString CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair | none |

**New headers** (one class each):

- engine/CAIStateGroup_BirdFlyToFood.h
- engine/CAIStateGroup_ButterflyWander.h
- engine/CAIStateGroup_CleanWork.h
- engine/CAIStateGroup_CreatureGoUnderground.h
- engine/CAIStateGroup_CreatureIdleUnderground.h
- engine/CAIStateGroup_FireflyWander.h
- engine/CAIStateGroup_NymphFloatAround.h
- engine/CAIStateGroup_SmallBirdWander.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_CreatureSeekEnemyUnderground.h | FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IDLE_BASE | the base class `CAIStateGroup_CreatureIdleUnderground`, as in the RTTI of Fable.exe and in both PDBs | 0x00920990 |
| engine/CTCNymph.h | FABLE_RETAIL_CTCNYMPH_FLOATAROUND | public members of `CTCNymph` that 0x0091C3D0 calls or expands | 0x0091C3D0 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_PEEKINITIALPOS | `PeekInitialPos`, expanded in 0x00911F80 | 0x00911F80 |

**8 new headers, one per class.** engine/CAIStateGroup_BirdFlyToFood.h, engine/CAIStateGroup_ButterflyWander.h, engine/CAIStateGroup_CleanWork.h, engine/CAIStateGroup_CreatureGoUnderground.h, engine/CAIStateGroup_CreatureIdleUnderground.h, engine/CAIStateGroup_FireflyWander.h, engine/CAIStateGroup_NymphFloatAround.h, engine/CAIStateGroup_SmallBirdWander.h. Base class, own virtual functions with slot and access, members and names come from Ego_r.pdb; the slots were read from the class tables in Fable.exe by script. The offsets are those of Ego_r.pdb and of Fable.exe; FableWin.pdb has every member 4 bytes later. A static assertion holds the size. Functions that no row and no table needs are left out.

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** Both PDBs mark the default constructor and the destructor of these classes as compiler-generated, and each class has an `Alloc` factory. So the headers declare neither, the `Alloc` row relies on the implicit constructor, and the constructor's own row is a thin row of it. The flags were read from the class records of both PDBs.

| Class | Constructor | Ego_r.pdb | FableWin.pdb | `Alloc` row that writes it | Class table | Slot 0 |
|---|---|---|---|---|---|---|
| `CAIStateGroup_FireflyWander` | 0x008FD804 | compiler-generated | compiler-generated | 0x008FF80E | 0x01289578 | 0x008FF832 |
| `CAIStateGroup_SmallBirdWander` | 0x008FD829 | compiler-generated | compiler-generated | 0x008FF84E | 0x012895CC | 0x008FF872 |
| `CAIStateGroup_BirdFlyToFood` | 0x008FD84E | compiler-generated | compiler-generated | 0x008FF88E | 0x0128961C | 0x008FF8B2 |
| `CAIStateGroup_CleanWork` | 0x008FDB7D | compiler-generated | compiler-generated | 0x008FFF34 | 0x01289AEC | 0x008FFF58 |
| `CAIStateGroup_CreatureGoUnderground` | 0x008FE30C | compiler-generated | compiler-generated | 0x00900FFA | 0x0128A5D8 | 0x0090101E |
| `CAIStateGroup_CreatureIdleUnderground` | 0x008FE331 | compiler-generated | compiler-generated | 0x0090103A | 0x0128A634 | 0x0090105E |
| `CAIStateGroup_ButterflyWander` | 0x008FF7E0 | compiler-generated | compiler-generated | 0x00902318 | 0x0128B918 | 0x008FF7F2 |
| `CAIStateGroup_NymphFloatAround` | 0x0090059C | compiler-generated | compiler-generated | 0x00902686 | 0x0128C134 | 0x009005D0 |

**1 deleting destructor gets the name.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; the class comes from the RTTI of the table.

**35 rows leave their local classes.** They include the shared headers of the state group, the brain, the creature and the components they read; their own functions keep their bytes.

**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>` and `<const CThing>` are speed-mode code; the `Alloc` files are size-mode code. 0x00902686 names the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in its object equals the home.

**Two functions of `CAIStateGroup_CreatureSeekEnemyUnderground`.** 0x00920990 and 0x00920DC0 use the shared header of this class. Its base there is `CAIStateGroupBase`; the RTTI of the table 0x0128C90C and both PDBs give `CAIStateGroup_CreatureIdleUnderground`. A switch gives the right base.

**Section alignment.** 9 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. Multiples of 16 among them: 0x008FF7E0.

**0x00920960 is a thin row of 0x00920DC0.** Both functions of `CAIStateGroup_CreatureIdleUnderground` stand in ai_state_group_creature_idle_underground.obj in the PDBs. The new file of 0x00920DC0 writes 0x00920960 `OnReplace` byte for byte (48 bytes), so a second source of the same function would give two strong definitions. It stays strong; its selection does not change.

**0x009005EC is `~CAIStateGroup_NymphFloatAround`.** The deleting destructor 0x009005D0 calls it, and nothing else in Fable.exe does. The row was the destructor of a made-up class `CAggregate_009005ec`. Both PDBs mark it as compiler-generated, so the class declares none; the object of the `Alloc` file 0x00902686 writes the function (27 bytes, equal), and the row is a thin row of that file.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Notes on the local model of a row went together with the model.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FD804, 0x008FD829, 0x008FD84E, 0x008FDB7D, 0x008FE30C, 0x008FE331, 0x008FF7E0, 0x0090059C, 0x0091C3D0.
- Slot names against the homes: all 364 slots of the 11 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00913F30: `??$GetPBestThing@VCThingFilter_None@@VCThingCompare_Nearest@@VCThingDeadCreature@@@CThingSearchTools@@QBE_NABVCThingFilter_None@@ABVCThingCo` (home 0x009142B0, 102 bytes)
  - 0x00913F30: `??$GetPBestThing@VCThingFilter_HasScriptName@@VCThingCompare_Nearest@@VCThingMarker@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@` (home 0x00914330, 122 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?IsIncludedInThingScans@CThing@@QBE_NXZ` (home 0x0048BC40) in 0x00913F30
  - `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` (home 0x005CC447) in 0x009208E0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0123E7D8: 39 rows.
- The base classes without an `Alloc` factory and the constructors that the PDBs mark as written follow in a later kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 53.
- Behaviour tests (`logs/kit_tests.log`): 53 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 53 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_6: 239 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_6: 53 rows read, 26 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 53 row objects, 0 clashes; 36 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 3.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_6 renamed homes 29 call sites 11 groups to look at 0
- Local classes (`local_models.py`): 53 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 269 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 10 homes, 0x008FD804, 0x008FD829, 0x008FD84E, 0x008FDB7D, 0x008FE30C, 0x008FE331, 0x008FF7E0, 0x0090059C, 0x009005D0, 0x009005EC, go from strong to pick-any: 1 deleting destructor, 9 with the reason in HOME_CHANGE.tsv (0x008FD804, 0x008FD829, 0x008FD84E, 0x008FDB7D, 0x008FE30C, 0x008FE331, 0x008FF7E0, 0x0090059C, 0x009005EC).

## Landing

- Queue subject: land: 8 AI state groups get their PDB classes in shared headers, and their class tables come from the Alloc files, 53 rows
- Body: Each of these AI state groups now has one shared header with its base class, its own virtual functions and its members as in Ego_r.pdb. Every row of the class uses it. The object of the Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor; the rows of these functions include that file.
