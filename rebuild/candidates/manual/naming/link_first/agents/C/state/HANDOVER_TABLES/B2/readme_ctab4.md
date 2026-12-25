# C_CTCTAB_4: class tables of more action-use components, CTCHeroMorph, CTCTalk, CTCBulletTime, CTCSoundAtmosphere, the experience orb and the fading static mesh

Account C kit (builder CB3), from A's list of wrong class tables (`agents/A/table_sweep_2026-12-24`, component classes). 49 rows, 19 headers (11 of `engine/` changed, 8 new). No compiler flag changes. The sources come from the table tool of account C and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**On top: rows that are not the plain pattern**

- **The home 0x004C6FB0 goes from strong to pick-any** (`HOME_CHANGE.tsv`; the row came from A). It is the constructor of `NTCMessages::CMessageBase`. The class records in Ego_r.pdb and in FableWin.pdb both mark it as compiler-generated, so the compiler wrote it and a strong home was never right. Fable.exe calls it nowhere and has it in line in 0x0071E130. The object of 0x0071E130 holds a copy now that its message class has its real base class, and 0x004C6FB0 is a thin row of that file. CENSUSTEXT Its body stands written out in `engine/NTCMessages_CMessageBase.h`, which has landed already, so that the copy has a name.
- **Four homes outside the tables get their real names**, because a table slot names them: 0x0071E130 `CTCHeroMorph::DoMorphUpdate`, 0x007223B0 the deleting destructor of `CTCHeroMorph`, 0x0071EE50 the deleting destructor of `NTCMessages::CMessageOnMorphChanged`, 0x007EDCD0 `CTCCarriedActionUseFish::OnActionUseInHand`.
- **0x007EDCD0 is written on the shared classes.** It had local models of six classes. The action that it gives a user at a wall mount is `CCreatureAction_UseWallMount` 0x00843610 (class table 0x0127498C), as in `OnActionUse` 0x007EDBE0; its old text named it after `CCreatureAction_DeclarePlayerACriminal`.
- **One table name leaves an object.** 0x0071E130 wrote the table 0x01265BB0 under the global name `CMessageOnMorphChanged`; it writes it as `NTCMessages::CMessageOnMorphChanged` now, the name in Fable.exe's type descriptor (`VT_GONE.tsv`).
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

**Tests.** One test changes, 0x0079D360. The class table in the row's object refers to every virtual function of `CTCBulletTime` now, so the test supplies them to link. What it checks is the same.

**Records.** `LABELS.tsv` and `MANIFEST_RELABEL.tsv`: the names of 0x0071E130 and 0x007EDCD0.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: STEP6.
- Includers with the switches off: INCLTEXT
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- A's list of wrong class tables: 22 tables closed.
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- **Behaviour tests.** Most tests of these rows check a model of the function that stands in the test itself, not the row's object. They pass, but they do not prove the new text; the own function's bytes and the class tables do.
- **Three deleting destructors that the tables name in slot 0 have landed under made-up names:** 0x004C7000 (`NTCMessages::CMessageBase`), 0x0079DC90 (`CTCBulletTime`), 0x0071EE30 (`CTCAppearanceMorphBase`). The kit's own copies carry the real names and equal Fable.exe; the three rows wait for a name kit.
- **0x0071B800**, the constructor of `NTCMessages::CMessageOnMorphChanged`, has landed under a global class name and still writes the table 0x01265BB0 one function short: B800TEXT
- **Callers outside the kit** (`OPEN_CALLERS.tsv`; every call site in Fable.exe read). Fable.exe calls none of the renamed homes 0x0071E130, 0x007223B0, 0x0071EE50 and 0x007EDCD0 directly: each stands in one slot of one class table only. Four landed callers still use another name for a function whose name the kit corrects in its own rows: 0x007EDDF0 for 0x00843610, 0x005D8D50 and 0x004C8CF0 for 0x004C7820, 0x007275C0 for 0x007222F0. The home 0x004C7820 itself has landed as `CThing::SendMessageW(CMessage*)`; the PDB name takes `const NTCMessages::CMessageBase&`.
- **Other rows that still hold a short table named here** (list of A, base 17bd819faf): 0x01265B34 `CTCAppearanceMorphBase` in 0x00727580; 0x0125A170 `CAGraphicAppearanceComponent`: 0x00727B40, 0x00728000, 0x00753170, 0x00753290, 0x0077C3E0, 0x0077C7E0, 0x007A66A0, 0x007E14C0.
- **Copies that differ from their home and stood there before**, unchanged by the kit. In use: 0x006548A5 (deleting destructor of `CIntelligentPointer<NParticleEngine::CParticleEmitter>`) in 0x0079D110 and 0x0079D360; 0x006A3950 (`vector<CThingGraphicArgPasser>::_M_insert_overflow`) in 0x0079D360. Not in use: 0x00655318 in both rows, 0x00485033 and 0x0048550C in 0x0079D360. Open work. Eleven other differing copies that the rows held before are gone; none is new.

- The table 0x0126AE78 of `CTCGraphicAppearanceSprite`: LEFTSPRITE
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the hero morph, talk, bullet time, sound atmosphere and more action-use components (C_CTCTAB_4)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and the functions that the tables name get their real names. No function changes a byte; every table was read against Fable.exe.`
