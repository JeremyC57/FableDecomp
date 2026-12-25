# C_CTCTAB_2: class tables of 23 thing components (door, shop, hero stats, targeting base and others)

Account C kit (second builder machine), from the list of wrong class tables (group CTC, order 1). 60 rows, 17 headers of `engine/` (16 changed, 1 new). No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **Six homes get STLport names that are in no PDB** (descriptive lines, basis one-source:caller-binding): the constructors and destructors of `std::_List_base` for four lists. The element type comes from the member that the caller builds or destroys (Ego_r.pdb):

| Home | Name | Member |
|---|---|---|
| 0x004DB674, 0x004DB68F | `_List_base<CAnimInit>`, `~_List_base<CAnimInit>` | `CTCAnimatingObject::QueuedAnims` |
| 0x004DB60E, 0x004E1BBB | the same two of `CCountedPointer<NEntityEvents::CEventBase>` | `CTCEntityEvents::Events` |
| 0x00780000 | `~_List_base<CTCHeroGuide::CQuestReward>` | `CTCHeroGuide::QuestRewards` |
| 0x0070A7F0 | `~_List_base<CTCTextureDecal::CEntry>` | `CTCTextureDecal::Decals` |

  That they belong to the base and not to `list` itself shows in Fable.exe: each has one more caller without a row, which is `list`'s own function. The destructors 0x004DD062, 0x004E34E7, 0x00780060 and 0x0070A930 are a single jump to the home; the constructors 0x004DD050 and 0x004E34D5 pass the allocator on.
- **Three rows bind a real STLport name whose home still has a stand-in** (`OPEN_CALLERS.tsv`): 0x004DB68F calls 0x004DA3E7 (`clear`), 0x004E1BBB calls 0x004DFB5E (`clear`), 0x004DF9A0 calls 0x004DD4B1 (the tree's constructor). At HEAD they bind other names that these homes do not have either, so no call gets worse.
- **An unused copy that differs, in one more object.** 0x00684420 holds a copy of `??0COpinionSet@@QAE@XZ` (home 0x004538EB, 33 bytes; copy 59 bytes) that nothing refers to, as at HEAD. The thin row 0x006866D0 includes that file, so its object has the copy too. Cures tried: (1) the member as `CArray<float>` of the shared header and the constructor compiled for size: this copy goes, but two others come that differ, `vector<float>(n, value, allocator)` (used by the copy) and `_Vector_base<float>(n, allocator)`; (2) the same with a forced inline constructor: the same two copies. Both keep the row's own function.
- **Destructors that are only declared.** Both PDBs mark the destructors of all these classes as compiler-generated. In `CTCHeroStats`, `CTCCreatureOpinionOfHero`, `CTCScriptedControl`, `CTCShop`, `CTCOverheadDisplay` and `CTCTargetingBase` the deleting destructor of Fable.exe calls the destructor, whose home is a file of its own. The class declares it there, so the object gets no second copy.

## 1. What changes, and why

**Problem.** The objects of the 23 constructors wrote class tables (`??_7`) that named functions of the base class, had placeholder names in slot 0, or were too short. VC7.1 marks the table as pick-any: a link may take it, and every object of the class would then run the wrong functions.

**Change.** Each class takes its virtual functions from the class record in FableWin.pdb (order, access, names; Ego_r.pdb has the same). Declarations only. In every changed header the new text stands behind a switch that is off by default.

- **New header** `CTCStealableItemLocation.h`: base class and virtual functions from FableWin.pdb, members from Ego_r.pdb.
- **Changed headers:** `CDoorDef` (its members with their names; no layout change), `CTCAnimatingObject`, `CTCBetting`, `CTCCarryable`, `CTCCreatureFlyOnSpline`, `CTCDeadShotInThingTracker`, `CTCDoor`, `CTCEntityEvents`, `CTCFollowed`, `CTCHaste`, `CTCJackShield`, `CTCOverheadDisplay`, `CTCRegionFollower`, `CTCSmokeGenerator`, `CTCTextureDecal`, `CTCTrespasser`. The line numbers of their size checks are unchanged.
- **Classes that stay in the row:** `CTCHeroStats`, `CTCCreatureOpinionOfHero`, `CTCScriptedControl`, `CTCPerceiveThing`, `CTCShop` and `CTCHeroGuide`. They stood there at HEAD; each has the shared `CTCBase` and every virtual function now. LOCALMODELTEXT
- **23 deleting destructors** become thin rows of the constructor's file, under the compiler's own name `??_G`: each stands in slot 0 of its class's table and nowhere else in Fable.exe.
- **Homes with the name that the table or the call needs:** 0x007306C0 `CTCDoor::OnInitialActivate`, 0x007311F0 `CTCDoor::FrameUpdate`, 0x007F59C0 `CTCTargetingBase::OnInitialActivate` (was `CTCTargetingAI`; both PDBs), 0x007099E0 `~vector<CEngineTextureDecal>` and 0x004DF9A0 `map<void*, float>::map` (FableWin.pdb), and the six above.
- **Callers that follow:** 0x007F98E0 and 0x008026A0 (the base's `OnInitialActivate`), 0x00709B10 (its member at +0x9C is `TextureDecals`, `vector<CEngineTextureDecal>`, in Ego_r.pdb; it was called a theme channel vector).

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

**Effect, measured on the objects before and after:** EFFECTTEXT

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: the names of nine renamed homes. `DESCRIPTIVE.tsv`: six lines added, the old lines of 0x004E1BBB, 0x0070A7F0 and 0x00780000 deleted. `VT_GONE.tsv`: 0x007E3450 stores `CIntelligentPointer<const CThing>`'s table under its full name.

## 2. Evidence

- Slots and lengths were read from Fable.exe by two readers of the builders and by gate step 6 on the finished objects: STEP6.
- Includers with the switches off: INCLTEXT
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. **None of the 60 tests runs the row's object.** Each links alone and checks a model of the function that stands in the test itself; five of them (0x006AF080, 0x006D58F0, 0x0070A7F0, 0x00780000, 0x007DD1C0) only print their pass line. They show nothing about this change; the proof is the byte and relocation comparison.

## 3. Counts by list entry

- 23 tables of the list closed.
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- `CTCThingOwner` 0x012412A4 and `CTCParticleAttachmentTracker` 0x01241AB4: kit C_CTCLIST_1. `CTCPhysicsBase` 0x0125D2C4: kit C_CTCPHYS_1.
- The `list` functions 0x004DD050, 0x004DD062, 0x004E34D5, 0x004E34E7, 0x0070A930 and 0x00780060 have no row.
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the door, the shop, the hero stats, the targeting base and 19 more components (C_CTCTAB_2)`
- Body: `The class tables in the objects of these constructors named functions of the base class or placeholders, or were too short. The classes have their virtual functions as FableWin.pdb has them now, the deleting destructors come from the constructor's file, and the functions that the tables and destructors name get their real names. No row's own function changes a byte; every table was read against Fable.exe.`
