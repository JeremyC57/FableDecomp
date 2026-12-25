# C_CTCTAB_4: class tables of more action-use components, CTCHeroMorph, CTCTalk, CTCBulletTime, CTCSoundAtmosphere, the experience orb and the fading static mesh

Account C kit (inputs by builder CB3, finished on C's second machine), from A's list of wrong class tables (`agents/A/table_sweep_2026-12-24`, component classes). 61 rows, 19 headers (11 of `engine/` changed, 8 new). No compiler flag changes. The sources come from the table tool of account C and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 708b09973c, gated at 1e7dee9a42.

**On top: rows that are not the plain pattern**

- **The home 0x004C6FB0 goes from strong to pick-any** (`HOME_CHANGE.tsv`; the row came from A). It is the constructor of `NTCMessages::CMessageBase`. The class records in Ego_r.pdb and in FableWin.pdb both mark it as compiler-generated, so the compiler wrote it and a strong home was never right. Fable.exe calls it nowhere and has it in line in 0x0071E130. The object of 0x0071E130 holds a copy now that its message class has its real base class, and 0x004C6FB0 is a thin row of that file. The census of all rows finds no other object that defines it. Its body stands written out in `engine/NTCMessages_CMessageBase.h`, which has landed already, so that the copy has a name.
- **The home 0x0071B800 goes from strong to pick-any too** (`HOME_CHANGE.tsv`). It is the constructor of `NTCMessages::CMessageOnMorphChanged`; its landed class stood in the global namespace and wrote the table 0x01265BB0 one function short. The constructor is written in the class: FableWin.pdb has it in tc_hero_appearance.obj directly behind its first user `DoMorphUpdate`, Fable.exe has it in line in 0x0071E130 (`inline_places.py`: FOUND) and holds no reference to its address, and Ego_r.pdb has no copy of it. The row is a thin row of 0x0071E130. Its line in `descriptive_names.tsv` goes, because the name stands in FableWin.pdb (`DESCRIPTIVE.tsv`).
- **The homes 0x004CB750 and 0x005D8C90 go from strong to pick-any in the same way** (`HOME_CHANGE.tsv`). They are the constructors of `NTCMessages::CMessageClearPrimitives` and `NTCMessages::CMessageOnPickup`; their landed classes stood in the global namespace and wrote the tables 0x01239A8C and 0x012554E0 under global names. Both constructors are written in the class (both PDBs mark them as the programmer's, not the compiler's): FableWin.pdb has each directly behind its first user, `CThing::SetInLimbo` in thing.obj and `CTCInventoryItem::AddToInventory` in tc_inventory_item.obj, Fable.exe has them in line in 0x004C8CF0 and 0x005D8D50 (`inline_places.py`: FOUND) and holds no reference to their addresses, and Ego_r.pdb has no copy of either. The rows are thin rows of 0x004C8CF0 and 0x005D8D50. Their two lines in `descriptive_names.tsv` go; they said that no PDB has the name, but FableWin.pdb has it.
- **Homes get their real names**, because a table slot or a call names them: 0x0071E130 `CTCHeroMorph::DoMorphUpdate`, 0x007EDCD0 `CTCCarriedActionUseFish::OnActionUseInHand`, 0x0071B800, 0x004CB750 and 0x005D8C90 (above), 0x004C7820 `CThing::SendMessageW(const NTCMessages::CMessageBase&)` with the callers 0x004C8CF0 and 0x005D8D50, and the deleting destructors 0x007223B0 `CTCHeroMorph`, 0x0071EE50 `NTCMessages::CMessageOnMorphChanged`, 0x004C7000 `NTCMessages::CMessageBase`, 0x0079DC90 `CTCBulletTime`, 0x0071EE30 `CTCAppearanceMorphBase`, 0x004CB780 `NTCMessages::CMessageClearPrimitives` and 0x005D9F50 `NTCMessages::CMessageOnPickup`. The seven deleting destructors are thin rows of the file that stores the class table, so VC7.1 writes them as pick-any copies, which is their nature.
- **Strong constructors in the objects of deleting destructors.** A thin row's object is the object of its file, so 16 deleting destructors (for example 0x004DC082) hold the strong constructor of their file, where they had a pick-any copy before (Option S).
- **0x004C7820, 0x004C8CF0 and 0x007EDDF0 are written on the shared classes.** 0x007EDDF0 had the same wrong class name for the action 0x00843610 as 0x007EDCD0. 0x005D8D50 changes only its message class and the call; its models of the thing and the inventory stay as they were.
- **0x0071E180 `CTCHeroMorph::CTCHeroMorph` takes `CMeshMorphSet` from `engine/CTCAppearanceMorphBase.h`** (its landed switch `FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET`) in place of a model with two bare vectors.
- **0x007EDCD0 is written on the shared classes.** It had local models of six classes. The action that it gives a user at a wall mount is `CCreatureAction_UseWallMount` 0x00843610 (class table 0x0127498C), as in `OnActionUse` 0x007EDBE0; its old text named it after `CCreatureAction_DeclarePlayerACriminal`.
- **Global table names leave four objects.** 0x0071E130 wrote the table 0x01265BB0 under the global name `CMessageOnMorphChanged`; it writes it as `NTCMessages::CMessageOnMorphChanged` now, the name in Fable.exe's type descriptor (`VT_GONE.tsv`). The same holds for 0x0071B800, and for 0x004CB750 (0x01239A8C) and 0x005D8C90 (0x012554E0).
- **Two pointer copies compiled for size.** 0x0079D110 and 0x0079D360 held copies of the constructor 0x00655318 and the deleting destructor 0x006548A5 of `CIntelligentPointer<NParticleEngine::CParticleEmitter>` compiled for speed; their homes are compiled for size. Both files write the constructor out under the size setting now (marked as scaffolding), and the copies equal their homes. In 0x0079D360 the landed switch `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` does the same for 0x00485033 and 0x0048550C.
- **Constructor and destructor in one file.** 0x00779CA0 `CTCDExperienceOrb` and 0x0077BE40 `CTCGraphicAppearanceStaticMeshFadeOutOnProximity` hold both functions of their class; the destructors 0x00779CD0 and 0x0077BE80 and the deleting destructors 0x0077ACE0 and 0x0077C2A0 are thin rows of them. Fable.exe has the destructor in line in the deleting destructor of these classes, and VC7.1 only does that when it sees the destructor's body in the file that stores the class table.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) with functions of the base class, with placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class takes its virtual functions from a shared header, as the class record in FableWin.pdb has them (one PDB; order, access and names; the names stand in Ego_r.pdb too where it has the class). Declarations only.

- **Changed headers**, each with a switch that is off by default: `CTCActionUseActivateQuest.h` (`FABLE_RETAIL_VT_CTCACTIONUSEACTIVATEQUEST`), `CTCActionUseWindow.h` (`FABLE_RETAIL_VT_CTCACTIONUSEWINDOW`), `CTCAppearanceMorphBase.h` (`FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE`, `FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT`), `CTCBulletTime.h` (`FABLE_RETAIL_VT_CTCBULLETTIME`), `CTCCarriedActionUseExpression.h` (`FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEEXPRESSION`), `CTCCarriedActionUseFish.h` (`FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH`), `CTCCarriedActionUseFishingRod.h` (`FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD`), `CTCCarriedActionUseRead.h` (`FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEREAD`), `CTCCarriedActionUseShow.h` (`FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESHOW`), `CTCDExperienceOrb.h` (`FABLE_RETAIL_VT_CTCDEXPERIENCEORB`), `NGraphicAppearance_CTCGraphicAppearanceStaticMeshFadeOutOnProximity.h` (`FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY`).

The changed headers read as before with the switches off: the preprocessed text of all 153 rows that reach them, and of their tests, is the same.

- **New headers.** `CTCActionUsePickUp`, `CTCActionUsePutInInventory`, `CTCActionUseSearch`, `CTCActionUseStartExtrapolationMorph`, `CTCActionUseSwitch`, `CTCCarriedActionUseDropGenericBox`, `CTCCarriedActionUseGiveBeer` and `CTCCarriedActionUseLamp` had none. Base class and virtual functions are those of FableWin.pdb's class record, the members those of Ego_r.pdb.

**Row that keeps a class of its own (1).** 0x0079D110 `CTCBulletTime::~CTCBulletTime`: its base class is the shared `CTCBase` and the class declares every virtual function as FableWin.pdb has it; the table is right. The members stay local, because this function expands the release of each member and the row's text models exactly that.

**Class tables** (functions in the table; all right now, every slot compared with Fable.exe)

| Table | Class | Rows | At HEAD | Now |
|---|---|---|---|---|
| 0x01239A8C | `NTCMessages::CMessageClearPrimitives` | 0x004C8CF0 0x004CB750 0x004CB780 | 1 wrong, 2 wrong | 2 |
| 0x0123F2BC | `CTCActionUsePickUp` | 0x004DAA54 0x004DC082 | 1 wrong, 28 wrong | 32 |
| 0x0123F3CC | `CTCActionUsePutInInventory` | 0x004DAAA4 0x004DC0F4 | 1 wrong, 28 wrong | 32 |
| 0x0123F4DC | `CTCActionUseSearch` | 0x004DAAF4 0x004DC166 | 1 wrong, 28 wrong | 32 |
| 0x0123F5EC | `CTCActionUseWindow` | 0x004DAB44 0x004DC1D8 | 1 wrong, 28 wrong | 32 |
| 0x0123F6FC | `CTCActionUseStartExtrapolationMorph` | 0x004DAB94 0x004DC24A | 1 wrong, 28 wrong | 32 |
| 0x0123F91C | `CTCCarriedActionUseLamp` | 0x004DAC82 0x004DC2F5 | 1 wrong, 28 wrong | 33 |
| 0x0123FA2C | `CTCCarriedActionUseDropGenericBox` | 0x004DACD5 0x004DC367 | 1 wrong, 28 wrong | 33 |
| 0x0123FB3C | `CTCCarriedActionUseGiveBeer` | 0x004DAD2A 0x004DC3D9 | 1 wrong, 28 wrong | 33 |
| 0x0123FC4C | `CTCCarriedActionUseShow` | 0x004DAD7A 0x004DC44B | 1 wrong, 28 wrong | 33 |
| 0x0123FD5C | `CTCCarriedActionUseFish` | 0x004DADCD 0x004DC4BD | 1 wrong, 28 wrong | 33 |
| 0x0123FF7C | `CTCActionUseSwitch` | 0x004DAE81 0x004DC5AB | 1 wrong, 28 wrong | 32 |
| 0x0124026C | `CTCCarriedActionUseExpression` | 0x004DB085 0x004DC805 | 1 wrong, 28 wrong | 33 |
| 0x012404AC | `CTCActionUseActivateQuest` | 0x004DB1C2 0x004DCB79 | 1 wrong, 28 wrong | 32 |
| 0x01240634 | `CTCCarriedActionUseFishingRod` | 0x004DB265 0x004DCC44 | 1 wrong, 28 wrong | 33 |
| 0x01240834 | `CTCCarriedActionUseRead` | 0x004DB366 0x004DCD88 | 1 wrong, 28 wrong | 33 |
| 0x012554E0 | `NTCMessages::CMessageOnPickup` | 0x005D8C90 0x005D8D50 0x005D9F50 | 2 wrong | 2 |
| 0x0125A170 | `NGraphicAppearance::CAGraphicAppearanceComponent` | 0x0077BE40 0x0077BE80 0x0077C2A0 | 1 wrong, 2 wrong, 5 | 5 |
| 0x0125FFEC | `CTCTalk` | 0x006E27E0 0x006E4690 | 1 wrong, 28 wrong | 28 |
| 0x01265B34 | `CTCAppearanceMorphBase` | 0x0071E180 0x0071EE30 0x007223B0 | not there | 30 |
| 0x01265BB0 | `NTCMessages::CMessageOnMorphChanged` | 0x004C6FB0 0x004C7000 0x0071B800 0x0071E130 0x0071EE50 | 1 wrong, 2 wrong | 2 |
| 0x01265CF4 | `CTCHeroMorph` | 0x0071E180 0x0071EE30 0x007223B0 0x007223D0 | 1 wrong, 28 wrong | 30 |
| 0x0126ABFC | `CTCDExperienceOrb` | 0x00779CA0 0x00779CD0 0x0077ACE0 | 1 wrong, 28 wrong | 30 |
| 0x0126ADEC | `NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity` (for `CAGraphicAppearanceComponent`) | 0x0077BE40 0x0077BE80 0x0077C2A0 | 1 wrong, 2 wrong, 5 wrong | 5 |
| 0x0126AE04 | `NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity` (for `CTCBase`) | 0x0077BE40 0x0077BE80 0x0077C2A0 | 1 wrong, 28 | 28 |
| 0x0126C49C | `CTCBulletTime` | 0x0079D110 0x0079D360 0x0079DC90 | 1 wrong, 28 wrong | 28 |
| 0x01271DFC | `CTCSoundAtmosphere` | 0x007F5370 0x007F5620 | 5 wrong, 28 wrong | 29 |

Copies of 0x012398F8 `NTCMessages::CMessageBase`, 0x0122F598, 0x01238C6C and 0x0125A26C stand in some of these objects too; they are right.

**Effect, measured on the objects before and after** (every section except debug data)

- 53 kinds of sections changed: 26 class tables; the constructors that store them (another name for the table's functions or for the class); 0x004C8CF0 and 0x005D8D50 (names of the message class and of `SendMessageW`); three deleting destructors; the two functions of `CIntelligentPointer<CParticleEmitter>` compiled for size (above); and `CDefPointer<CDefClassBase>::Release`.
- 154 kinds came: the functions that the whole tables and the shared classes bring with them. Every one that is in use and has a home in Fable.exe equals it, except 0x006A3950 (section 4).
- 53 kinds went, among them the scaffolds that made the constructors' objects in 16 rows.
- The bytes of all 61 own functions equal Fable.exe.

**Tests.** 25 tests change. 24 of them were models of the function in the test itself, or printed PASS without a check (0x004C7000, 0x004CB780, 0x005D9F50); they run the row's own function from the row's object now, the deleting destructors through slot 0 of the class table. The one of 0x0079D360 supplies all virtual functions of the class, to link. Control: in twelve sources one mistake each was made; a changed test found every one. The other 36 rows keep a test that is a model of the function and never sees the row's object; for them the own function's bytes and the class tables are the proof.

**Records.** `LABELS.tsv`: the names of 0x0071E130 and 0x007EDCD0. `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: these names and the namespace of the three message constructors. `DESCRIPTIVE.tsv`: three lines go, 0x0071B800, 0x004CB750 and 0x005D8C90.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: 57 OK, 4 BETTER.
- Includers with the switches off: 153 rows reach one of the 11 changed headers; the preprocessed text of all of them and of their tests is the same before and after. One line added to `CTCBulletTime.h` as a test shows in its readers.
- Checks before the gate, with the kit applied at 708b09973c: pre-check PASS; step 4: 71 of 71 rows; step 4c: 266 references, 0 BAD; step 4d: 61 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 61 rows, 0 not PASS.

## 3. Counts by list entry

- A's list of wrong class tables: 24 tables closed, the 22 component tables, 0x01239A8C (0x004C8CF0) and 0x01265BB0 (0x0071B800).
- Tracker: 19 addresses move to agree_pdb: 0x004C7000, 0x004CB780, 0x005D9F50, 0x0071EE30, 0x0071EE50, 0x007223B0, 0x0079DC90 and 0x007EDCD0 from agree_unverified; 0x004CB750, 0x005D8C90 and 0x0071B800 from agree_descriptive; 0x004C7820, 0x007223D0, 0x0079D110, 0x00843610 and the tables 0x01239A8C and 0x012554E0 from split_fixable; 0x0071E130 from standin; the table 0x01265BB0 from rtti_conflict.

## 4. Not checked, and left out

- **Callers outside the kit** (`OPEN_CALLERS.tsv`; every call site in Fable.exe read). Fable.exe calls none of the renamed homes directly except 0x004C7820: each of the others stands in one slot of one class table, or nowhere (0x0071B800, 0x004CB750, 0x005D8C90, 0x004C6FB0). The two landed callers of 0x004C7820 outside the kit, 0x007A69F0 and 0x007E8590, use the real name already, as do the three callers of 0x00843610 outside the kit. One landed caller is left: 0x007275C0 calls 0x007222F0 with the global class name `CMeshMorphSet`.
- **Other rows that still hold a wrong table named here** (measured on the objects of all rows that store the table, at 62c3b91dd7). 0x01265B34 `CTCAppearanceMorphBase`: 0x00727580, the constructor of `CTCSimpleAppearanceMorph`, names it, 5 functions of 30. 0x0125A170 `CAGraphicAppearanceComponent`: too short or with a placeholder in 0x00727B40, 0x00728000, 0x00753170, 0x00753290, 0x0077C3E0, 0x0077C7E0, 0x007A66A0 and 0x007E14C0; the other 15 outside rows have it right. 0x0125A26C `CIntelligentPointer<NParticleEngine::CParticleEmitter>`: 0x00654893, 0x00654DAF and 0x00655318 have the placeholder `v00` in slot 0, 0x006DFF30 writes it under the made-up name `CIntelligentPointerEmitter`; the other six outside rows have it right. The pick-any tables 0x0122F598 `CEnginePrimitiveHandle` and 0x01238C6C `CIntelligentPointer<CThing>` stand in several hundred rows; A's list has their wrong ones.
- **One copy that differs from its home and stood there before:** 0x006A3950 (`vector<CThingGraphicArgPasser>::_M_insert_overflow`), in use in 0x0079D360, 284 bytes against 282. Open work.

- The table 0x0126AE78 of `CTCGraphicAppearanceSprite`: 0x0077C3E0, 0x0077C440 and 0x0077C7E0 write it wrong (1, 5 and 1 functions); they are not in this kit.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?_M_insert_overflow@?$vector@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@IAEXPAUCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@ABU345@ABU__false_type@2@I_N@Z` | 0x006A3950 | 1: 0x0079D360 | 0x0079D360 |

## Landing
- Queue subject: `land: class tables of the hero morph, talk, bullet time, sound atmosphere and more action-use components (C_CTCTAB_4)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and the functions that the tables name get their real names. No function changes a byte; every table was read against Fable.exe.`
