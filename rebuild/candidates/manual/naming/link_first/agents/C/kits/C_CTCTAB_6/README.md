# C_CTCTAB_6: class tables of camera points, thing drivers, inventory screens and other components (33 tables)

Account C kit (second builder machine), from the list of wrong class tables (group CTC, rest of order 1 and first part of order 2). 77 rows, 23 headers of `engine/` (19 changed, 4 new). No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 537337f1fd, gated at 83963d8103.

**On top: what needs reading**

- **Seven calls use the right name, and the home still has another one** (`OPEN_CALLERS.tsv`). The kit opens none of these. At HEAD the first six callers had a made-up name that was not the home's either; the seventh is as at HEAD.

| Caller | Home | Name used now | Evidence | Name of the home at HEAD |
|---|---|---|---|---|
| 0x004E2747 | 0x004E2763 | `~CTCDHeroSuit` | Ego_r.pdb, FableWin.pdb | `~CEngineInternalPrimitiveMeshBase_004e2763` |
| 0x004E3EC5 | 0x004E3EE1 | `~CTCDExplosion` | Ego_r.pdb, FableWin.pdb | the same, but not virtual |
| 0x0075FC20 | 0x0075FC40 | `~CTCCameraPointScriptedSpline` | Ego_r.pdb, FableWin.pdb | `CTCCameraPointScriptedSpline_Destroy` |
| 0x004E3401 | 0x004DB72D | constructor of `list<pair<CIntelligentPointer<CThing>, long> >` | one PDB (FableWin.pdb), which has it without the allocator argument; the argument is STLport's | `ListNode_InitSelfLinked_14` |
| 0x004E5C2F | 0x004E4082 | constructor of `map<unsigned __int64, CGroupMemberData>` | one PDB (FableWin.pdb) | `CDisplayManager_CopyBackBufferToTexture` |
| 0x004E7CC3 | 0x004DF7FF | constructor of `map<EClothingSuitPart, long>` | one PDB (FableWin.pdb); kit C_DEFTAB_3G gives the home this name | `map_T_004df7ff::map` |
| 0x0057846F | 0x0057988C | `~_Rb_tree` of `map<CCharString, unsigned long>` | STLport; member `TutorialSoundHandles` (Ego_r.pdb) | `~list_T_0057988c` |

  The first three homes are left out on purpose: the destructors are compiler-made, so a row of the shared class would turn a strong home into a pick-any one.
- **One slot of four tables names a function whose home has another spelling.** Slot 48 of the `CTCInventoryBase` tables of `CTCInventoryClothing` (0x004E7CC3), `CTCInventoryExperience` (0x0057832D, 0x0057846F), `CTCInventoryMap` (0x00606D20, 0x00606F80) and `CTCInventoryQuests` (0x0061A420, 0x0061A500) is `?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@UAE_NXZ`. Both PDBs have that name; the home 0x005BE119 is landed as `?GetInventoryShoppingValidity@CTCInventoryBase@@QAE_NXZ`. The slot is right in address and name, and stays without a landed definition until the home is renamed; a later kit of C does that.
- **29 deleting destructors change their COMDAT selection from strong to pick-any.** All are `??_G` (EXTRA_RULES, 2026-12-23), thin rows of the file that stores the class table. No other function of the kit changes its selection, so there is no HOME_CHANGE line.
- **0x00784B30 keeps `CTCCreatureGroup` and `CTCCreatureGroupBoastingCrowd` in its own file, as at HEAD.** With the shared classes its own function kept its bytes, but the expanded base constructor left a pick-any copy under the name of 0x004E5C2F, which is strong there (step 6b, two clashes). Every other class that a header has comes from the header.
- **Four rows give copies of template functions the setting of their homes:** 0x0061A220 and 0x007EEBE0 with a closing `#pragma optimize("s", on)`, 0x006DFF30 and 0x004E3401 with an explicit specialization of a pointer class's empty constructor and destructor. No row's own function depends on it.
- **Corrected after the first shipping check:** the destructor of `CTCCameraPointShapeActivationBase` is protected, as in FableWin.pdb and Ego_d. 0x004D3A3E is `??_GCTCCameraPointShapeActivationBase@@MAEPAXI@Z` now (it was built as a public one before).

## 1. What changes, and why

**Problem.** The objects that store these class tables (`??_7`) wrote only one to three slots (one table: 28 of 32), some with placeholder names. VC7.1 marks a table as pick-any: a link may take the short one, and every object of the class would then call past its end or run the wrong function.

**Change.** Each class takes its virtual functions from the class record in FableWin.pdb (order, access, names). Declarations only. In every changed header the new text stands behind a switch that is off by default.

- **New headers:** `CTCDNone.h`, `CTCDCameraPoint.h`, `CTCDRegionEntrance.h`, `CTCSmashableBarrier.h`: base class and virtual functions from FableWin.pdb, members from Ego_r.pdb.
- **Changed, the class with its virtual functions and constructor:** `CTCCameraPointGeneralCase` (with its two base classes), `CTCCameraPointBuilding`, `CTCCameraPointScriptedSpline`, `CTCDExplosion`, `CTCDExplosiveTrail`, `CTCDHeroSuit`, `CTCDNavigationSeed`, `CTCDRegionExit`, `CTCInventoryExperience`, `CTCInventoryItem`, `CTCInventoryMap`, `CTCInventoryQuests`, `CTCSmashableBase`, `NGraphicAppearance_CTCGraphicAppearanceSprite`. `CTCInventoryExperience` and `CTCInventoryMap` also get the PDB types of members that were plain bytes.
- **Changed, one declaration or accessor:** `CTCRegionDisplay` (`FinishShowingRegionName`), `CTCShapeManager` (`IsActivated`), `NGraphicAppearance_CTCGraphicAppearance` (`RegisterComponent`); all three names are in FableWin.pdb.
- **Changed, no destructor of its own:** `CTCDInternalMarker`, `CTCCreatureGroupTag`. Their deleting destructors in Fable.exe call the destructor of the base class.
- **The destructors 0x0057846F, 0x00606F80 and 0x0061A500** had 270 to 400 lines each, mostly container classes of their own; they use the shared headers now, with the same bytes.
- **Ten homes with the name that the table needs** (FableWin.pdb): 0x004D3F4D `CTCDNone::DrawPreparePrimitivesForRendering`, 0x007E88F0 `CTCDCameraPoint::OnSerialise`, 0x0075D9A0 `CTCCameraPointBuilding::Validate`, 0x0075D8F0 `CTCCameraPointShapeActivationBase::IsLeafCriteriaMet`, 0x005D9BF0 `CTCInventoryItem::OnSerialise`, 0x005D9380 `CTCInventoryItem::OnCreate`, 0x00578797 `CTCInventoryExperience::OnSerialise`, 0x0057A253 `CTCInventoryExperience::OnItemSelected`, 0x00619F30 `CTCInventoryMap::OnItemSelected`, 0x0061A220 `CTCInventoryQuests::GetScreenName`. No landed row outside the kit uses one of the old names.

**Class tables.** Each of the 33 is wrong in HEAD's object and right in the kit's, with slot 48 of the four inventory tables open as said at the top (slots written, and slots that name the right home, in the object of the row):

| Table | Class | Row | Slots in Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0123AEDC | `CTCCameraPointShapeActivationBase` | 0x004D3A03 | 36 | 1, 0 right | 36, 36 right |
| 0x0123AF8C | `CTCCameraPointFixedPoint` | 0x004D3A73 | 36 | 1, 1 right | 36, 36 right |
| 0x0123B03C | `CTCCameraPointFixedDolly` | 0x004D3AB5 | 36 | 1, 0 right | 36, 36 right |
| 0x0123B0E4 | `CTCCameraPointTrack` | 0x004D3AF4 | 36 | 1, 1 right | 36, 36 right |
| 0x0123B194 | `CTCCameraPointGeneralCase` | 0x004D3B41 | 36 | 1, 0 right | 36, 36 right |
| 0x0123B23C | `CTCCameraPointDead` | 0x004D3B9F | 36 | 1, 0 right | 36, 36 right |
| 0x0123B504 | `CTCDNone` | 0x004D3F10 | 30 | 1, 0 right | 30, 30 right |
| 0x0123B944 | `CTCDNavigationSeed` | 0x004D41F6 | 30 | 1, 0 right | 30, 30 right |
| 0x0123B9E4 | `CTCDInternalMarker` | 0x004D4260 | 30 | 1, 0 right | 30, 30 right |
| 0x0123BA74 | `CTCDRegionEntrance` | 0x004D42B2 | 30 | 1, 1 right | 30, 30 right |
| 0x0123EC3C | `CTCDCameraPoint` | 0x004D812A | 30 | 1, 1 right | 30, 30 right |
| 0x0123ECBC | `CTCCameraPointBuilding` | 0x004D8193 | 36 | 1, 0 right | 36, 36 right |
| 0x01240004 | `CTCInventoryItem` | 0x004DAEA9 | 28 | 1, 0 right | 28, 28 right |
| 0x0124017C | `CTCSmashableBarrier` | 0x004DB024 | 29 | 1, 0 right | 29, 29 right |
| 0x01240BA4 | `CTCSmashableWindow` | 0x004DC6BA | 29 | 1, 0 right | 29, 29 right |
| 0x01242004 | `CTCDHeroSuit` | 0x004E079C | 30 | 1, 0 right | 30, 30 right |
| 0x01242A54 | `CTCDExplosion` | 0x004E30E7 | 30 | 1, 0 right | 30, 30 right |
| 0x01242B4C | `CTCDExplosiveTrail` | 0x004E3401 | 30 | 2, 1 right | 30, 30 right |
| 0x0124326C | `CTCCreatureGroup` | 0x004E5C2F | 32 | 28, 26 right | 32, 32 right |
| 0x012432F4 | `CTCCreatureGroupTag` | 0x004E5F18 | 32 | 1, 0 right | 32, 32 right |
| 0x0124356C | `CTCInventoryClothing` (CTCInventoryBase part) | 0x004E7CC3 | 87 | 1, 1 right | 87, 87 right |
| 0x0124F11C | `CTCInventoryExperience` (CTCInventoryBase part) | 0x0057832D | 91 | 1, 1 right | 91, 91 right |
| 0x01257A9C | `CTCInventoryMap` (CTCInventoryBase part) | 0x00606D20 | 86 | 1, 0 right | 86, 86 right |
| 0x012585A0 | `CTCInventoryQuests` (CBase part) | 0x0061A420 | 4 | 1, 0 right | 4, 4 right |
| 0x012585B4 | `CTCInventoryQuests` (CTCInventoryBase part) | 0x0061A420 | 88 | 1, 1 right | 88, 88 right |
| 0x0125FEEC | `CTCDParticleEmitter` | 0x006DFF30 | 30 | 2, 0 right | 30, 30 right |
| 0x01269C84 | `CTCCameraPointScripted` | 0x0075CC60 | 36 | 1, 0 right | 36, 36 right |
| 0x0126A0BC | `CTCCameraPointScriptedSpline` | 0x0075DD10 | 36 | 1, 0 right | 36, 36 right |
| 0x0126AB54 | `CTCDRegionExit` | 0x00778FA0 | 30 | 1, 0 right | 30, 30 right |
| 0x0126AE78 | `NGraphicAppearance::CTCGraphicAppearanceSprite` (CAGraphicAppearanceComponent part) | 0x0077C3E0 | 5 | 1, 0 right | 5, 5 right |
| 0x0126AE94 | `NGraphicAppearance::CTCGraphicAppearanceSprite` (CTCBase part) | 0x0077C3E0 | 28 | 1, 0 right | 28, 28 right |
| 0x0126B5DC | `CTCCreatureGroupBoastingCrowd` | 0x00784B30 | 32 | 3, 0 right | 32, 32 right |
| 0x0127185C | `CTCSmashableBase` | 0x007EEBE0 | 29 | 1, 1 right | 29, 29 right |

**Effect, measured on the objects before and after:** no row's own function changes a byte. The new copies are inline functions of the shared headers and of STLport; no new copy differs from its home and is used (`uckpre`, step 6b).

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: the names of four renamed homes (0x007E88F0, 0x005D9BF0, 0x00578797, 0x0061A220; the other six had their name there). `DESCRIPTIVE.tsv`: the line of 0x007E88F0 deleted. `EXPECTED_MOVES.tsv`: 59 addresses. 53 were predicted by the builder, all to agree_pdb. Six were added by hand after the first pre-check named them: 0x004E2763, 0x004E3EE1, 0x0075FC40, 0x004E4082 and 0x004DF7FF go from split_unknown to split_fixable (their caller has the right name now, the home not yet: the calls at the top), and 0x0072DD10 goes from standin to agree_unverified (it shared its placeholder name with two homes that have their real names now). None moves back. `VT_GONE.tsv`: six tables that a row now stores under the full name of its class; it is the same row each time.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 72 OK, 5 BETTER.
- No row source and no changed header of the kit has changed at HEAD since the drafts were cut (dccc8b1962 to 537337f1fd).
- Includers with the switches off: 839 rows outside the kit reach one of the 19 changed headers. The text after the preprocessor is the same for all of them, before and after (line markers and empty lines left out).
- Checks before the gate, with the kit applied at 537337f1fd: pre-check PASS; step 4: 88 of 88 rows; step 4c: 304 references, 0 BAD, 7 calls whose name is not that of the home (listed at the top); step 4d: 77 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 77 rows, 0 not PASS. **All 77 rows have a new test that links the row's own object.**
  - The expected values were taken from Fable.exe: a program ran the function's own bytes in an emulator and noted which calls it makes, for which part of the object, and which bytes it writes. The tests of the ten homes were written from their code.
  - Constructors (31): the calls in their order; every byte of the object that the row writes or leaves alone; for each slot of the class table whether the function of the class, of `CTCBase` or of another base runs; the deleting destructor.
  - Deleting destructors (30): the calls in their order; the memory is freed when bit 0 of the argument is set, and not when it is clear.
  - The ten homes and six destructors: state and calls before and after, with the empty cases.
  - The tests fail when the row is wrong: nine deliberate errors, each in a copy of a row (0x004E30E7, 0x00606D20, 0x004D812A, 0x007E88F0, 0x0075D9A0, 0x005D9BF0, 0x00606F80, 0x00784BD0, 0x00778FA0). All nine tests failed at the check in question.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked, and left out

- The spot light and the physical obstruction component (0x01266FBC, 0x01266FA4, 0x01241C0C) and `CTCBase` (0x0125BE0C): cured by C_CTCBASE_1.
- The shot definitions (14 tables of order 2) and the rest of the CTC list.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

3 in 3 rows. The bytes of the copy equal Fable.exe. The name that it calls is right and stands in the table at the top; its home has another name at HEAD, so no landed row defines the name. Each object has a copy of the function itself, compiler-made and equal to Fable.exe.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x004E079C | `??_GCTCDHeroSuit@@UAEPAXI@Z` | `??1CTCDHeroSuit@@UAE@XZ` | 0x004E2763 `??1CEngineInternalPrimitiveMeshBase_004e2763@@QAE@XZ` | **no** |
| 0x004E30E7 | `??_GCTCDExplosion@@UAEPAXI@Z` | `??1CTCDExplosion@@UAE@XZ` | 0x004E3EE1 `??1CTCDExplosion@@QAE@XZ` | **no** |
| 0x0075DD10 | `??_GCTCCameraPointScriptedSpline@@UAEPAXI@Z` | `??1CTCCameraPointScriptedSpline@@UAE@XZ` | 0x0075FC40 `?CTCCameraPointScriptedSpline_Destroy@@YIXPAVCTCCameraPointScriptedSpline@@@Z` | **no** |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 4 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?clear@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXXZ` | 0x00485D25 | 2: 0x00606F80 0x0061A500 | none |
| `?erase@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEPAPAVCComponent@NUISystem@@PAPAV34@0@Z` | 0x00485AA7 | 2: 0x00606F80 0x0061A500 | none |

## Landing
- Queue subject: `land: class tables of the camera points, thing drivers, inventory screens and other components (C_CTCTAB_6)`
- Body: `The class tables in the objects of these constructors were too short or named placeholders. The classes have their virtual functions as FableWin.pdb has them now, 29 deleting destructors come from the file that stores the table, and ten functions that the tables name get their real names. No row's own function changes a byte; every table was read against Fable.exe.`
