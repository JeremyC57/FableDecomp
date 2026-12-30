# C_NIPT2_2 (with C_NIPT2_3): 83 rows with CIntelligentPointer members use the shared classes; 18 rows get other names

Account C link-first kit, 83 rows, small switches in 11 shared headers and one new shared header. No function of these rows changes its bytes. Drafts of the combined order (lane 1); the kit holds the orders C_NIPT2_2 and C_NIPT2_3, because both change 0x0080B4F0 and its family.

**On top.**

- **Open work: 15 of the 83 tests do not run the object of their row.** 14 are the `std::sort` rows 0x00805FE0 0x00806910 0x00806990 0x00807320 0x00807520 0x008081B0 0x00808230 0x00808950 0x00809650 0x00809700 0x00809F30 0x0080A240 0x0080AF70 0x0080B4F0: their tests take in the unit and call its template, because the comparison class stands in an unnamed namespace and no other object can name it. One is 0x007A1B20: its test holds a copy of the function (MODEL_TESTS.tsv); in this kit only a copy of another function changed in its object.
- **C_NIPT2_1 and C_NTEXT_9 landed before this kit.** Its texts start from their texts and names; 0x0095AA60 uses the switch `FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_FINDHITEVENT` that came with C_NTEXT_9.
- **Three rows changed at HEAD while the kit was made:** 0x0079F910, 0x0084B1C0 and 0x008ABC90 have the shared pointer class there since 29 December, but still a made-up class around it. The kit puts the real class and the real name in its place; nothing of the change at HEAD is lost.
- **Seven rows came in that the orders do not name as rows:** 0x006E8BD0, the caller of 0x006E8B60, whose name changes here; 0x006EBEE0, the one caller of 0x006F17A0 inside the class, because it called 0x006F17A0 by a name with another parameter type; 0x00806990 and 0x00808950, because they belong to the unit of 0x0080B4F0; 0x008771A0 and 0x00877840, because they stand in one file with 0x00877C40; 0x008BD610, the home of an inline member that 0x008B9C90 expands.
- **16 rows of the orders are not here.** 0x0078E700 0x0078F4D0 0x00792430 0x00793C00 0x00797890 0x008F5060 0x008F5220 0x008F5490 0x00962C10 0x00963640 0x00965320 0x0096C2E0 0x0096F770 0x00970190 0x0097B900 0x00911630: C_NIPT2_1 has them, or HEAD has the shared form already and nothing is left to do. 0x00962C10 is one of the second kind: C_GETSUBDEF_1 landed it on the shared classes, its bytes, targets and copies are right. Only its comment gives a wrong length (309; Fable.exe has 313). 0x00911630 landed on the shared classes on 29 December.
- **`std::sort` and its 13 helpers are one text now.** 0x0080B4F0 instantiates `std::sort` with the random comparison; 0x00805FE0 0x00806910 0x00806990 0x00807320 0x00807520 0x008081B0 0x00808230 0x00808950 0x00809650 0x00809700 0x00809F30 0x0080A240 0x0080AF70 take in its file. HEAD had 14 texts with own templates, structs `SElement8` and `SCompare` and made-up names (`IntrosortLoop_0080af70`). The object holds seven more functions of this family; each of them equals the function of Fable.exe at 0x00805BD0 (the comparison), 0x00807C20 (`__unguarded_insertion_sort`), 0x00808400 (`__pop_heap_aux`), 0x00808B90 (`make_heap`), 0x00808C80 (`pop_heap`), 0x0080A7E0 (`__final_insertion_sort`) and 0x0080A8F0 (`partial_sort`). No row has these seven addresses; they can become rows later without a new text.
- **13 of the 14 names of this family stand in no PDB.** The debug builds use another library, whose functions have other names. `sort_heap` has its name in FableWin.pdb, and all have the comparison class `CDoNotUseBinaryPredicate`, a class in an unnamed namespace, as in the PDBs (`struct` at HEAD). The 13 names are STLport's, with a line each in DESCRIPTIVE.tsv. The number in `?A0x...` comes from the path of a file, so the `// Leaf:` lines stop before it.
- **All 14 are compiled with /Gr now:** caller and helper then have one calling convention (0x00807520 had the option already).
- **Three functions of `cm_helper_functions.cpp` are one text now:** `CTools::IsLineOfSight` 0x00877840 and 0x00877C40 and `CTools::GetThingPointIntersectionFromTo` 0x008771A0, as ordinary functions in the order of that file (line records of FableWin.pdb). 0x00877C40 holds the text, the other two take it in. HEAD had two `noinline` stand-ins with other parameters in 0x00877C40. Without the bodies the row has 228 bytes instead of 215: VC7.1 must see that the local vector does not escape.
- **0x0080F5E0 keeps the statement of HEAD** `GetSubDef(&effects) && effects->GetEffectFromString(...)`. With two nested `if` the row has 634 bytes instead of 650.
- **Nine homes go from strong to pick-any:** 0x005ED440 0x006F17A0 0x0074D0D0 0x007898A3 0x0084B1C0 0x0085AB00 0x008ABC90 0x008BD610 0x0091C080. FableWin.pdb has their lines in headers, so they were inline members. HOME_CHANGE.tsv has the header and line of each; account A has put all nine into the list of `home_change.py`.
- **Homes that go from strong to pick-any because they are instances of templates now** (step 7d: "template"): 0x00805FE0 0x00806910 0x00806990 0x00807320 0x00807520 0x0080B4F0. The other rows of the sort family are pick-any at HEAD. For 0x008081B0 the report finds no function under the name of HEAD's table in HEAD's object, so it does not measure it.
- **Nine helper functions are not retail,** one `Reference<Name>()` in the file of each inline home: 0x005ED440 0x006F17A0 0x0074D0D0 0x007898A3 0x0084B1C0 0x0085AB00 0x008ABC90 0x008BD610 0x0091C080. Each stands in an unnamed namespace, is never called, has a Fidelity line, and takes the address of the inline member; without it the compiler leaves the member out of the object. The form is that of 0x008CEB50 in C_NIPT2_1. Main has read the report of foreignsel.py on them.
- **Seven names stand in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb:** `CTCWillLightning::SetPItemRemoved` 0x008BD610 (at HEAD the row had this name already), `CTCCreatedEntity::SetPCreator` 0x005ED440, `CQuestManager::SetMostRecentValidUsedTarget` 0x0084B1C0, `CTCFlourishTarget::SetAttacker` 0x0085AB00, `CTCNymph::ClearReadyToAttackFlags` 0x0091C080, and in the headers `CThingManager::SetErrorFlag` and `CQuestManager::GetMostRecentValidUsedTarget`. The new header has three more of this kind: the constructor, `StatGetInterfaceType` and `StatGetClassTypeName`.
- **0x009428A0 is `StandAndTeach` and 0x00942820 is `CrouchAndTalk`,** each with a float. HEAD had `Teach` and `CrouchAndTalk` with a whole number.
- **Two local classes stay,** see the end. No shared header has them.
- **`engine/CTCMeshAutomaticEntityCreator.h` is new.** 0x0072DDB0 and 0x0072DF50 each defined the class with another part of its members. The header has the members and the access of the PDBs, no data (12 bytes, as in Ego_r.pdb and in `Alloc` 0x004D7B22) and no bodies but the one of `StatGetInterfaceType`. The other landed rows of this class still have their own definition; they are not touched.
- **0x007949F0 appends to the vector of the obstruction in place.** FableWin.pdb has an inline member for it, `SetThingToIgnoreObstruction` 0x007898A3. Written as that call the row has the same 193 bytes, but its object then holds an unused copy of the member with 66 bytes instead of 41 (also with the optimize pragma at three places). So the text of HEAD stays.

## What was wrong

The files of these rows defined 553 classes, structures and enums for themselves at HEAD, 420 of them under the name of a shared header, among them 123 definitions of a pointer class and its base. 2 definitions of 2 classes are left. The local pointer had made-up names (`CIntelligentPointerConstThing`, `CIntelligentPointerCreature`), so that the class tables in the objects, the callers and the functions they call did not meet. Six small setters stood under names like `AssignTarget_0079f910` of a class `CClass_0079f910`.

## What to read

- **New names of rows.** 18 rows have another name now: 15 have the name of the PDBs, and 0x00806990, 0x00807520 and 0x0080B4F0 have the name of STLport. For the others only the types in the name change.

| row | name now | was |
|---|---|---|
| 0x005ED440 | CTCCreatedEntity::SetPCreator | CClass_005ed440::AssignTarget_005ed440 |
| 0x006E8B60 | CDefendingCombatantInfo::CCombatRing::Reset | CCombatRing::Reset |
| 0x006E8BD0 | CDefendingCombatantInfo::CCombatWheel::ResetRings | CCombatWheel::ResetRings |
| 0x006E9140 | CDefendingCombatantInfo::CProng::SetBlocked | CProng::SetBlocked |
| 0x006EBEE0 | CDefendingCombatantInfo::CCombatRing::AssignAttackerToProng | CCombatRing::AssignAttackerToProng |
| 0x006F17A0 | CDefendingCombatantInfo::CProng::SetPOccupyingAttacker | CProng::SetPOccupyingAttacker (pointer) |
| 0x0074D0D0 | CTCGeneratedCreature::SetGenerator | CClass_0074d0d0::AssignTarget_0074d0d0 |
| 0x0079F910 | CTCWillLightning::SetTargetOverride | CClass_0079f910::AssignTarget_0079f910 |
| 0x0079FE90 | CTCWillLightning::CLightningBeam::Deactivate | CLightningBeam::Deactivate |
| 0x00805FE0 | std::__median | the same name, with a structure instead of the class |
| 0x00806910 | std::__unguarded_linear_insert | the same name, with a structure instead of the class |
| 0x00806990 | std::__push_heap | _Push_heap |
| 0x00807320 | std::__unguarded_insertion_sort_aux | the same name, with a structure instead of the class |
| 0x00807520 | std::__adjust_heap | _Adjust_heap |
| 0x008081B0 | std::__pop_heap | the same name, with a structure instead of the class |
| 0x00808230 | std::__make_heap | the same name, with a structure instead of the class |
| 0x00808950 | std::__unguarded_partition | the same name, with a structure instead of the class |
| 0x00809650 | std::__linear_insert | the same name, with a structure instead of the class |
| 0x00809700 | std::sort_heap | the same name, with a structure instead of the class |
| 0x00809F30 | std::__insertion_sort | the same name, with a structure instead of the class |
| 0x0080A240 | std::__partial_sort | the same name, with a structure instead of the class |
| 0x0080AF70 | std::__introsort_loop | the same name, with a structure instead of the class |
| 0x0080B4F0 | std::sort | Sort_SElement8_0080b4f0 |
| 0x0084B1C0 | CQuestManager::SetMostRecentValidUsedTarget | CClass_0084b1c0::AssignTarget_0084b1c0 |
| 0x0085AB00 | CTCFlourishTarget::SetAttacker | CClass_0085ab00::AssignTarget_0085ab00 |
| 0x008ABC90 | CTCTargetingPlayer::SetPTargetOnlyThing | CClass_008abc90::AssignTarget_008abc90 |
| 0x0091C080 | CTCNymph::ClearReadyToAttackFlags | CAIStateGroupWithBuilding_0091c080::Cleanup |
| 0x0092E890 | CAIStateGroup_MinionFindPersonalSpace::IsSpaceInvader | the same name, not const, with a pointer to CThing |
| 0x00942820 | CAIStateGroup_WorkAtSchool::CrouchAndTalk | CAIStateGroup_WorkAtSchool_Methods::CrouchAndTalk |
| 0x009428A0 | CAIStateGroup_WorkAtSchool::StandAndTeach | CAIStateGroup_WorkAtSchool_Methods::Teach |
| 0x009812C0 | CAIStateGroupBase::AIAction_SpeakAISpeechToTarget | the same name, with local pointer structures |

- **The setters** 0x005ED440 0x0074D0D0 0x0079F910 0x0084B1C0 0x0085AB00 0x008ABC90 are one line on their real class: the member takes the pointer or the reference.
- **What proves the class of three setters of the same form** (71 bytes, member at +0xC). Each has one or two callers in Fable.exe, no stored address, and the callers decide it:

| setter | call | caller (name in Ego_r.pdb and FableWin.pdb) | object in ecx |
|---|---|---|---|
| 0x005ED440 `CTCCreatedEntity::SetPCreator` | 0x0072DF12 | 0x0072DDB0 `CTCMeshAutomaticEntityCreator::CreateObject` | the component that the search for type 50 (`TCI_CREATED_ENTITY`) finds in the new thing |
| 0x005ED440 | 0x0072E0E6 | 0x0072DF50 `CTCMeshAutomaticEntityCreator::CreateBuilding` | the same search, type 50 |
| 0x0074D0D0 `CTCGeneratedCreature::SetGenerator` | 0x0074B181 | 0x0074AF50 `CTCCreatureGenerator::CreateCreaturesUndead` | the answer of `CThing::AddTC` for the class name "CTCGeneratedCreature" (0x0123AC80) |
| 0x0085AB00 `CTCFlourishTarget::SetAttacker` | 0x0085A1E3 | 0x00859EF0 `CCombatActionBase::OnAnimationLoaded` | the answer of `CThing::AddTC` for the class name "CTCFlourishTarget" (0x0123E388); before it `RemoveTC` 256 (`TCI_FLOURISH_TARGET`) |

- **Combat rings:** 0x006E8B60 0x006E8BD0 0x006E9140 0x006F17A0 0x006EBEE0 use `CDefendingCombatantInfo::CProng`, `CCombatRing` and `CCombatWheel` of the shared header.
- **AI states:** the 25 rows between 0x00911850 and 0x009859A0 use `CAIStateGroupBase`, the state classes and the brain of the shared headers.

## Shared headers

All switches are off by default; no layout changes. Main has read and accepted all diffs, the new header and the switch for 0x006E8BD0 among them.

| header | switch | rows that set it |
|---|---|---|
| engine/CAIStateGroup_HoverHornetQueen.h | FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_SETUPARENA | 0x0095B5A0 |
| engine/CAIStateGroup_OpinionReactionRoot.h | FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROTITLEUPDATES | 0x009857D0 0x009859A0 |
| engine/CDefendingCombatantInfo.h | FABLE_RETAIL_CCOMBATWHEEL_RESETRINGS | 0x006E8BD0 |
| engine/CDefendingCombatantInfo.h | FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_SETTERS | 0x006E9140 0x006EBEE0 0x006F17A0 |
| engine/CInputProcessZTarget.h | FABLE_RETAIL_CINPUTPROCESSZTARGET_DEACTIVATEZTARGET_ONE | 0x00688EB0 |
| engine/CQuestManager.h | FABLE_RETAIL_CQUESTMANAGER_SETMOSTRECENTVALIDUSEDTARGET | 0x0084B1C0 0x00891610 |
| engine/CTCCreatedEntity.h | FABLE_RETAIL_CTCCREATEDENTITY_SETPCREATOR_ROW | 0x005ED440 0x0072DDB0 0x0072DF50 |
| engine/CTCShop.h | FABLE_RETAIL_CTCSHOP_ADDSHOPPER | 0x00773DC0 |
| engine/CTCTargetingPlayer.h | FABLE_RETAIL_CTCTARGETINGPLAYER_SETPTARGETONLYTHING | 0x00899E10 0x00899E90 0x008ABC90 |
| engine/CTCWillLightning.h | FABLE_RETAIL_CTCWILLLIGHTNING_CAST_SETTERS | 0x008B9C90 0x008BD610 |
| engine/CTCWillLightning.h | FABLE_RETAIL_CTCWILLLIGHTNING_SETTARGETOVERRIDE | 0x0079F910 0x008B9C90 |
| engine/CThingManager.h | FABLE_RETAIL_CTHINGMANAGER_SETERRORFLAG | 0x0072DF50 |
| engine/NCreatureMode_CModeDragonFireBeam.h | FABLE_RETAIL_CMODEDRAGONFIREBEAM_STARTBEAMEFFECT | 0x008DB620 |

engine/CInputProcessZTarget.h is the text of C_ONE_08 word for word, so the order in which the two kits land does not matter.

`CAIStateGroup_HoverHornetQueenTakeDamage.h` holds the diff of C_NTEXT_9. `CQuestManager.h` is also changed by C_CPPFORM_1, `CTCShop.h` by C_NTEXT_10, `CTCTargetingPlayer.h` by C_NTEXT_9 and C_NIPT2_1; the parts fit side by side.

### Landed switches that act on the code

New in the row against HEAD, each measured by leaving it out. Switches without which the row does not compile only show a declaration and are not listed; 11 without any effect were taken out again. `FABLE_RETAIL_` is left out in front.

| switch | rows | without it |
|---|---|---|
| C2DBOXI_RADIUS_INITIALIZERS_FIRST | 0x0092E950 | the copy of 0x00434740 differs from its home |
| CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR | 0x0094CE60 | one function less in the object |
| CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY | 0x007CDD10 0x00961FB0 | the copy of 0x00485033 differs from its home (and 1 more) |
| CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE | 0x0078E820 0x00793D20 | 211 bytes, first difference at +0x4d |
| CINTELLIGENTPOINTER_COMPARE_NULL_INT | 0x00688EB0 | the inlined comparison is `operator!=(..., const CBaseObject*)`; FableWin.pdb has `operator!=(..., int)` for this pointer |
| CINTELLIGENTPOINTER_CTOR_OUTOFLINE | 0x0078839A 0x007898A3 | the copy of 0x004A96F0 differs from its home |
| CINTELLIGENTPOINTER_CTOR_OUTOFLINE | 0x00961E80 0x00961FB0 | 3 functions more in the object |
| CSCRIPTTHING_INLINE_DTOR | 0x00891610 | the copy of 0x004AB170 differs from its home |
| CTHINGAICREATURE_BUILDING_GETTERS_PASS26 | 0x009432C0 | 1198 bytes, first difference at +0x15 |
| CTHINGAICREATURE_BUILDING_GETTERS_PASS26 | 0x0094C850 | 163 bytes, first difference at +0xa |
| CTHINGAICREATURE_BUILDING_GETTERS_PASS26 | 0x00967650 | 316 bytes, first difference at +0x24 |
| CTHING_GETTC_EXPANDED | 0x00688EB0 0x0072DDB0 0x0072DF50 0x0078E820 0x007CDD10 0x0080F5E0 0x008DB620 0x008E9460 0x00929820 0x0092E890 0x009352C0 0x009432C0 0x0094DAC0 0x00952E80 0x00961E80 0x00961FB0 | one to four functions more in the object (`GetTC` and its helpers): the row itself is the same |
| CTHING_HASTC_FORCEINLINE | 0x007949F0 | the copy of 0x007890EA differs from its home |
| CVECTORMAP_INLINE_LOWERBOUND | 0x00952E80 | 352 bytes, first difference at +0x3 |
| GFRANDOM_OUTOFLINE | 0x009432C0 | 1214 bytes, first difference at +0x4d |
| SCORPION_KING_ACTIVATE_PASS30 | 0x007949F0 | the copy of 0x007890EA differs from its home |
| STLP_ADJUST_HEAP_BODY | 0x0080B4F0 | 2 functions fewer in the object |
| STLP_ASTAR_PUSHHEAP_PASS23 | 0x0080B4F0 | one function less in the object |
| STLP_ASTAR_REAL_PUSH_HEAP_PASS23 | 0x0080B4F0 | the unit does not compile without /Gr (its tests compile it so) |
| STLP_INSERTION_SORT_BODY | 0x0080B4F0 | 6 functions fewer in the object |
| STLP_INTROSORT_LOOP | 0x0080B4F0 | 12 functions fewer in the object |
| STLP_MAKE_HEAP_BODY | 0x0080B4F0 | one function less in the object |
| STLP_MAKE_HEAP_FRONT_BODY | 0x0080B4F0 | 2 functions fewer in the object |
| STLP_PARTIAL_SORT_BODY | 0x0080B4F0 | 6 functions fewer in the object |
| STLP_SORT_FASTCALL | 0x0080B4F0 | the function has another name (calling convention) |
| STLP_SORT_FASTCALL_BODY | 0x0080B4F0 | the function has another name (calling convention) |
| STLP_SORT_HEAP_BODY | 0x0080B4F0 | 3 functions fewer in the object |
| STLP_UNGUARDED_INSERTION_SORT_AUX_BODY | 0x0080B4F0 | one function less in the object |
| STLP_UNGUARDED_LINEAR_INSERT_BODY | 0x0080B4F0 | one function less in the object |
| STLP_VECTOR_OVERFLOW_OUTOFLINE | 0x0092E950 | the copy of 0x00725F10 differs from its home |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x0074AC80 | 163 bytes, first difference at +0x42; the copy of 0x006EF410 differs from its home (and 1 more) |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x00773DC0 | 134 bytes, first difference at +0x2c; the copy of 0x006EF410 differs from its home (and 1 more) |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x0078839A 0x007898A3 | the copy of 0x004A9730 differs from its home (and 3 more) |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x007949F0 | the copy of 0x004AC940 differs from its home |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x007CDD10 | 857 bytes, first difference at +0x2; the copy of 0x004A9730 differs from its home (and 2 more) |
| TAVERN_TABLE_POINTER_OWNER_PASS33 | 0x00967650 | the copy of 0x0065D7BA differs from its home |
| WELL_POINTER_CTOR_OWNER_PASS29 | 0x00967650 | the copy of 0x0065E133 differs from its home |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | 0x007A1B20 | the copy of 0x0076ADA0 differs from its home |
| FABLE_STLP_OUTOFLINE_UNINIT_FILL_N | 0x007A1B20 | the copy of 0x0076ADA0 differs from its home |

- **`CIntelligentPointer_SizeDeletingDtor.h`** is new in 28 rows. With it the copy of the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` has the 28 bytes of its home 0x004D6915, without it 30 (measured in 0x006624F0). The rows' own bytes are the same.
- **One full specialization is declared in 0x0080B4F0:** `std::__copy_backward` for the pointer, 0x00655884, so that it is called and not kept as a copy; 0x00655E40 has the same line at HEAD. Measured without it: the row stays equal, but its object holds a used copy of 0x00655884 with 62 bytes instead of 47, also with an instantiation under `optimize("s")` before or after the text; the whole file for size gives the row 104 bytes instead of 115.
- **Village component:** 0x00929820, 0x009432C0 and 0x00967650 call `GetTC` with the component id. The form without the id leaves an unused copy of 0x00660DD8 with 67 bytes instead of 75.

## Tests

- 68 rows link the object of the row. The test runs the function and the test's own telling of it on the same random objects, and compares every call with its arguments, the answer, all bytes of the objects and the number of live pointers.
- One row (0x00961E80) takes in its source instead. It calls two functions of its unnamed namespace, 0x00961AB0 and 0x00961B90. Their link names hold a number that comes from the path of the compiled file, so a test with these names links in one build folder only. The test defines the two functions itself, in the same file; it has the same cases as before and passes from two folders with other paths. The source is compiled without optimisation there.
- The 14 sort rows take in the unit and run the template on random lists, against a telling of their own.
- One row (0x007A1B20) keeps a test with a copy of the function.
- **Controls:** 2,967 objects with one changed instruction each: the tests failed on 2,781. For the 14 sort rows 107 texts with one changed number or comparison each: 100 fail. controls.tsv lists the 193 changes that passed, sorted by the kind of the instruction; the kinds are read off the instruction, not proven one by one. For 0x00961E80 the numbers are those of its object with the same cases (33 changed, 32 fail); in the test as it is now 10 changed instructions and 15 changed texts of the row all fail. The largest group with one cause are limits that numbers of the test cannot reach (26).
- **Component searches.** In 22 places the text tests the answer or the pointer that the search sets (0x00688EB0 twice, 0x0078E820, 0x00793D20, 0x0079FE90 twice, 0x007CDD10 three times, 0x008771A0 three times, 0x00899E10, 0x00899E90, 0x008DB620, 0x00929820, 0x0092E890, 0x009432C0, 0x00961E80, 0x00961FB0 twice, 0x00967650): each of these tests has cases without the component. In 19 places the text tests neither, as in Fable.exe (0x0072DDB0, 0x0072DF50, 0x008E9460, 0x00929820 twice, 0x009352C0 twice, 0x009432C0, 0x0094CE60, 0x0094DAC0, 0x00952E80, 0x0095AA60, 0x0095B5A0, 0x00972280, 0x009723D0, 0x009725B0, 0x009857D0, 0x009859A0, and 0x0080F5E0, which sets the pointer to 0 first): without the component Fable.exe reads a word that nothing has written (0x0080F5E0: the 0, and its test has such cases), so the other tests have no such case. The same holds for the driver of 0x007949F0, which is no table search. All tests with a table search have cases with the bit set and no entry in the table; the search then answers with the place behind the last entry. 0x007A1B20 is not counted here.
- The tests fill the stack below with a pattern before the row runs; plain C++, no `volatile`.
- In 0x00877840, 0x00877C40, 0x0080F5E0, 0x008DB620, 0x00961FB0, 0x0092E950, 0x00688EB0 and 0x007CDD10 the test puts a jump at the start of a function that the object holds itself, so that the call is seen.

## Checks

- The object of every row was compared with Fable.exe itself: exe.py says 83 rows equal (all bytes, all targets), retail.sh 83 (exception tables, strings and unwind blocks too).
- Copies of other functions: none of the rows uses a copy that differs from its home. No row holds a new strong definition of a foreign function; the nine `Reference` functions (on top) are the only new ones without a home.
- Class tables: 7 tables in the objects, all slots as in Fable.exe.
- Trial at c2bdb36b74: 0 clashes of definitions, 0 wrong tables, 47 made-up tables gone, each with a line; 1,111 names checked for their access letter, 0 wrong.
- The controls ran on the final code and the final tests; after them only comments changed.
- Header proof at c2bdb36b74: 885 rows read one of the 12 headers by source or by test, 0 preprocessed texts differ.
- Copies that differ from a home at HEAD and now: none. Steps 7c and 7d on the drafts: 83 of 83 rows, 0 fail; call targets: 0 new.

**Gate.** The builder's check (LAND_BUILDER=1: steps 0 to 6b and the tracker) passed on FullDecomp-C ec0380a04d; stage sha dc468b4f1df89d4415a997b3814931fdc493fdb1.

## Landing

- Queue subject: land: rows with intelligent pointers (AI states, setters, sort of things) on the shared classes and under their PDB names
- Body: 83 rows. The rows use the shared pointer class and the shared headers instead of private ones. 15 rows get their PDB names, and std::sort with its helpers is one text.
- For later: the seven functions of the sort family without a row (on top).
- For later: 0x00961AB0, 0x00961B90 and 0x00961C50 still define private classes. Their function names are right: `GetPredictedTargetPosForThing` and `IsThingInRangeOfPound` are the names of the PDBs, and 0x00961E80 calls them by these, at HEAD and now.

## Class tables

| table | class | slots | rows |
|---|---|---|---|
| 0x01237F1C | CIntelligentPointer<const CThing> | 1 | 0x005ED440 0x00688EB0 0x007446B0 0x0074D0D0 0x007509D0 0x007E3490 0x007F83F0 0x0085AB00 0x00860A00 0x00860E70 0x00929820 0x009352C0 0x0094CE60 0x009812C0 0x009857D0 0x009859A0 |
| 0x01238C6C | CIntelligentPointer<CThing> | 1 | 0x007949F0 0x0079F910 0x007CDD10 0x00805FE0 0x00806910 0x00806990 0x00807320 0x00807520 0x008081B0 0x00808230 0x00808950 0x00809650 0x00809700 0x00809F30 0x0080A240 0x0080AF70 0x0080B4F0 0x0080F5E0 0x0084B1C0 0x008ABC90 0x008B9C90 0x008DB620 |
| 0x01238C8C | CScriptThing | 79 | 0x00891610 |
| 0x0123E7D8 | CIntelligentPointer<CThingCreatureBase> | 1 | 0x006624F0 0x006E8B60 0x006E9140 0x006F17A0 0x0074AC80 0x00773DC0 0x0078E820 0x00793D20 0x00798E10 0x0079FE90 0x007A0310 0x007A1B20 0x0091C080 0x00929820 0x0092E950 0x009352C0 0x0094BAD0 0x0094CE60 0x0094DAC0 0x00952E80 0x0095AA60 0x0095B5A0 0x00972280 0x009723D0 0x009725B0 0x009812C0 0x009857D0 0x009859A0 |
| 0x01244344 | CIntelligentPointer<CThingBuilding> | 1 | 0x009432C0 0x0094C7E0 0x0094C850 0x00967650 |
| 0x0125A858 | CIntelligentPointer<CThingObject> | 1 | 0x00967650 |
| 0x0125FFDC | NParticleEngine::KK::?$CParticleUpdateParameters | 1 | 0x007A1B20 |

## Local classes that stay

| class | row | result of the try |
|---|---|---|
| CTCCreatureItemLevitationNymph | 0x007F83F0 | no shared header; derived from the shared CTCCreatureItemLevitationBase |
| CDoNotUseBinaryPredicate | 0x0080B4F0 | no shared header; stands in an unnamed namespace of this file |
