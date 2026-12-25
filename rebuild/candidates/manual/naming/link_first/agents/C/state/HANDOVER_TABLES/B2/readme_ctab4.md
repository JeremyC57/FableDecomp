# C_CTCTAB_4: class tables of more action-use components, CTCHeroMorph, CTCTalk, CTCBulletTime, CTCSoundAtmosphere, the experience orb and the fading static mesh

Account C kit (inputs by builder CB3, finished on C's second machine), from A's list of wrong class tables (`agents/A/table_sweep_2026-12-24`, component classes). 61 rows, 19 headers (11 of `engine/` changed, 8 new). No compiler flag changes. The sources come from the table tool of account C and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**On top: rows that are not the plain pattern**

- **The home 0x004C6FB0 goes from strong to pick-any** (`HOME_CHANGE.tsv`; the row came from A). It is the constructor of `NTCMessages::CMessageBase`. The class records in Ego_r.pdb and in FableWin.pdb both mark it as compiler-generated, so the compiler wrote it and a strong home was never right. Fable.exe calls it nowhere and has it in line in 0x0071E130. The object of 0x0071E130 holds a copy now that its message class has its real base class, and 0x004C6FB0 is a thin row of that file. The census of all rows finds no other object that defines it. Its body stands written out in `engine/NTCMessages_CMessageBase.h`, which has landed already, so that the copy has a name.
- **The home 0x0071B800 goes from strong to pick-any too** (`HOME_CHANGE.tsv`). It is the constructor of `NTCMessages::CMessageOnMorphChanged`; its landed class stood in the global namespace and wrote the table 0x01265BB0 one function short. The constructor is written in the class: FableWin.pdb has it in tc_hero_appearance.obj directly behind its first user `DoMorphUpdate`, Fable.exe has it in line in 0x0071E130 (`inline_places.py`: FOUND) and holds no reference to its address, and Ego_r.pdb has no copy of it. The row is a thin row of 0x0071E130. Its line in `descriptive_names.tsv` goes, because the name stands in FableWin.pdb (`DESCRIPTIVE.tsv`).
- **The homes 0x004CB750 and 0x005D8C90 go from strong to pick-any in the same way** (`HOME_CHANGE.tsv`). They are the constructors of `NTCMessages::CMessageClearPrimitives` and `NTCMessages::CMessageOnPickup`; their landed classes stood in the global namespace and wrote the tables 0x01239A8C and 0x012554E0 under global names. Both constructors are written in the class (both PDBs mark them as the programmer's, not the compiler's): FableWin.pdb has each directly behind its first user, `CThing::SetInLimbo` in thing.obj and `CTCInventoryItem::AddToInventory` in tc_inventory_item.obj, Fable.exe has them in line in 0x004C8CF0 and 0x005D8D50 (`inline_places.py`: FOUND) and holds no reference to their addresses, and Ego_r.pdb has no copy of either. The rows are thin rows of 0x004C8CF0 and 0x005D8D50. Their two lines in `descriptive_names.tsv` go; they said that no PDB has the name, but FableWin.pdb has it.
- **Homes get their real names**, because a table slot or a call names them: 0x0071E130 `CTCHeroMorph::DoMorphUpdate`, 0x007EDCD0 `CTCCarriedActionUseFish::OnActionUseInHand`, 0x0071B800, 0x004CB750 and 0x005D8C90 (above), 0x004C7820 `CThing::SendMessageW(const NTCMessages::CMessageBase&)` with the callers 0x004C8CF0 and 0x005D8D50, and the deleting destructors 0x007223B0 `CTCHeroMorph`, 0x0071EE50 `NTCMessages::CMessageOnMorphChanged`, 0x004C7000 `NTCMessages::CMessageBase`, 0x0079DC90 `CTCBulletTime`, 0x0071EE30 `CTCAppearanceMorphBase`, 0x004CB780 `NTCMessages::CMessageClearPrimitives` and 0x005D9F50 `NTCMessages::CMessageOnPickup`. The seven deleting destructors are thin rows of the file that stores the class table, so VC7.1 writes them as pick-any copies, which is their nature.
- **Strong constructors in the objects of deleting destructors.** A thin row's object is the object of its file, so 16 deleting destructors (for example 0x004DC082) hold the strong constructor of their file, where they had a pick-any copy before (Option S).
- **0x004C7820, 0x004C8CF0 and 0x007EDDF0 are written on the shared classes.** 0x007EDDF0 had the same wrong class name for the action 0x00843610 as 0x007EDCD0. 0x005D8D50 changes only its message class and the call; its models of the thing and the inventory stay as they were.
- **0x007EDCD0 is written on the shared classes.** It had local models of six classes. The action that it gives a user at a wall mount is `CCreatureAction_UseWallMount` 0x00843610 (class table 0x0127498C), as in `OnActionUse` 0x007EDBE0; its old text named it after `CCreatureAction_DeclarePlayerACriminal`.
- **Global table names leave four objects.** 0x0071E130 wrote the table 0x01265BB0 under the global name `CMessageOnMorphChanged`; it writes it as `NTCMessages::CMessageOnMorphChanged` now, the name in Fable.exe's type descriptor (`VT_GONE.tsv`). The same holds for 0x0071B800, and for 0x004CB750 (0x01239A8C) and 0x005D8C90 (0x012554E0).
- **Two pointer copies compiled for size.** 0x0079D110 and 0x0079D360 held copies of the constructor 0x00655318 and the deleting destructor 0x006548A5 of `CIntelligentPointer<NParticleEngine::CParticleEmitter>` compiled for speed; their homes are compiled for size. Both files write the constructor out under the size setting now (marked as scaffolding), and the copies equal their homes. In 0x0079D360 the landed switch `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` does the same for 0x00485033 and 0x0048550C.
- **Constructor and destructor in one file.** 0x00779CA0 `CTCDExperienceOrb` and 0x0077BE40 `CTCGraphicAppearanceStaticMeshFadeOutOnProximity` hold both functions of their class; the destructors 0x00779CD0 and 0x0077BE80 and the deleting destructors 0x0077ACE0 and 0x0077C2A0 are thin rows of them. Fable.exe has the destructor in line in the deleting destructor of these classes, and VC7.1 only does that when it sees the destructor's body in the file that stores the class table.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) with functions of the base class, with placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class takes its virtual functions from a shared header, as the class record in FableWin.pdb has them (one PDB; order, access and names; the names stand in Ego_r.pdb too where it has the class). Declarations only.

HDRTABLE

The changed headers read as before with the switches off: the preprocessed text of all 153 rows that reach them, and of their tests, is the same.

- **New headers.** `CTCActionUsePickUp`, `CTCActionUsePutInInventory`, `CTCActionUseSearch`, `CTCActionUseStartExtrapolationMorph`, `CTCActionUseSwitch`, `CTCCarriedActionUseDropGenericBox`, `CTCCarriedActionUseGiveBeer` and `CTCCarriedActionUseLamp` had none. Base class and virtual functions are those of FableWin.pdb's class record, the members those of Ego_r.pdb.

**Row that keeps a class of its own (1).** 0x0079D110 `CTCBulletTime::~CTCBulletTime`: its base class is the shared `CTCBase` and the class declares every virtual function as FableWin.pdb has it; the table is right. The members stay local, because this function expands the release of each member and the row's text models exactly that.

VTTABLE

**Effect, measured on the objects before and after** (every section except debug data)

EFFECTTEXT

**Tests.** 25 tests change. 24 of them were models of the function in the test itself, or printed PASS without a check (0x004C7000, 0x004CB780, 0x005D9F50); they run the row's own function from the row's object now, the deleting destructors through slot 0 of the class table. The one of 0x0079D360 supplies all virtual functions of the class, to link. Control: in twelve sources one mistake each was made; a changed test found every one. The other 36 rows keep a test that is a model of the function and never sees the row's object; for them the own function's bytes and the class tables are the proof.

**Records.** `LABELS.tsv`: the names of 0x0071E130 and 0x007EDCD0. `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: these names and the namespace of the three message constructors. `DESCRIPTIVE.tsv`: three lines go, 0x0071B800, 0x004CB750 and 0x005D8C90.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: STEP6.
- Includers with the switches off: INCLTEXT
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- A's list of wrong class tables: 24 tables closed, the 22 component tables, 0x01239A8C (0x004C8CF0) and 0x01265BB0 (0x0071B800).
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- **Callers outside the kit** (`OPEN_CALLERS.tsv`; every call site in Fable.exe read). Fable.exe calls none of the renamed homes directly except 0x004C7820: each of the others stands in one slot of one class table, or nowhere (0x0071B800, 0x004CB750, 0x005D8C90, 0x004C6FB0). The two landed callers of 0x004C7820 outside the kit, 0x007A69F0 and 0x007E8590, use the real name already, as do the three callers of 0x00843610 outside the kit. One landed caller is left: 0x007275C0 calls 0x007222F0 with the global class name `CMeshMorphSet`.
- **Other rows that still hold a short table named here** (list of A, base 17bd819faf): 0x01265B34 `CTCAppearanceMorphBase` in 0x00727580; 0x0125A170 `CAGraphicAppearanceComponent`: 0x00727B40, 0x00728000, 0x00753170, 0x00753290, 0x0077C3E0, 0x0077C7E0, 0x007A66A0, 0x007E14C0.
- **One copy that differs from its home and stood there before:** 0x006A3950 (`vector<CThingGraphicArgPasser>::_M_insert_overflow`), in use in 0x0079D360, 284 bytes against 282. Open work.

- The table 0x0126AE78 of `CTCGraphicAppearanceSprite`: LEFTSPRITE
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the hero morph, talk, bullet time, sound atmosphere and more action-use components (C_CTCTAB_4)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and the functions that the tables name get their real names. No function changes a byte; every table was read against Fable.exe.`
