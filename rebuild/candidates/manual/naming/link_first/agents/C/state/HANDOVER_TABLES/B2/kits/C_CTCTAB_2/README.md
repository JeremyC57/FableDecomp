# C_CTCTAB_2: class tables of 23 thing components (door, shop, hero stats, targeting base and others)

Account C kit (second builder machine), from the list of wrong class tables (group CTC, order 1). 59 rows, 17 headers of `engine/` (16 changed, 1 new). No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 1e7dee9a42, gated at 21ec5e1a90.

**On top: what needs reading**

- **Six homes get STLport names that are in no PDB** (descriptive lines, basis one-source:caller-binding): the constructors and destructors of `std::_List_base` for four lists. The element type comes from the member that the caller builds or destroys (Ego_r.pdb):

| Home | Name | Member |
|---|---|---|
| 0x004DB674, 0x004DB68F | `_List_base<CAnimInit>`, `~_List_base<CAnimInit>` | `CTCAnimatingObject::QueuedAnims` |
| 0x004DB60E, 0x004E1BBB | the same two of `CCountedPointer<NEntityEvents::CEventBase>` | `CTCEntityEvents::Events` |
| 0x00780000 | `~_List_base<CTCHeroGuide::CQuestReward>` | `CTCHeroGuide::QuestRewards` |
| 0x0070A7F0 | `~_List_base<CTCTextureDecal::CEntry>` | `CTCTextureDecal::Decals` |

  That they belong to the base and not to `list` itself shows in Fable.exe: each has one more caller, which is `list`'s own function. These six functions have no row:

| Function without a row | What it is | What it does |
|---|---|---|
| 0x004DD050 | constructor of `list<CAnimInit>` | calls 0x004DB674 and passes the allocator on |
| 0x004DD062 | destructor of `list<CAnimInit>` | jumps to 0x004DB68F |
| 0x004E34D5 | constructor of `list<CCountedPointer<NEntityEvents::CEventBase> >` | calls 0x004DB60E and passes the allocator on |
| 0x004E34E7 | destructor of the same list | jumps to 0x004E1BBB |
| 0x00780060 | destructor of `list<CTCHeroGuide::CQuestReward>` | jumps to 0x00780000 |
| 0x0070A930 | destructor of `list<CTCTextureDecal::CEntry>` | jumps to 0x0070A7F0 |

- **Three rows bind a real STLport name whose home still has a stand-in** (`OPEN_CALLERS.tsv`): 0x004DB68F calls 0x004DA3E7 (`clear`), 0x004E1BBB calls 0x004DFB5E (`clear`), 0x004DF9A0 calls 0x004DD4B1 (the tree's constructor). At HEAD they bind other names that these homes do not have either, so no call gets worse.
- **0x00684420 loses its differing copy of `??0COpinionSet@@QAE@XZ`** (home 0x004538EB). The class has its real member now, `CArray<float> OpinionValues` (Ego_r.pdb), and STLport's bodies of the `vector<float>` functions that its constructor calls stand in front of it as inline explicit specializations, compiled for size like their homes. The three copies equal their homes: `COpinionSet()` 33 bytes, `vector<float>(n, value, allocator)` 40 (0x004516E7), `_Vector_base<float>(n, allocator)` 52 (0x00450E3A). `allocator<float>::allocate` and `uninitialized_fill_n` are forced inline, as they stand in place in the homes. The row's own function keeps its bytes. The thin row 0x006866D0 includes this file, so it has no differing copy either.
- **0x007783D0 is left out**: the deleting destructor of `CTCShop`. As a thin row of 0x007744A0 it would have a new strong copy of `CDefinitionManager::GetDef<CThingBaseDef>` (home 0x0042AF3C, pick-any). 0x007744A0 has that copy at HEAD and keeps it. Tried there: (1) inline, so that the copy is pick-any: 19 landed rows have a strong or a different copy (step 6b, 19 clashes); (2) declared only: the row's own function changes, because VC7.1 has to see the body to know that the call keeps no pointer to the local handle; the same with the index read first and with the three Release forms of `engine/CDefPointer.h`. The row can follow when the copies of `GetDef<CThingBaseDef>` have one form. **Open work:** slot 0 of the class table 0x0126A94C keeps a home with a made-up name. The table in the row's object names `??_G`, as Fable.exe's does.
- **Eight calls use a name that is not that of the home.** Five are as at HEAD, 0x0057CDB5 and 0x007F98E0; the first three had another such name at HEAD: 0x004DB68F, 0x004DF9A0 and 0x004E1BBB (above), 0x0057CDB5 (`CLongVector::resize` 0x004428F0, four calls) and 0x007F98E0 (`GetSubDef` 0x007EA960).
- **One used copy differs, as at HEAD** (open work): 0x007F98E0 has a stand-in body of `GetSubDef` (25 bytes, home 0x007EA960 182) in its file, and its own function calls it. Fable.exe calls `GetSubDef<CTargetingDef>` there, as 0x007F59C0 does. Tried: (1) the real name, declared only: the call gets it, but the row's own function changes (12 bytes of locals in place of 8, other stack offsets), because VC7.1 has to see the body to know that the call keeps no pointer to the local; (2) the shared header's body in view: the draft did not compile (order of the headers), so this form is not tested. The row stays as it is; the kit changes only the name of the base's function in it. No other used copy of the 59 objects differs (`stagecheck.sh`, all rows: 81 used copies equal, 89 unused equal, this one different, new 0).
- **32 rows change their COMDAT selection from strong to pick-any**: 22 deleting destructors, the six `_List_base` functions, `map<void*, float>::map` and `~vector<CEngineTextureDecal>` among them. All are `??_G` or members of class templates (EXTRA_RULES, 2026-12-23), so there is no HOME_CHANGE line.
- **Destructors that are only declared.** Both PDBs mark the destructors of all these classes as compiler-generated. In `CTCHeroStats`, `CTCCreatureOpinionOfHero`, `CTCScriptedControl`, `CTCShop`, `CTCOverheadDisplay` and `CTCTargetingBase` the deleting destructor of Fable.exe calls the destructor, whose home is a file of its own. The class declares it there, so the object gets no second copy.

## 1. What changes, and why

**Problem.** The objects of the 23 constructors wrote class tables (`??_7`) that named functions of the base class, had placeholder names in slot 0, or were too short. VC7.1 marks the table as pick-any: a link may take it, and every object of the class would then run the wrong functions.

**Change.** Each class takes its virtual functions from the class record in FableWin.pdb (order, access, names; Ego_r.pdb has the same). Declarations only. In every changed header the new text stands behind a switch that is off by default.

- **New header** `CTCStealableItemLocation.h`: base class and virtual functions from FableWin.pdb, members from Ego_r.pdb.
- **Changed headers:** `CDoorDef` (its members with their names; no layout change), `CTCAnimatingObject`, `CTCBetting`, `CTCCarryable`, `CTCCreatureFlyOnSpline`, `CTCDeadShotInThingTracker`, `CTCDoor`, `CTCEntityEvents`, `CTCFollowed`, `CTCHaste`, `CTCJackShield`, `CTCOverheadDisplay`, `CTCRegionFollower`, `CTCSmokeGenerator`, `CTCTextureDecal`, `CTCTrespasser`. The line numbers of their size checks are unchanged.
- **Classes that stay in the row:** `CTCHeroStats`, `CTCCreatureOpinionOfHero`, `CTCScriptedControl`, `CTCPerceiveThing`, `CTCShop` and `CTCHeroGuide`. They stood there at HEAD; each has the shared `CTCBase` and every virtual function now. `local_models.py` lists three new nested types for review: `CTCShop::GoodsPlace` in 0x007744A0 (the member's type, 36 bytes as in `engine/CTCShop.h`; the class itself stays in the row, as at HEAD), and `CTCHeroGuide::CQuestReward` with its outer class in 0x00780000 (the element type of the list, 12 bytes, Ego_r.pdb; no shared header has it).
- **22 deleting destructors** become thin rows of the constructor's file, under the compiler's own name `??_G` (all but 0x007783D0): each stands in slot 0 of its class's table and nowhere else in Fable.exe.
- **Homes with the name that the table or the call needs:** 0x007306C0 `CTCDoor::OnInitialActivate`, 0x007311F0 `CTCDoor::FrameUpdate`, 0x007F59C0 `CTCTargetingBase::OnInitialActivate` (was `CTCTargetingAI`; both PDBs), 0x007099E0 `~vector<CEngineTextureDecal>` and 0x004DF9A0 `map<void*, float>::map` (FableWin.pdb), and the six above.
- **Callers that follow:** 0x007F98E0 and 0x008026A0 (the base's `OnInitialActivate`; 0x008026A0 takes the base class from `engine/CTCTargetingBase.h` in place of its own model), 0x00709B10 (its member at +0x9C is `TextureDecals`, `vector<CEngineTextureDecal>`, in Ego_r.pdb; it was called a theme channel vector. Its member at +0xA8 is `HiddenMaterialNames`, `set<CCharString>`, there; it is STLport's set now in place of a stand-in, so the call of 0x004ABA70 has the landed name of `_M_erase`).

**Class tables** (slots, and slots that name the right home, in the row's object)

| Table | Class | Row | Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0123B35C | `CTCCarryable` | 0x004D3D0E | 28 | 28, 23 right | 28, 28 right |
| 0x0123C65C | `CTCStealableItemLocation` | 0x004D4F94 | 28 | 28, 23 right | 28, 28 right |
| 0x012417E4 | `CTCAnimatingObject` | 0x004DE839 | 28 | 28, 21 right | 28, 28 right |
| 0x012423CC | `CTCHaste` | 0x004E0C61 | 28 | 28, 23 right | 28, 28 right |
| 0x01242FDC | `CTCEntityEvents` | 0x004E3CD7 | 28 | 28, 23 right | 28, 28 right |
| 0x0124F70C | `CTCHeroStats` | 0x0057CDB5 | 28 | 28, 19 right | 28, 28 right |
| 0x0125BC3C | `CTCCreatureOpinionOfHero` | 0x00684420 | 28 | 28, 19 right | 28, 28 right |
| 0x0125D234 | `CTCRegionFollower` | 0x006AED80 | 28 | 28, 25 right | 28, 28 right |
| 0x0125F644 | `CTCFollowed` | 0x006D4E10 | 28 | 28, 23 right | 28, 28 right |
| 0x01264FAC | `CTCTextureDecal` | 0x0070A520 | 28 | 28, 25 right | 28, 28 right |
| 0x012658E4 | `CTCScriptedControl` | 0x007156B0 | 28 | 28, 23 right | 28, 28 right |
| 0x01265D74 | `CTCSmokeGenerator` | 0x00722540 | 29 | 28, 19 right | 29, 29 right |
| 0x01266DE4 | `CTCDoor` | 0x00730630 | 28 | 28, 18 right | 28, 28 right |
| 0x01266EFC | `CTCJackShield` | 0x00731610 | 28 | 28, 24 right | 28, 28 right |
| 0x012688CC | `CTCPerceiveThing` | 0x007445E0 | 28 | 28, 17 right | 28, 28 right |
| 0x0126A94C | `CTCShop` | 0x007744A0 | 28 | 28, 19 right | 28, 28 right |
| 0x0126B0F4 | `CTCHeroGuide` | 0x00780070 | 28 | 28, 25 right | 28, 28 right |
| 0x0126DA94 | `CTCOverheadDisplay` | 0x007B7BC0 | 28 | 29, 21 right | 28, 28 right |
| 0x0126DE14 | `CTCTrespasser` | 0x007BAE00 | 29 | 28, 23 right | 29, 29 right |
| 0x0126F9F4 | `CTCCreatureFlyOnSpline` | 0x007DCF90 | 28 | 28, 22 right | 28, 28 right |
| 0x0127040C | `CTCDeadShotInThingTracker` | 0x007E3450 | 28 | 28, 23 right | 28, 28 right |
| 0x01270624 | `CTCBetting` | 0x007E57C0 | 29 | 28, 22 right | 29, 29 right |
| 0x01271E74 | `CTCTargetingBase` | 0x007F58E0 | 40 | 28, 24 right | 40, 40 right |
Fable.exe stores each of these tables in one place, its constructor; no row outside the kit holds one.

**Effect, measured on the objects before and after:** no row's own function changes a byte. Of the functions and tables that stand in both objects of a row, these changed: the class tables; `??_G` copies, which call the class's destructor now; the names that callers use for the renamed homes; and four template copies (`??0COpinionSet`, `??0list<CHeroMarriageInfo>`, `CIVCountedPointer<CEnginePersistentPrimitiveBase>::Reset`, `??_7CIntelligentPointer<CThing>`). 381 copies are new, inline functions of the shared headers and of STLport; no new copy differs from its home and is used (step 6b, step 5).

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: the names of nine renamed homes. `DESCRIPTIVE.tsv`: six lines added, the old lines of 0x004E1BBB, 0x0070A7F0 and 0x00780000 deleted. `VT_GONE.tsv`: 0x007E3450 stores `CIntelligentPointer<const CThing>`'s table under its full name.

## 2. Evidence

- Slots and lengths were read from Fable.exe by two readers of the builders and by gate step 6 on the finished objects: 58 OK, 1 BETTER.
- Includers with the switches off: 343 rows outside the kit reach one of the 16 changed headers. The text after the preprocessor is the same for all 343, before and after (line markers and empty lines left out). A line added to `CTCHaste.h` as a test changed all of its 20 rows.
- Checks before the gate, with the kit applied at be1a336baa: pre-check PASS; step 4: 65 of 65 rows; step 4c: 255 references, 0 BAD, 8 calls whose name is not that of the home (listed at the top: 5 as at HEAD, 3 with another name than at HEAD); step 4d: 59 rows, 0 differ; step 6b: exit code 0, 0 clashes, 1 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 59 rows, 0 not PASS. **All 59 rows have a new test that runs the row** (the old ones checked a model that stood in the test, or only printed their pass line). 56 link the row's own object. Three compile the row's text into the test (0x0057CDB5, 0x005814C9, 0x007306C0), because the row uses a string of an unnamed namespace, which no other object can supply; they run the text, not the object.
  - Constructors (23): every member that the constructor sets, at its offset; the calls of base, members and callees with their arguments and order; for each of the slots 1 to 27 whether the function of the class or of `CTCBase` runs; the deleting destructor.
  - Deleting destructors (22): the destructor calls in their order; the memory is freed when bit 0 of the argument is set, and not when it is clear.
  - The 11 homes and 3 callers: state and calls before and after, with the empty case.
  - The tests fail when the row is wrong: eight deliberate errors, each in a copy of a row (0x007445E0 two, 0x0070A520, 0x007E57C0, 0x007311F0, 0x00684420, 0x007744A0, 0x007306C0: a wrong member value, a missing table function, a wrong argument, a condition turned round, a loop that starts too late, a missing step, two members swapped). All eight tests failed, each at the check in question.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Counts by list entry

- 22 tables of the list closed; 0x0126A94C is right in the row's object, but slot 0 has a home with a made-up name (0x007783D0, above).
- Tracker: 42 addresses move (`EXPECTED_MOVES.tsv`; the build tool predicts agree_std for the six `_List_base` functions; the lines were corrected to agree_descriptive by hand, because the functions have descriptive lines): 36 to agree_pdb, 6 to agree_descriptive (the `_List_base` functions); none moves back.

## 4. Not checked, and left out

- `CTCThingOwner` 0x012412A4 and `CTCParticleAttachmentTracker` 0x01241AB4: kit C_CTCLIST_1. `CTCPhysicsBase` 0x0125D2C4: kit C_CTCPHYS_1.
- The six `list` functions without a row (above).
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

5 in 4 rows. The bytes of the copy equal Fable.exe. The name that it calls is defined by no landed row at HEAD; all five names are given by homes of this kit (0x004DB68F, 0x004E1BBB, 0x007099E0, 0x0070A7F0, 0x00780000), so nothing is open here once the kit has landed.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x004DE839 | `??_GCTCAnimatingObject@@UAEPAXI@Z` | `??1?$_List_base@VCAnimInit@@V?$allocator@VCAnimInit@@@std@@@std@@QAE@XZ` | 0x004DB68F `??1list_T_004db68f@std@@QAE@XZ` | **no** |
| 0x004E3CD7 | `??_GCTCEntityEvents@@UAEPAXI@Z` | `??1?$_List_base@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@V?$allocator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@std@@@std@@QAE` | 0x004E1BBB `?dtor_004e1bbb@@YIXPAUCActiveFile@@@Z` | **no** |
| 0x0070A520 | `??_GCTCTextureDecal@@UAEPAXI@Z` | `??1?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAE@XZ` | 0x007099E0 `?Destroy_CRetailVector_007099e0@CRetailVector_007099e0@@QAEXXZ` | **no** |
| 0x0070A520 | `??_GCTCTextureDecal@@UAEPAXI@Z` | `??1?$_List_base@VCEntry@CTCTextureDecal@@V?$allocator@VCEntry@CTCTextureDecal@@@std@@@std@@QAE@XZ` | 0x0070A7F0 `?dtor_0070a7f0@@YIXPAUTreeList@@@Z` | **no** |
| 0x00780070 | `??_GCTCHeroGuide@@UAEPAXI@Z` | `??1?$_List_base@VCQuestReward@CTCHeroGuide@@V?$allocator@VCQuestReward@CTCHeroGuide@@@std@@@std@@QAE@XZ` | 0x00780000 `?dtor_00780000@@YIXPAUTreeList@@@Z` | **no** |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@UCTargetingSpiritDef@@@@@Z` | 0x007EA960 | 1: 0x007F98E0 | 0x007F98E0 |

## Landing
- Queue subject: `land: class tables of the door, the shop, the hero stats, the targeting base and 19 more components (C_CTCTAB_2)`
- Body: `The class tables in the objects of these constructors named functions of the base class or placeholders, or were too short. The classes have their virtual functions as FableWin.pdb has them now, 22 deleting destructors come from the constructor's file, and the functions that the tables and destructors name get their real names. No row's own function changes a byte; every table was read against Fable.exe.`
