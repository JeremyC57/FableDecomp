# C_CTCTAB_5: class tables of the spell components and other thing components

Account C kit (builder CB3), from the list of wrong class tables `research/sweep/GROUPS2.tsv` (group CTC; the constructors and deleting destructors of the classes whose other rows landed with C_CTCTAB_1, and the six rows that C_CTCUSE_1 was to have). 63 rows, 23 headers (16 of `engine/` changed, 7 new). No compiler flag changes. The sources come from the table tool (`lanes/TABLES_BRIEF.md`) and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 28fa606c0d, gated at a5a606fdc8.

**On top: rows that are not the plain pattern**

- **The homes 0x004DA939 and 0x004E1437 go from strong to pick-any** (`HOME_CHANGE.tsv`, both on the MAY list). 0x004DA939 is the constructor of `CTCActionUseBase`: Fable.exe expands it in 0x0072A630 and 0x0072E690, so its body has to stand in the class header. Ego_r.pdb and FableWin.pdb both take it from `tc_register.obj`, the object of the component factories and not of the class; all 19 calls in Fable.exe stand in that object, and the two places that expand it stand in others. It is a thin row of 0x0072A630 now. A switch of `engine/CTCActionUseBase.h` holds the body, compiled for size like the home.
- 0x004E1437 is `CTCKraken::~CTCKraken`. The class records in all three PDBs mark it as compiler-generated, and its only caller is the deleting destructor 0x004E141B. The file expands the implicit destructor in a small function in an anonymous namespace (`DestroyOne`, marked "scaffolding, not retail") so that the compiler writes it.
- **0x004E1856 is written the same way**: `CTCAISummon::~CTCAISummon`, pick-any before and after. It had local models of the class, its base and its members, and it wrote a class table of its own; it writes none now. The right one comes from the constructor 0x004DF2D4 (`VT_GONE.tsv`).
- **0x0074AB00 is `CTCCreatureGenerator::~CTCCreatureGenerator`** (written by hand in all three PDBs, so it stays strong). It was a free function with a made-up name. The counter that it lowers is the class's static member `RegionCreationCount`.
- **0x004D56F3 is `CTCHitOnCollision::Alloc`**, a static member in all three PDBs. It was a free function over a class of its own. The constructor 0x007C81B0 is private in the PDBs; a member may call it, so no friend is declared.
- **Constructor and destructor in one file.** 0x007E0B50 `CTCEffectOnDie`, 0x0071A670 `CTCMapwho`, 0x0072A630 `CTCActionUseBuyOrSteal`, 0x0072E690 `CTCActionUseBuyHouse`, 0x0079A6E0 `CTCSummonSpell` and 0x007A43A0 `CTCWillEnflame` hold both functions of their class; the destructors 0x007E0B90, 0x0071A790, 0x0072A680, 0x0072E6C0, 0x0079A620 and 0x007A4310 are thin rows of them. 0x007E2760 `CTCFineDialogue::~CTCFineDialogue` takes the constructor in as well, and 0x007E2730 is a thin row of it, like 0x007E2D70. The class stands in the new `engine/CTCFineDialogue.h` now. The test of 0x007E2760 runs the constructor and the destructor. Fable.exe has the destructor in line in the deleting destructor of these classes, and VC7.1 only does that when it sees the destructor's body in the file that stores the class table.
- **Four rows are here because of gate step 6b.** 0x0072A730, the deleting destructor of `CTCActionUseBuyOrSteal`, had local models and a copy of the base constructor 0x004DA939 that differs from the home; that home is pick-any now, so a link could have taken the copy. It is a thin row of 0x0072A630 now, whose file also stores its class table. 0x007E0B90 (above) would have been a second strong definition beside its constructor's file. 0x007C8560, the compiler-generated `CTCHitOnCollision::~CTCHitOnCollision`, wrote an empty body for the constructor 0x007C81B0, which gets that very name in this kit; it is a thin row of 0x007C81B0 now. 0x0071A730 `CTCMapwho::RemoveFromMapwho` and 0x0071A790 both defined the function at HEAD; the file of 0x0071A670 holds it now and both are thin rows of it. The test of 0x0071A730 defines the virtual functions that the class table in the object needs; its checks are the same.
- **0x0065B400 `CTCVillage::CTCVillage`**: the size setting starts just before the constructor and ends after it, so that the deleting destructor and the template copies in the object get the bytes they have in Fable.exe. The line that suppressed the red-black tree's destructor is gone; its copy equals the home now.
- **Three deleting destructors are thin rows of their class's DESTRUCTOR file, not of the constructor's**: 0x007CD810 (of 0x007CCA90), 0x00798310 (of 0x00794AC0) and 0x007CBD80 (of 0x007CA8E0). These files store the same class table and bring fewer template copies along than the constructor's. The parents are not in the kit and do not change.
- **0x004E15F0 is `CTCDPhysicalObstruction`'s deleting destructor**, a thin row of 0x004DF14B as C_CTCBASE_1 landed it.
- 0x007941D0 `CTCUnholyPower::CTCUnholyPower` sets the landed switch `FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS`: the two info structures have compiler-generated destructors in Fable.exe. 0x007CD390 `CTCMultiStrike::CTCMultiStrike`, 0x007A09B0 `CTCWillLightning::CTCWillLightning` and 0x007941D0 set the landed `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` ("scaffolding, not retail"), so that their copies of `CDefPointer<CDefClassBase>` have the bytes of 0x00485033 and 0x0048550C.
- **Six rows set a landed switch for one copy.** `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32` (0x0065B400, 0x0079A6E0), `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32` (0x007941D0, 0x007A09B0, 0x007C6760) and `FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33` (0x007CA830) in `engine/CIntelligentPointer.h` ("scaffolding, not retail"). With them the copies of the deleting destructor of `CIntelligentPointer<T>` have the 28 bytes of their homes 0x004D6931, 0x004D6915 and 0x0065D7BA; without them 30. The copies in 0x007941D0 and 0x007CA830 were wrong at HEAD, and the class tables in those objects use them.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) with functions of the base class, with placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class takes its virtual functions from a shared header, as the class record in FableWin.pdb has them (one PDB; order, access and names; the names stand in Ego_r.pdb too where it has the class). Declarations only.

- **Changed headers.** Each has new switches, off by default. With them off, every includer has the same text after the preprocessor (measured, section 2). In 13 headers the switch `FABLE_RETAIL_VT_<CLASS>` gives the class its whole list of virtual functions: `CTCAISummon.h`, `CTCBerserk.h`, `CTCCreatureModeManager.h`, `CTCEffectOnDie.h`, `CTCFireballSpell.h`, `CTCGhostSword.h`, `CTCHealLife.h`, `CTCHeroReceiveItems.h`, `CTCHitOnCollision.h`, `CTCMultiStrike.h`, `CTCSkeletalMorph.h`, `CTCSummonSpell.h` and `CTCWillLightning.h`. The others:

| Header | New switch |
|---|---|
| `engine/CTCActionUseBase.h` | `FABLE_RETAIL_CTCACTIONUSEBASE_INLINE_CTOR`: the constructor with its body, and the destructor of the def pointer, compiled for size ("scaffolding, not retail") |
| `engine/CTCMapwho.h` | `FABLE_RETAIL_CTCMAPWHO_NODE_CTOR`: the constructor of `CMapwhoNode`, which Fable.exe expands four times in 0x0071A670 |
| `engine/CTCKraken.h` | `FABLE_RETAIL_CTCKRAKEN_IMPLICIT_DTOR`: the destructor is not declared, as the PDBs mark it compiler-generated |
| `engine/CTCHitOnCollision.h` | also `FABLE_RETAIL_CTCHITONCOLLISION_ALLOC`: the static member `Alloc` |
| `engine/CTCCreatureModeManager.h` | also `FABLE_RETAIL_CTCCREATUREMODEMANAGER_IDLEMODES_VECTOR`: `AvailableIdleModes` with its PDB type |

- **New headers.** `CSpecialAbilitiesGhostSwordDef.h`, `CSpecialAbilitiesSummonSpellDef.h`, `CTCActionUseBuyHouse.h`, `CTCActionUseBuyOrSteal.h`, `CTCFineDialogue.h`, `CTCHeroCentreDoorMarker.h` and `CTCWillEnflame.h`. Base class and virtual functions are those of FableWin.pdb's class record, the members those of Ego_r.pdb. The two definition classes stood only as raw dumps in `engine/_quarantine`.

**Deleting destructors.** 18 homes in slot 0 had made-up names (`..._ScalarDeletingDestructor`). They are thin rows of the file that stores the table of their class, where the compiler writes the function itself. They are pick-any by nature. They are 0x004D95CF 0x004DBF76 0x004E141B 0x004E15F0 0x004E183A 0x0056E410 0x007442B0 0x0074DD90 0x0077FED0 0x00782700 0x0078DB00 0x00798310 0x007A4090 0x007B62E0 0x007C53D0 0x007C66B0 0x007C95C0 0x007CBD80. The ones of `CTCHitOnCollision` (0x007C8540), `CTCTurncoatSpell` (0x007C77D0) and `CTCActionUseBuyOrSteal` (0x0072A730) had their real names already.

**One row keeps a class of its own.** 0x0065B400 `CTCVillage` takes its base class from the shared header and declares the virtual functions as FableWin.pdb has them; the table is right except for slot 0 (section 4). `engine/CTCVillage.h` does not fit yet: it types some members as `std::list<CIntelligentPointer<CThing> >`, whose base constructor 0x004B8920 still has a made-up name that seven callers use. That is the kit C_CTCLIST_1. 0x0056AC10 keeps local structures for two members of `CTCBoastUI`, and 0x007941D0 for two other components; both use the shared class for the table.

**Tables before and after.** "wrong" = the slot names a function that stands at another address. "unnamed" = the name in the slot belongs to no landed row.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01238C6C `CIntelligentPointer<class CThing>` | 1 | 1 slot, 1 unnamed | right | 31 rows |
| 0x0123E28C `CTCObstacle` | 28 | 1 slot, 1 unnamed | right | 0x004D63FB 0x004D95CF |
| 0x0123E7D8 `CIntelligentPointer<class CThingCreatureBase>` | 1 | 1 slot, 1 unnamed | right | 0x007941D0 0x007A09B0 0x007A4090 0x007C6760 0x007C77D0 |
| 0x0123E7E0 `CIntelligentPointer<class CThingAICreature>` | 1 | 1 slot, 1 unnamed | right | 0x0065B400 0x0079A620 0x0079A6E0 |
| 0x0123F09C `CTCActionUseBase` | 32 | 1 slot, 1 unnamed | right | 0x004DA939 0x004DBF76 0x0072A630 0x0072A680 0x0072A730 0x0072E690 0x0072E6C0 |
| 0x01241B94 `CTCKraken` | 28 | not written | right | 0x004E141B |
| 0x01241C0C `CTCDPhysicalObstruction` | 30 | not written | right | 0x004E15F0 |
| 0x01241C8C `CTCAISummon` | 28 | 1 slot, 1 unnamed | right | 0x004E183A 0x004E1856 |
| 0x0124DCFC `CTCBoastUI` | 28 | 1 slot, 1 unnamed | right | 0x0056AC10 0x0056E410 |
| 0x0125A9AC `CTCVillage` | 28 | 29 slots, 10 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x0065B400 |
| 0x01265A3C `CTCMapwho` | 28 | 28 slots, 3 wrong | right | 0x0071A670 0x0071A730 0x0071A790 |
| 0x0126679C `CTCActionUseBuyOrSteal` | 32 | 2 slots, 1 wrong, 1 unnamed | right | 0x004DA939 0x004DBF76 0x0072A630 0x0072A680 0x0072A730 |
| 0x01266A7C `CTCActionUseBuyHouse` | 32 | 28 slots, 5 wrong | right | 0x0072E690 0x0072E6C0 |
| 0x01268854 `CTCCreatureModeManager` | 28 | 28 slots, 6 wrong, 1 unnamed | right | 0x0073AF00 0x007442B0 |
| 0x01268C24 `CTCCreatureGenerator` | 28 | not written | right | 0x0074AB00 0x0074DD90 |
| 0x0126A81C `CTCOpinionSource` | 28 | 1 slot | right | 0x00771A70 |
| 0x0126B044 `CTCHeroCentreDoorMarker` | 28 | 1 slot, 1 unnamed | right | 0x0077F5C0 0x0077FED0 |
| 0x0126B24C `CTCBoastingPosition` | 28 | 2 slots, 2 unnamed | right | 0x00781DF0 0x00782700 |
| 0x0126B6F4 `CTCSkeletalMorph` | 28 | 28 slots, 4 wrong | right | 0x007865E0 |
| 0x0126BB94 `CTCBerserk` | 28 | 28 slots, 6 wrong, 1 unnamed | right | 0x0078C210 0x0078DB00 |
| 0x0126BFDC `CTCUnholyPower` | 28 | 28 slots, 7 wrong, 1 unnamed | right | 0x007941D0 0x00798310 |
| 0x0126C2B4 `CTCSummonSpell` | 28 | 1 slot, 1 unnamed | right | 0x0079A620 0x0079A6E0 |
| 0x0126C724 `CTCWillLightning` | 28 | 28 slots, 6 wrong, 1 unnamed | right | 0x007A09B0 0x007A4090 |
| 0x0126C824 `CTCWillEnflame` | 28 | 28 slots, 6 wrong | right | 0x007A4310 0x007A43A0 |
| 0x0126D95C `CTCWaterWader` | 28 | 1 slot, 1 unnamed | right | 0x007B5BA0 0x007B62E0 |
| 0x0126E36C `CTCHealLife` | 28 | 1 slot, 1 unnamed | right | 0x007C4BD0 0x007C53D0 |
| 0x0126E494 `CTCGhostSword` | 28 | 1 slot, 1 unnamed | right | 0x007C5560 0x007C66B0 |
| 0x0126E5C4 `CTCTurncoatSpell` | 28 | 28 slots, 6 wrong | right | 0x007C6760 0x007C77D0 |
| 0x0126E7A4 `CTCHitOnCollision` | 28 | 1 slot, 1 unnamed | right | 0x007C81B0 0x007C8540 0x007C8560 |
| 0x0126E964 `CTCFireballSpell` | 28 | 1 slot, 1 unnamed | right | 0x007C87F0 0x007C95C0 |
| 0x0126EBFC `CTCHeroReceiveItems` | 28 | 1 slot, 1 unnamed | right | 0x007CA830 0x007CBD80 |
| 0x0126EE0C `CTCMultiStrike` | 28 | 28 slots, 6 wrong | right | 0x007CD390 0x007CD810 |
| 0x0126FEB4 `CTCEffectOnDie` | 28 | 28 slots, 5 wrong | right | 0x007E0B50 0x007E0B90 |
| 0x01270274 `CTCFineDialogue` | 28 | 1 slot, 1 unnamed | right | 0x007E2730 0x007E2760 |

2 more tables have every slot right, as at HEAD.

**Effect, measured on the objects before and after** (every section except debug data)

- The rows' own functions: no byte differs. Every row has a changed section elsewhere in its object, in most of them the class table.
- The deleting destructors in the constructors' objects have the destructor in line now where Fable.exe has it (`CTCMapwho`, `CTCCreatureModeManager`, `CTCSkeletalMorph`, `CTCWillEnflame`, `CTCEffectOnDie`, and the two `CTCActionUseBuy...` classes), and those of `CTCVillage` and of `CIntelligentPointer<CThingAICreature>` in 0x0065B400 have the bytes of Fable.exe.
- The free functions with made-up names (`..._ScalarDeletingDestructor`, `Create_...`, `Make_004e1856`, `CTCCreatureGenerator_Destroy`, `CTCHitOnCollision_Alloc`) and the local pointer and vector models leave the objects.
- The objects get copies of inline functions of the shared headers (`CIntelligentPointer<CThing>`, `CThing::HasTC`, `CDefPointer<const CActionUseDef>` and their parts), because the classes stand on them now. All copies were compared with their homes (section 2).

**Tests.** Two tests change. 0x007E2760: the row's file holds the constructor too, so the test runs both functions and also checks the size of the class, the two flags and the thing that goes to `CTCBase`. 0x0071A730: the object stores the class table, which refers to every virtual function, so the test supplies them; what it checks is the same.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: 60 OK, 3 BETTER. BETTER are 0x004E1856 (writes no table any more), and 0x007A09B0 and 0x007C6760, whose pointer tables carry the names that Fable.exe's type descriptors give instead of local ones (`VT_GONE.tsv`).
- Copies, used or not, against their homes (`uc_count.py --all`): the kit brings no new difference; 3 copies differ, all of them unused and all at HEAD too (last section).
- Includers with the switches off: every landed row that reaches one of the 16 changed headers was preprocessed with HEAD's headers and with the kit's: 1,243 rows, and the text differs in none.
- Checks before the gate, with the kit applied at 2e488a0071: pre-check PASS; step 4: 67 of 67 rows; step 4c: 648 references, 0 BAD, 9 stand-in names as at HEAD; step 4d: 63 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 63 rows, 0 not PASS.

## 3. Counts by list entry

- `GROUPS2.tsv`: 28 tables closed: every row that the list names for them has landed or is in this kit. 28 of the 34 table lines above are these (`CTCVillage` with the name of slot 0 still open).
- Tracker: 37 predicted moves to `agree_pdb` (`EXPECTED_MOVES.tsv`), and 0x007C7720 to `split_fixable` (section 4).

## 4. Not checked, and left out

- **Rows outside the kit that hold one of its tables:** 24 rows, all landed with C_CTCTAB_1 with the table right. No row that the list names holds a wrong copy any more.
- 0x007E2D70 joined the kit because its file includes the file of 0x007E2760, which the kit changes. Its own text does not change.
- 0x007C7720 is `CDefinitionManager::GetDef<CSpecialAbilitiesTurncoatSpellDef>`: its caller 0x007C6760 uses that name now, and the landed row still has a made-up one. The tracker lists it as fixable (`EXPECTED_MOVES.tsv`); it is a row for a later name kit.
- 0x0066126B, the deleting destructor of `CTCVillage`, is not in the kit: as a thin row of 0x0065B400 it would bring a new unused copy that differs from its home. Slot 0 of the table in 0x0065B400 keeps the landed made-up name.
- 0x004E74F8 `CTCCarrying::~CTCCarrying` and its deleting destructor 0x004E74DC are not in the kit; neither object holds a wrong class table. On the shared class the object brings unused copies of the pair map's functions, and two tries did not get all of them right. With the size setting to the end of the file the destructor of the vector has 30 bytes and that of `CVectorMap` is a 5-byte jump, where Fable.exe 0x004E34EC has 35. With `#pragma optimize("", on)` as the last line the vector's is right, the map's still is a jump, and the deleting destructor of the pair (0x004DA6A9) gets 33 instead of 31 bytes. The two switches that the file of 0x004E34EC sets itself were not tried.
- 0x004B8920, the base constructor of `std::list<CIntelligentPointer<CThing> >`, keeps its made-up name; it and its seven callers are a kit of their own.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)
None left. The tool compares with the names at HEAD and prints 1 lines; in all of them the called function gets exactly this name in this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 3.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ` | 0x004AC8A0 | 1: 0x0065B400 | none |
| `?ReleaseData@?$CCountedPointer@VC3DSkeletalMorph@@@@QAEXXZ` | 0x005BA0F8 | 1: 0x007865E0 | none |
| `??$PeekTC@$$CBVCTCCarrying@@@CThing@@QBE_NPAPBVCTCCarrying@@@Z` | 0x0059422B | 1: 0x007CD390 | none |

## Landing
- Queue subject: `land: class tables of the spell components and other thing components (C_CTCTAB_5)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and the destructors that the tables lead to get their real names. No function changes a byte; every table was read against Fable.exe.`
