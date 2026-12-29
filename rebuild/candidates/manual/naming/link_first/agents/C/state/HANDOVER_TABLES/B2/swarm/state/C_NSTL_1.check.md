# Check of C_NSTL_1: faults

## README; 00d02b80 00d37530 00dc3fc0 00e1b1f0 00e7e640 (must_fix True)
The README says 'The kit adds no `inline_depth` region' and that 00d02b80, 00e1b1f0, 00d37530, 00dc3fc0 and 00e7e640 'keep' the one in the helper. That is false: the kit adds five new regions. HEAD has none in these rows; there the helper called a declared-only destructor through a cast. The regions seem to have a use, so say they are new and why. Without the region all five functions differ from Fable.exe. With FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31 in its place all five functions are EQUAL, but a differing copy of ~MovieBase 006e7b80 comes in.
Evidence: grep -c '#pragma inline_depth(0)' head/ROW.cpp against src/ROW.cpp: 0 -> 1 in each of the five (src lines 38, 42, 38, 33, 41). Own trials, copiesonly.py --retail: ck_nstl/vnp 5 DIFFERS, ck_nstl/vsw 5 EQUAL; copy comparison of vsw: '??1CScriptGameResourceObjectMovieBase byte 3 is 8d, Fable.exe has 8b at 006e7b83'.

## 00d02b80 00d37530 00dc3fc0 00e1b1f0 00e7e640 (must_fix True)
The five new inline_depth regions have no '// Inline-budget: <device> -- <callee/sites; evidence>' line at the head of the file. The rule asks for it on every row with an inline control. Only a remark behind the pragma stands there.
Evidence: tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md line 151 and docs/pipeline/INLINE_DEPTH_REVISIT.md line 28; grep 'Inline-budget|Revisit' in src/ finds nothing in these five rows, but finds it in 00d0f640, 00e05360 and 00e2a320.

## 00d55e90 (must_fix True)
The kit's new head comment says 'the inner braces round those returns are needed for that'. They are not. With all inner braces round the returns taken away the function is still equal to Fable.exe. The comment is false, and the blocks { return; } (also the one at the end of the function) are leftovers of removed pragmas that do nothing.
Evidence: src/00d55e90.cpp head comment ('Shape') and the function body. Trial ck_nstl/vbr/s/00d55e90.cpp (every '{ return; }' replaced by 'return;'): copiesonly.py --retail 'EQUAL 2049 bytes in 14 sections, all targets proven'.

## 00e1cd40 00e9aeb0 (must_fix True)
Both rows keep a made-up class CHeldMovie with forced inline constructor and destructor, only to steer the compiler. It is not needed: with a plain local CScriptGameResourceObjectMovieBase both functions are equal to Fable.exe and no copy gets worse. The kit moved the class in 00e9aeb0 and left the 'Shape' comment about the holder in 00e1cd40. The README does not mention the class under the open work.
Evidence: src/00e1cd40.cpp and src/00e9aeb0.cpp, 'struct CHeldMovie'. Trial ck_nstl/vpl: 00e1cd40 EQUAL 698 bytes, 00e9aeb0 EQUAL 953 bytes, all targets proven; the copy comparison against the kit's objects reports only the changed text (point 2), no differing copy (point 4). RULES.md 'Never': invented classes to steer the compiler.

## 00dd1af0 (must_fix True)
The kit replaces a proper enumerator by a bare number. HEAD has DisplayTutorial(TUTORIAL_CATEGORY_COMBAT_MULTIPLIER); the kit has (ETutorialCategory)9 with the name in a comment. The shared header has the enumerator under a switch.
Evidence: src/00dd1af0.cpp:103. engine/ETutorialCategory.h under FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26: TUTORIAL_CATEGORY_COMBAT_MULTIPLIER = 9. Trial ck_nstl/ven with the switch and the name: EQUAL to Fable.exe, NAME_ONLY 'no difference' against the kit's object. u.log shows only 'undeclared identifier' without the switch.

## 00d02b80 00d37530 00e2a320 00e7e640 00ee1e40 00d55e90 00dbf2d0 (must_fix True)
Bare numbers are cast to enums although the shared header has the names. The kit now includes engine/EHeroAbility.h, engine/EScriptEntityMoveType.h and engine/ETutorialCategory.h, but writes (EHeroAbility)14 for HERO_ABILITY_HEAL_LIFE_SPELL (five rows), (EScriptEntityMoveType)1 for ENTITY_MOVE_RUN (00d37530), (ETutorialCategory)26 for TUTORIAL_CATEGORY_MOVEMENT (00d55e90) and (ETutorialCategory)0x22 for value 34, TUTORIAL_CATEGORY_SNEAK (00dbf2d0). In 00e2a320 the kit wrote the cast itself; HEAD has a plain 14 there.
Evidence: src/00d02b80.cpp:125, 00d37530.cpp:77 and 132, 00e7e640.cpp:93, 00ee1e40.cpp:111, 00e2a320.cpp:104, 00d55e90.cpp:112, 00dbf2d0.cpp:109. Trials ck_nstl/ven (00d37530) and ck_nstl/veh (the other six) with the names: all EQUAL to Fable.exe. The tutorial names need the switch FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26.

## 00df0b70 (must_fix True)
The kit writes a new local 'enum EScriptAIPriority' with five values into the row, although engine/EScriptAIPriority.h has the same enum with the same names under a switch. It is a local type with a shared header, and the README's list of local types does not name it.
Evidence: src/00df0b70.cpp, line 'enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, ..'. engine/EScriptAIPriority.h gives it under FABLE_RETAIL_PHASE1_GUARD_PASS29, among others. Trial ck_nstl/ven with the header: EQUAL, NAME_ONLY 'no difference'.

## 00d45060 (must_fix True)
The new Inline-budget comment says 'the copy of 0x008ABD10 has the bytes of its home with it'. The object holds no copy of 0x008ABD10; the switch only declares the function. The README sentence that 00d0f640 and 00d45060 'only declare the destructor of the cast map and _M_erase' is not true for 00d45060 either: it also declares operator= 0x008ABD10, so the copies of operator=, of the counted pointer's operator=, ReleaseData and ShareData go away too.
Evidence: src/00d45060.cpp:50-51. Symbol tables obj/h against obj/n: ??4CScriptGameResourceObjectScriptedThingBase is defined with 59 bytes at HEAD and undefined in the kit; ??4CCountedPointer (43 bytes), ReleaseData (53) and ShareData (40) are gone. Without the switch (ck_nstl/vna) they come back with wrong bytes, so the switch itself is right.

## 00d02b80 00d0f640 00d37530 00d496f0 00d49a20 00d50c60 00d55e90 00dbf2d0 00dc3fc0 00dd1af0 00df0750 00e12f20 00e1b1f0 00e1cd40 00e2a320 00e7e640 00e9aeb0 00ee1e40 00ee76f0 00f01480 00f02210 00f0bb10 (must_fix False)
(EScriptAIPriority)4 (also 2 and 1 in 00e1b1f0) stays as a bare number, although engine/EScriptAIPriority.h has the names under a switch and 00df0b70 in this kit already writes SCRIPT_AI_PRIORITY_HIGHEST. The casts stand at HEAD too. I tried the header only in 00df0b70, not in these rows. At least the README should list them as open.
Evidence: grep '(EScriptAIPriority)' src/*.cpp; engine/EScriptAIPriority.h lines 3 to 9.

## Checked
Nothing in the kit was changed. My trials stand in SCRATCH/ck_nstl.

**Base and texts**
- The kit's head/ sources of all 31 rows are byte-equal to commit 2e271a9715.
- I read the diffs of all 31 sources against them.

**Recompile and retail comparison**
- I compiled all 31 sources again and ran copiesonly.py --retail on my objects: 31 EQUAL. The kit's own retail.tsv also says 31 EQUAL with all targets proven.
- My objects are not byte-identical to the kit's object files. They were compiled from another path; I did not look into the difference.

**Names and copies**
- LighthouseStarted is in struct_layouts_egor.tsv for CQ_SummoningTheShipScript at 100 (+0x64), so +0x50 in Fable.exe holds.
- I read HAND.tsv. The new callee names rest on the 'all targets proven' result; I did not look each one up in the three PDB lists.
- 00cd344a: chkall.log shows the 70 byte copies at HEAD in 00d0f640 and 00d45060. The symbol tables of the kit's objects of these two rows no longer have them.
- From last_done.log, not repeated: used differing copies HEAD 38, kit 29, 0 new. The README's table adds up to 29.

**README table of local classes**
- Read against the headers and u.log / u2.log for 00d50c60, 00d55e90, 00e1b1f0, 00e7e640, 00ee76f0, 00f02210 and 00f0bb10. The stated reasons hold.
- The remark that the headers of CGate1GuardInner and CSP_ScreamerTrigger leave them open also holds.

**Tests**
- I read the shared test frame, the test runner scripts, the control script and the logs: 31 PASS, 29 tests do not link without the object, 232 errors with 224 caught, and the 8 misses match the README.
- I did not read the 29 generated tests or their expected logs one by one, and did not run tests or controls again.

**Not done**
- 6b, class tables, chkall.sh and copy checks of the whole kit were not repeated.
- The five rows by hand in the disassembly that RULES.md asks of the checker were not done.
- I did not check the signatures of all class functions against the PDB sets, or the base classes against rtti_bases.tsv.
