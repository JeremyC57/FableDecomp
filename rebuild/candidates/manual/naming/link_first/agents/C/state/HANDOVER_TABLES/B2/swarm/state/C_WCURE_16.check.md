# Check of C_WCURE_16 (29 Dec 00:44): faults

## 00ef12f0 00ef1690 00ef1e10 00ef3200 00ef34a0 00ef3aa0 (also 00ef3840) (must_fix True)
The rows keep their own local CPersonalScript_EmptyScript and entity class, although engine/CPersonalScript_EmptyScript.h (the header this kit edits) declares them under FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES. RULES asks for one try with the header, and otherwise a place in the README list. README 2a neither lists them nor mentions a try. The first try works.
Evidence: Local classes: in/C_WCURE_16/src/00ef12f0.cpp:51,58; 00ef1690.cpp:38; 00ef1e10.cpp:37,50; 00ef3200.cpp:46,53; 00ef34a0.cpp:56,63; 00ef3840.cpp:46. The header has the classes at lines 204, 274, 289, 304, 779, 794, 839. My trial took the include block of 00ef45b0 and each row's own body unchanged (swarm/chk16/h_ROW.cpp, run2.sh). Six rows came out EQUAL with GATE2 OK: 693/693, 1237/1237, 384/384, 443/443, 441/441, 444/444. 00ef3840 is EQUAL (372/372) but GATE2 BAD, only because the header's CTestPos lacks the override OnPersist (slot 4, ?OnPersist@CTestPos@..@@EAEXAAVCPersistContext@@@Z). It needs a small declaration switch in the header, or a line in the README. The local classes of 00ef12f0 and 00ef3200 also lack ParentClass and PMasterData, so MakeEntity there makes an object of the wrong size.

## 00ee3b20 00ef3aa0 (must_fix True)
Both keep a local class NScript::CIsThingAlive although engine/CIsThingAlive.h exists. README 2a says of them 'These were not tried again'. The try succeeds in both. The comment at 00ef3aa0.cpp:51 also says 'out of line in this module' beside a destructor that the kit has just given an inline body.
Evidence: src/00ee3b20.cpp:30 and the local class in src/00ef3aa0.cpp (destructor at line 51). Trial with the shared header (swarm/chk16/i_00ee3b20.cpp, i_00ef3aa0.cpp, run3.sh): 952 of 952 EQUAL, GATE2 OK; 444 of 444 EQUAL, GATE2 OK.

## README 2a, and rows 00ea0090 00ea0b10 00ec1ef0 00ec42f0 00ecd530 00ee06b0 00ee0a20 00ee3b20 00ee3ee0 00ee3fc0 00eed8b0 00e6ea30 (must_fix True)
The list 'Local classes that stay' is incomplete. Local script owners and entity classes that have a shared header are missing, with no result of a try.
Evidence: Headers exist: CV_TravellingHeroesScript.h declares all five CTH_Trigger classes used in 00ee06b0, 0a20, 3b20, 3ee0 and 3fc0. CV_SickChildScript.h declares CSickChildFishingSpot with Init and Main, and CPersonalScript_alextestScript.h declares CStopDrawing with Init and Main. CV_DemonDoorsScript.h declares CDF_ShineLight. CV_KnotholeGladeGatesScript.h, NScript_CV_RandomPopulationSimScript.h and CV_RockTrollFirstEncounterScript.h exist for the owner classes. Local bodies: src/00ecd530.cpp:32,48; 00eed8b0.cpp:40,53; 00ee06b0.cpp:40,49,65; 00ee0a20.cpp:42,49,61; 00ee3b20.cpp:49,55,65; 00ee3ee0.cpp:38,43,54; 00ee3fc0.cpp:44,49; 00ea0090.cpp:39; 00ea0b10.cpp:46; 00ec42f0.cpp:48,59. README names only 00EC1EF0's class, in section 5. I did not compile these rows with the headers. The CTH_Trigger classes in the header lack Init and OnPredicateFail, so they would need a switch.

## README section 2a (must_fix True)
'Thirteen rows lost local classes for shared headers' is not true: 34 rows did. The list leaves out the largest changes.
Evidence: I compared the class bodies of HEAD and the kit for all 78 rows. Rows missing from the list: 00e998f0 (8 local classes gone), 00eaed90, 00ec0ba0, 00ec1ef0, 00ef2290, 00ef25e0, 00ef2ba0, 00ef45b0, 00ef54a0, 00ef5670, and the local CPredicate_And in 00ef5b50 5bc0 5c40 6d50 6d90 6de0 6f00 6fa0 7020 70b0 7100 7160. 23 script rows and 11 or 12 predicate rows are concerned (swarm/chk16/*.diff).

## 00ec0ba0 / README section 5 (must_fix True)
README says 'Two rows spell members by their PDB names now: 0x00E998F0 .. and 0x00EE3EE0'. 00ec0ba0 is a third row with renamed members, and nobody is told.
Evidence: swarm/chk16/00ec0ba0.diff: ParentClass->Stage becomes ParentClass.ParanoidState (6 places), and HomePosition becomes StartPos (2 places). The head comment of the row still speaks of 'quest stage +0x48' and 'home position +0x1c'.

## 00ef4320 (must_fix True)
The coordinator's condition of 00:19 is not met: the README must name the row on top as an inline control, with the table of tries. The block 'On top: what is open or odd' does not mention 00EF4320. It stands only in section 2. The source file has no Inline-budget line either; that line is only in the header.
Evidence: swarm/yes/C_WCURE_16.txt, line 00:19. README_C_WCURE_16.md, bullets under 'On top'; the row first appears in the switch table of section 2. src/00ef4320.cpp: no 'Inline-budget'. The _MSC_VER guard and the test that runs Main with the predicate are there.

## 00ef25e0 (must_fix True)
A statement of the script was changed to get the bytes, and the README does not say so. HEAD has Game->CreateExperienceOrb(Me.GetPos() + C3DVector(1.0f, 1.0f, 0.0f), 10). The kit introduces a named variable, 'C3DVector position = ..;', and passes it, so that inline_depth(0) can stand round the call alone. The row's own Shape comment still describes a temporary.
Evidence: swarm/chk16/00ef25e0.diff, and src/00ef25e0.cpp in the loop of Main. My trials (swarm/chk16/b_25e0.cpp, c_25e0.cpp): the statement of HEAD inside the same pragmas gives 569 bytes, and without the pragmas 632 bytes, for 568. So the variable is there only to steer the compiler. Either another form is found, or it stands on top of the README with its tries.

## 00ef2ba0 00e998f0 (must_fix True)
Casts of bare numbers stand where the included engine header has the named value. In 00ef2ba0 this replaces an enumerator that HEAD used.
Evidence: src/00ef2ba0.cpp has (ETextGroupSelectionMethod)0 four times (HEAD: TEXT_GROUP_SELECTION_0), while engine/ETextGroupSelectionMethod.h, which it includes, has GROUP_SELECT_NONE=0. src/00e998f0.cpp has (EHeroAbility)14, while engine/EHeroAbility.h, which it includes, has HERO_ABILITY_HEAL_LIFE_SPELL=14. With the names both rows stay EQUAL: 882 of 882 and 2019 of 2019 (swarm/chk16/d_2ba0.cpp, e_98f0.cpp).

## 00e801a0 (must_fix True)
copiesonly.py --retail gives NAME_UNKNOWN for this row. RULES (23:45) wants each such target listed in the README with row, name and address. The README has nothing on it.
Evidence: swarm/chk16/retail.tsv: 77 EQUAL, 1 NAME_UNKNOWN. Targets: ?Initialize@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXXZ at 00e81d10, ?AbortActiveConversation@..@@AAEXXZ at 00e80cd0, and ?SpeakConversationLine@..@@AAEXVCCharString@@@Z at 00e80cf0. The names themselves are good: Initialize and SpeakConversationLine stand in two PDB lists, AbortActiveConversation in one. The landed rows of these addresses still carry other names (CGuiWindow_OnResize, ?SpeakConversationLine@CFishCompOrganiser@@QAE.., ?Initialize@CFishCompOrganiser@@QAEXXZ).

## 00ef5b50 (must_fix True)
The new test has no error control at all, although RULES asks for a test with controls that fail. The README says the control 'has no place to change', but that is only because ctl.py leaves out lea.
Evidence: CONTROL.tsv: 00ef5b50 0 0. lanes/CB3/wc16/ctl.py: "if i.mnemonic!='lea' and i.disp_offset". The function has 'lea ecx,[esi+0x14]' at 00ef5b53 and 'lea ecx,[esi+4]' at 00ef5b61, whose offsets can be made wrong one at a time. The test text checks the order of the terms, so it would probably notice; this was not run.

## Checked
READ: all 78 source diffs against wt_cb3_t (6abb1be221), but with the repeated helper, pragma and predicate-block lines filtered out by script, and two outputs cut short on screen (parts of 00e998f0 and 00ef71e0 read only as filtered lines). Also the header diff, README, state file, yes file, tables and TRIES (47 lines: HEAD, 45 forms, 4 of them not compiling, and the text of the diff; agrees with the README).

RUN BY ME:
- copiesonly.py --retail on the kit's objects: 77 EQUAL, 1 NAME_UNKNOWN (00e801a0). The object of 00e998f0 is older than its source; I compiled that row again with only the enumerator changed, and it is EQUAL.
- own.py: 78 equal, 112,900 bytes.
- BASE.tsv against the head: no difference.
- CONTROL.tsv sums: 11,270 / 10,278, 33 rows with all errors noticed. Agrees with the README.
- 51 inline Mains, 51 HOME_CHANGE lines.
- 971 new symbol names searched in the PDB lists: of the names that are not compiler-made, only STLport helpers of vector<CCharString> are missing.
- Every source has a Leaf line. No bare pragma, volatile or __asm in the sources; none of volatile, __asm or _heapwalk in the tests. No scratch paths or persons' names found.
- Trial compiles with mv.py: 00ef25e0 (3 forms), 00ef2ba0, 00e998f0, 00ee3b20, 00ef3aa0 (2 forms) and the seven CPersonalScript_EmptyScript rows.
- Disassembly in Fable.exe of 00ef5b50, 00ef3200, 00ee3ee0 and the start of 00ef34a0; the calls agree with the sources. The slot numbers of 00ee3ee0 (7, 70, 108, 293, 477) agree with the call offsets.

LOGS READ, NOT REPEATED: kit_tests (78 PASS, own object needed), clash_t 0 pairs, sd6b_t 0 clashes, calltgt NEW 0, callers 0, slots, HDRPOL 0, header readers 26 with 0 differing.

NOT RUN: the tests, the error control, the 6b trial, the header readers, and the count of used copies (150 to 27). Of the tests I read parts of three (00ef3200, 00ef4320, 00ef5b50), not all 78. Only four functions were looked at in the disassembly, not five.

NOT WRITTEN: state/C_WCURE_16.check.md, which main asked for at 00:12. This step was told to change nothing and to return its findings here. My trial files are in swarm/chk16; nothing in the kit or the trees was changed.
