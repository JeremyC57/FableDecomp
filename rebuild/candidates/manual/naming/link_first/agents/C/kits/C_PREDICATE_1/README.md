# C_PREDICATE_1: the nested script predicates of the empty personal script in one unit, 17 rows

Account C link-first kit, from the open tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Scaffolding, not retail:** the file of 0x00EF5FF0 includes the file of 0x00E1ED50 by its repository path. In the original both scripts are separate headers of one .cpp. The linked program does not need it: every function has its home in a row.
- **Scaffolding, not retail:** the two helpers ReferenceBanditWalker and ReferenceCinemaMan in an unnamed namespace, each marked. They stand for the registration that takes the address of Alloc; nothing calls them.
- **Eight rows are in the kit without any edit**, only because the shared header changes the text they are compiled from: 0x00EF0090 0x00EF1B70 0x00EF1F90 0x00EF3F00 0x00EF4320 0x00EF4B40 0x00EF5CB0 0x00EF87D0.
- **Two rows change their selection** to pick-any: 0x00EF1C10 and 0x00EF2030.

## 1. What changes

17 rows. No function takes another name. Shared headers: 1 edited, 0 new; see below.


**Not a plain rename.** 0x00EF6F40, 0x00EF6FE0 and 0x00EF7060 wrote CPredicate_And (0x00EF6FE0 also CIsThingAlive) as a class of its own with one virtual function: the tables 0x012F6628, 0x012F6780 and 0x012F678C had one slot of three. 0x00EF1C10, 0x00EF1C30, 0x00EF2030 and 0x00EF2050 each had the whole entity class of their own and a second, strong Alloc.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C8C | `CScriptThing` | 79 | 79 | 0, 1 | 79 | 0, 1 | 16 rows |
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | 2 | 0 | 2 | 0 | 0x00EF3F00 0x00EF4B40 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 0x00EF87D0 |
| 0x01260EF4 | `CScriptGameResourceObjectMovieBase` | 2 | - | - | 2 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 30 | 0, 1 | 30 | 0, 1 | 0x00EF3F00 0x00EF4B40 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 0x00EF87D0 |
| 0x012C2EEC | `?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@` | 5 | - | - | 5 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012C2FF4 | `NScript::CPredicateBase` | 3 | 3 | 0 | 3 | 0 | 10 rows |
| 0x012C3224 | `CEntityScriptBase` | 7 | 7 | 0 | 7 | 0 | 12 rows |
| 0x012C32F0 | `NScript::CIsThingAlive` | 3 | 1, 3 | 0, 1 | 3 | 0 | 0x00EF4320 0x00EF5840 0x00EF5CB0 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 0x00EF87D0 |
| 0x012E12E0 | `NScript::CQR_EscortTraderScript` | 5 | - | - | 5 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012E151C | `NScript::CQR_EscortTraderScript::CTraderToEscort` | 7 | - | - | 7 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012E1554 | `NScript::CQR_EscortTraderScript::CAttackingBandit` | 7 | - | - | 7 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012E1B70 | `?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript` | 3 | 1, 3 | 0, 1 | 3 | 0 | 0x00EF5840 0x00EF5CB0 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 0x00EF87D0 |
| 0x012F60F0 | `NScript::CPersonalScript_EmptyScript::CBanditWalker` | 7 | 7 | 0 | 7 | 0 | 0x00EF1B70 0x00EF1C10 0x00EF1C30 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012F6188 | `NScript::CPersonalScript_EmptyScript::CCinemaMan` | 7 | 7 | 0 | 7 | 0 | 0x00EF1F90 0x00EF2030 0x00EF2050 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012F6628 | `?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 1, 3 | 0, 1 | 3 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 0x00EF87D0 |
| 0x012F6780 | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 1, 3 | 0, 1 | 3 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012F678C | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 1, 3 | 0, 1 | 3 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |
| 0x012F6798 | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 3 | 0 | 3 | 0 | 0x00EF5840 0x00EF5FF0 0x00EF6F40 0x00EF6FE0 0x00EF7060 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00EF1C10 | CBanditWalker CPersonalScript_EmptyScript | none |
| 0x00EF1C30 | CBanditWalker CPersonalScript_EmptyScript | none |
| 0x00EF2030 | CCinemaMan CPersonalScript_EmptyScript | none |
| 0x00EF2050 | CCinemaMan CPersonalScript_EmptyScript | none |
| 0x00EF6F40 | CPredicate_And | none |
| 0x00EF6FE0 | CIsThingAlive CPredicate_And | none |
| 0x00EF7060 | CPredicate_And | none |

**The two tables above with wrong slots now** (0x01238C8C, 0x0127094C) are those of the unedited rows 0x00EF4320 and 0x00EF4B40, as at HEAD: slot 0 there is the wrong deleting destructor named under Copies.

**The unit.** VC7.1 compiles the shared predicate functions in the order in which real functions ask for them, and that order decides their bytes. In Fable.exe the first caller of ~CIsThingAlive 0x00E241B0 is CTraderToEscort::Main 0x00E20600. So the file of 0x00EF5FF0 includes the landed file of 0x00E1ED50 first and has CBanditWalker::Main and CCinemaMan::Main behind it. FableWin.pdb has all of them in register_scripts.obj. 0x00EF5840, 0x00EF6F40, 0x00EF6FE0 and 0x00EF7060 are thin rows of this file. No flag and no explicit instantiation.

**Nothing leaks from the included file.** Only FABLE_ switches stay defined behind it, and neither engine/CPersonalScript_EmptyScript.h nor engine/CEmptyData.h reads one of them.

**Header: engine/CPersonalScript_EmptyScript.h, two changes.**

- CBanditWalker stands before CCinemaMan. FableWin.pdb (jonathan_test_scripts.hpp) has CBanditWalker::Main on lines 767-785 and CCinemaMan::Main on lines 845-893.
- GetParentScript has its body inside the two classes, under the two factory switches that are there already. FableWin.pdb has it on line 762 (CBanditWalker) and line 840 (CCinemaMan), the lines of the classes themselves and of their Alloc. Without the switch the text is HEAD's. The assert lines keep their numbers.

**Readers of the header.** 19 sources include it. Each was compiled at one path with HEAD's header and with the kit's; the time stamp is left out of the comparison.

- 15 objects are byte for byte the same. Six of them are kit rows without an edit: 0x00EF0090 0x00EF3F00 0x00EF4320 0x00EF4B40 0x00EF5CB0 0x00EF87D0.
- 0x00EF1B70 and 0x00EF1F90 keep HEAD's source and test too. Their objects gain one pick-any function, GetParentScript (4 bytes); nothing else changes.
- 0x00EF5840 and 0x00EF5FF0 are edited rows of the kit.

**Two double definitions of Alloc end.** 0x00EF1C10 and 0x00EF1C30 (CBanditWalker), 0x00EF2030 and 0x00EF2050 (CCinemaMan) defined Alloc a second time, strong, beside the pick-any homes 0x00EF1B70 and 0x00EF1F90 (DOUBLE_DEFS_2026-12-23.tsv). They are thin rows of those two files now.

**Selection.** 0x00EF1C10 and 0x00EF2030 go from strong to pick-any (HOME_CHANGE.tsv, header lines above). No other row changes its selection.

**Copies: 485 equal to their homes, 7 differ as at HEAD, 0 new.** Gone against HEAD are the wrong deleting destructor of CIsThingAlive 0x00CDF160 (30 bytes for 45) in 0x00EF5840, 0x00EF5FF0, 0x00EF6F40 and 0x00EF7060, and the one of the three-term CPredicate_And 0x00EF5B80 (75 for 53) in 0x00EF5FF0. The seven that stay stand in four unedited rows, and their objects are HEAD's. They are open work:

| Row | Home | Function | Bytes, home and copy |
|---|---|---|---|
| 0x00EF4320 | 0x004AB170 | `??_GCScriptThing@@UAEPAXI@Z` | 87, 30 |
| 0x00EF4320 | 0x00CDF160 | `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 45, 30 |
| 0x00EF4B40 | 0x00EF7AB0 | `??1CIsThingConscious@NScript@@UAE@XZ` | 84, 25 |
| 0x00EF4B40 | 0x007E7520 | `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 87, 30 |
| 0x00EF5CB0 | 0x00CDF160 | `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 45, 30 |
| 0x00EF87D0 | 0x00CDF160 | `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 45, 30 |
| 0x00EF87D0 | 0x00EF5B80 | `??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z` | 53, 75 |

**Functions without a home on record.** The unit's object has 106 functions; 79 have a home. The other 27 are not used by anything in the object, so the link leaves them out. 23 of them stand in the landed object of 0x00E1ED50 with the same bytes.

| Function | Bytes | Used | In the object of 0x00E1ED50 |
|---|---|---|---|
| `??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z` | 25 | unused | yes, same bytes |
| `??0__false_type@std@@QAE@XZ` | 3 | unused | yes, same bytes |
| `??1?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAE@XZ` | 5 | unused | yes, same bytes |
| `??1?$CCountedPointer@VCScriptThing@@@@QAE@XZ` | 53 | unused | yes, same bytes |
| `??0?$allocator@VCCharString@@@std@@QAE@XZ` | 3 | unused | yes, same bytes |
| `??1?$allocator@VCCharString@@@std@@QAE@XZ` | 1 | unused | yes, same bytes |
| `??1?$_STLP_alloc_proxy@PAVCCharString@@V1@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ` | 1 | unused | yes, same bytes |
| `?deallocate@?$allocator@VCCharString@@@std@@QAEXPAVCCharString@@I@Z` | 18 | unused | yes, same bytes |
| `??0?$allocator@VCCharString@@@std@@QAE@ABV01@@Z` | 5 | unused | yes, same bytes |
| `??1?$_Vector_base@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ` | 14 | unused | yes, same bytes |
| `??0?$_STLP_alloc_proxy@PAVCCharString@@V1@V?$allocator@VCCharString@@@std@@@std@@QAE@ABV?$allocator@VCCharString@@@1@PAVCCharString@@@Z` | 11 | unused | yes, same bytes |
| `??$_Destroy@VCCharString@@@std@@YAXPAVCCharString@@@Z` | 9 | unused | yes, same bytes |
| `??0CEntityScriptBase@@QAE@AAVCGameScriptInterfaceBase@@ABVCScriptThing@@@Z` | 35 | unused | yes, same bytes |
| `??0CTraderToEscort@CQR_EscortTraderScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | 56 | unused | yes, same bytes |
| `??0CAttackingBandit@CQR_EscortTraderScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | 56 | unused | yes, same bytes |
| `?ReferenceTrader@?A0x@@YAP6I?AV?$CCountedPointer@VCEntityScriptBase@@@@AAVCQR_EscortTraderScript@NScript@@PAVCScriptDataBase@@ABVCScriptThing@@@ZXZ` | 6 | unused | yes, same bytes |
| `?ReferenceBandit@?A0x@@YAP6I?AV?$CCountedPointer@VCEntityScriptBase@@@@AAVCQR_EscortTraderScript@NScript@@PAVCScriptDataBase@@ABVCScriptThing@@@ZXZ` | 6 | unused | yes, same bytes |
| `??0CBanditWalker@CPersonalScript_EmptyScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | 56 | unused | no |
| `??0CCinemaMan@CPersonalScript_EmptyScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | 56 | unused | no |
| `?ReferenceBanditWalker@?A0x@@YAP6I?AV?$CCountedPointer@VCEntityScriptBase@@@@AAVCPersonalScript_EmptyScript@NScript@@PAVCScriptDataBase@@ABVCScriptThing@@@ZXZ` | 6 | unused | no |
| `?ReferenceCinemaMan@?A0x@@YAP6I?AV?$CCountedPointer@VCEntityScriptBase@@@@AAVCPersonalScript_EmptyScript@NScript@@PAVCScriptDataBase@@ABVCScriptThing@@@ZXZ` | 6 | unused | no |
| `??0?$_Vector_base@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@ABV?$allocator@VCCharString@@@1@@Z` | 15 | unused | yes, same bytes |
| `??$__destroy_aux@PAVCCharString@@@std@@YAXPAVCCharString@@0ABU__false_type@0@@Z` | 33 | unused | yes, same bytes |
| `??$__destroy@PAVCCharString@@V1@@std@@YAXPAVCCharString@@00@Z` | 33 | unused | yes, same bytes |
| `??_F?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` | 11 | unused | yes, same bytes |
| `??$_Destroy@PAVCCharString@@@std@@YAXPAVCCharString@@0@Z` | 33 | unused | yes, same bytes |
| `?ReferenceEscort@?A0x@@YAP6IPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@ZXZ` | 6 | unused | yes, same bytes |

**Tests.** Seven new tests, each linked with the object of its row.

- **The three copy constructors.** A filled predicate is copied: every thing is copied once and shares the object of its source, and every level and every term has the table of its class. Through the table of each level, slot 0 asks the terms from left to right and stops at the first one that is not alive, slot 1 makes a copy of its own, with and without memory, and slot 2 ends what stands there, with and without the free, for the last holder of an object and for another one. 72 controls, each with one error in a shared class: all are caught, 70 by a failed check and 2 by a crash of the test (`P1` and `P2` in the wrong order, in 0x00EF6FE0 and 0x00EF7060).
- **The four thin rows of Alloc.** GetParentScript returns the script the entity refers to at +0x14 and changes nothing. The deleting destructor ends the base part once, frees the entity after that and only when bit 0 of the flags is set. 24 controls, all caught by a failed check. HEAD's tests of 0x00EF1C10 and 0x00EF2030 were empty; those of 0x00EF1C30 and 0x00EF2050 ran a stand-in of another class. The pass lines are the ones in the catalog, which is why two of them name CLandscapeBackgroundPatch.

The tests of 0x00EF5840 and 0x00EF5FF0 are HEAD's without one line each: their own body of GetParentScript, which the header has now. The other eight tests are HEAD's.

**Comments.** The heads of the three constructors said that the class names come from an operator&& at 0x00C1C810. That address is the constructor of PKCCriticalSection; the names are those of FableWin.pdb and Ego_d.pdb. The notes on classes of their own in the four thin rows of Alloc are gone with the classes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00EF6F40, 0x00EF6FE0, 0x00EF7060; wrong as at HEAD in 0x00EF4320, 0x00EF4B40.
- Slot names against the homes: all 2015 slots of the 24 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00EF4320: `??_GCScriptThing@@UAEPAXI@Z` (home 0x004AB170, 30 bytes)
  - 0x00EF4320: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00EF4B40: `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` (home 0x007E7520, 30 bytes)
  - 0x00EF5CB0: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00EF87D0: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00EF87D0: `??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z` (home 0x00EF5B80, 75 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??1CIsThingConscious@NScript@@UAE@XZ` (home 0x00EF7AB0) in 0x00EF4B40

## 3. Open work

- The seven copies that differ from their homes as at HEAD, in 0x00EF4320, 0x00EF4B40, 0x00EF5CB0 and 0x00EF87D0.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 17.
- Behaviour tests (`logs/kit_tests.log`): 17 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 17 rows pass, 0 stop.
- Call targets (step 4c): C_PREDICATE_1: 773 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PREDICATE_1: 17 rows read, 89 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 17 row objects, 0 clashes; 12 new self names, 50 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PREDICATE_1 renamed homes 8 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 9 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 507 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00EF1C10, 0x00EF2030, go from strong to pick-any: 2 with the reason in HOME_CHANGE.tsv (0x00EF1C10, 0x00EF2030).
- Full gate, all steps, on this stage: GATES_PASS on 7ebcd26961 (`logs/land_check.log`).

## Landing

- Queue subject: land: the nested script predicates come from the real script functions that use them (17 rows)
- Body: The copy constructors of NScript::CPredicate_And with three, four and five terms had class templates of their own with one empty virtual function. They come out of CCinemaMan::Main now, the only function of Fable.exe that builds predicates of five and six terms, in one unit with CBanditWalker::Main. CBanditWalker stands before CCinemaMan in the shared header, as FableWin.pdb has them, and GetParentScript of the two classes is inline there. That ends two double definitions of Alloc and takes away five wrong copies.
