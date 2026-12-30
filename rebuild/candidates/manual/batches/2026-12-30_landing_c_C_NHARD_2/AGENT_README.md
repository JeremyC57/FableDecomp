# C_NHARD_2: 72 rows on the shared classes, called and named as in the PDBs (combat manager, weapons, combat component, threaded files, bank files, the hero-guide opinion man)

Account C link-first kit, 72 rows, small switches in 10 shared headers and one new header. No function of these rows changes its bytes. The kit holds four orders of the combined list: C_NHARD_2, C_NHARD_9, C_NHARD_13, C_NHARD_14.

**On top.**

- **6 rows keep a test that does not run the object of the row:** 0x008B0D10 0x0098F0E0 0x0098F370 0x00CFEE30 0x00D3A9B0 0x00D3ACE0. Their objects differ from HEAD's in names only, and the test holds a model or a copy of the function. MODEL_TESTS.tsv lists them. Open work.
- **11 names stand in no PDB:** 0x006E7C40 0x006EFC30 0x006F0A20 0x006F1410 0x006F19A0 0x0071FAC0 0x007203A0 0x00738D10 0x0098FE70 0x009902D0 0x009E6270. All are instances of STLport templates. DESCRIPTIVE.tsv gives the reason of each.
- **Two rows of the orders are left out,** at HEAD's text. 0x00733750 (`CTCCombat::GetCombatAbilityData`, const): the landed 0x00734C60 defines this function too, so under its real name there would be two strong homes. It needs 0x00734C60 in the kit, with a test that runs 1,639 bytes. 0x00EF7AB0 (`~CIsThingConscious`): nine landed `Main` rows hold a copy with other bytes, and the check of the strong definitions stops when the kit takes the row in.
- **Eleven rows of the orders are not here any more:** their names landed with two other kits, 0x006FB960 0x006FB9C0 0x006FBD60 0x006FBFD0 0x006FC070 0x006FCB90 0x006FCEA0 with C_ONE_09 (with the same text) and 0x009D7670 0x009D7A90 0x009D7B80 0x009D7E50 with C_ONE_05.
- **One row joined the list of the orders in the preparation:** 0x005DAA40 (`CTCWeapon::IsProjectileWeapon`). At HEAD its file holds a copy of `GetWeaponClass`, which 0x005DA7F0 now defines under that name; the file of 0x005DA7F0 holds both functions now, and 0x005DAA40 is a thin row of it with no code of its own. Both stand in tc_weapon.cpp (FableWin.pdb).
- **A second row joined at the end of the preparation:** 0x009913D0 (`map<unsigned long, CFileObject*>::operator[]`). At HEAD its file instantiates the whole class, so its object held an unused copy of `find` (0x009902D0) under the name that this kit takes away. Now only `operator[]` is instantiated; the function has the same code. Its own model of `CThreadedFileManager` is gone too. Its new test links the object, with the whole insertion that the object holds.
- **Two more rows joined after the first build stopped:** 0x00733F70 (`CTCCombat::SetBlockBroken`) and 0x007340B0 (`CTCCombat::OnKnockDown`). Each had its own model of the combat ability map, and so defined the old name of 0x00738D10, which this kit takes away. Both stand on the shared classes now, without a local class; the calls of 0x0072B420 and 0x00663490 come from the headers of their classes. The body of `CCombatAbility::Reset` (home 0x007330E0) is visible there behind a switch, because Fable.exe expands it in both functions; the three functions stand in one file, tc_combat.cpp. Both have new tests that link the object.
- **Three rows keep a strong home although a header holds their text:** 0x00CFEE30 (q_awakeningtheoracle.hpp 289), 0x00D3A9B0 and 0x00D3ACE0 (q_fireheart.hpp 1025 and 1058). Only their names change here. Pick-any would be right; open work.
- **Three homes go from strong to pick-any** (HOME_CHANGE.tsv; the lines stand in the MAY list): 0x006F2F60 is an implicit destructor; 0x00EF7800 and 0x00EF84D0 are written in jonathan_test_scripts.hpp lines 1164-1178 and 1409-1419 (FableWin.pdb), so they are inline.
- **Eight more homes are pick-any now, because they have their real names:** seven are functions of STLport or CArray templates (0x006EFC30 0x006F0A20 0x006F1410 0x006F19A0 0x006F2350 0x00738D10 0x009E7C70), one is a deleting destructor (0x009CAE40). At HEAD they had names of helper functions, so they were strong.
- **Helpers that are not in Fable.exe,** each with a comment "Fidelity: scaffolding", in an unnamed namespace, called by nobody. 0x006F2F60 has `DestroyDialogueManager`: without it the object holds no destructor. The file of 0x00EF84D0, which seven other rows take in, has `CreateConsciousPredicate`, `CreateFollower` and `CreateOpinionMan`: they make the compiler write the class tables and both `Main` functions in the order of Fable.exe. It takes in the landed file of 0x00E20600, which brings its own three helpers. 0x0098E770 has the helper of HEAD. The check of foreign definitions stops at 49 of these names; FOREIGN_OK.tsv lists them one by one.
- **0x00733910 and 0x00733950 read `Anims` as two plain pointers,** `First` and `Last`, a switch of engine/CAnimationSet.h; the two names are descriptive. With `Anims.begin()` and `Anims.end()` 40 trials gave 64 to 83 bytes, never the code of Fable.exe, which reads one end before and one end behind the pushes of the functor. Both rows take the functor `CGetMaxComboStage` from the new header engine/CGetMaxComboStage.h.
- **0x00733950 has one inline function that no PDB has,** `GetComboChain`. The debug build calls `entry.GetComponent(&combo)` directly. Written that way, every trial gave 144 to 146 bytes of other code.
- **Three classes still stand in the rows themselves:** the list is at the end. No shared header has them.
- **0x006EBA60 keeps a short Leaf line.** The function stands in an unnamed namespace, so the line stops at the number of the file, as in the landed rows of this kind. The full name was given to the tools by hand.
- **10 shared headers change and one is new:** declarations, corrected signatures, one enum, two plain pointers in CAnimationSet and one small inline function (`CCombatManager::IsCreatureOuterRingPreferrer`) behind switches that are off by default. No layout changes. The list is below.

## What was wrong

The files of these rows defined 381 classes and enums of their own, 282 of them under a name that a shared header has (localdefs.py). 3 are left, none with a shared header. Many functions had names of helper classes (`CTCWeapon_Getters` and `CTCCombat_Methods`), of a class they do not belong to (`CAttachingThingsDialog::SetAttachingThingTypeName` for `CCombatManager::RegisterSequence`, `CFishCompOrganiser::SpeakConversationLine` for `CFH_Prisoner::MakeComment`) or names with an address in them.

## What to read

- **Combat manager:** 0x006EAB60 0x006EBA60 0x006EC7D0 0x006ED510 0x008B0D10, and the map of the dialogue manager 0x006EFC30 0x006F0A20 0x006F19A0 0x006F2350 0x006F2F60.
- **Weapons and speed of the strikes:** 0x005DA540 0x005DA5A0 0x005DA7F0 0x005DA850 0x005DAA40 0x005DAB10 0x005DAD60 0x006655A0 0x006A98D0 0x006D6530 0x006D6540.
- **Combat component and actions:** 0x00733690 0x00733910 0x00733950 0x00733F70 0x007340B0 0x00734570 0x00738D10 0x008574D0 0x00857520 0x008D8DD0, `CTCStealth` 0x00747790, `CTCLook` 0x00751B70.
- **Animation sets:** `CAnimateThing::UpdateCombinationAnimList` 0x0070D390.
- **Maps of the hero's morphs:** 0x0071FAC0 0x007203A0 0x007204B0 0x00720960.
- **Threaded files:** 0x0098E770 to 0x009902D0. The two `find` functions are member templates (one switch in stlport/fable_map.h).
- **Bank files:** 0x009CAE40 0x009D5630 0x009D5A90 0x009D5B60; the symbol map 0x009E6270 0x009E72C0 0x009E7C70.
- **Lip sync:** 0x00A42DF0 0x00A42E70 are compiled with /Gr now (CATALOG_EDITS.tsv).
- **Quest scripts:** 0x00CFEE30 0x00D3A9B0 0x00D3ACE0. **Test scripts:** 0x00EF7800 to 0x00EF8780 are one file; the rows take in the file of 0x00EF84D0.

## Shared headers

| header | switch | rows that set it |
|---|---|---|
| engine/CAnimationSet.h | FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS | 0x00733910 0x00733950 |
| engine/CCombatAbility.h | FABLE_RETAIL_CCOMBATABILITY_RESET_BODY | 0x00733F70 0x007340B0 |
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKING_CALLEES | 0x006ED510 |
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_OUTERRINGPREFERRER | 0x006EBA60 |
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT | - |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_GETBLOCKINGANIMATIONENTRY_DECL | 0x00733690 0x008D8DD0 |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_GETCOMBOMAXSTAGE_DECL | 0x00733910 |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_SETBLOCKBROKEN_ONKNOCKDOWN_DECL | 0x00733F70 0x007340B0 |
| engine/CTCHeroExperience.h | FABLE_RETAIL_CTCHEROEXPERIENCE_FLAT_GETEXPERIENCEPICKUPMULTIPLIER_ONE | - |
| engine/CTCHeroExperience.h | FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED | 0x006655A0 0x006D6530 0x006D6540 |
| engine/CTCWeapon.h | FABLE_RETAIL_CTCWEAPON_SHEATHEANIMS_DECL | 0x005DA540 0x005DA5A0 |
| engine/CThingPlayerCreature.h | FABLE_RETAIL_CTHINGPLAYERCREATURE_GETHEROCOMBATDEF | 0x005DAB10 0x006A98D0 |
| engine/ECreatureAnim.h | FABLE_RETAIL_ECREATUREANIM_ALL | 0x008D8DD0 |
| fable_threaded_file.h | FABLE_RETAIL_CTHREADEDFILE_ADDOBJECT_DECL | 0x009D5A90 |
| stlport/fable_map.h | FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES | 0x0098E770 0x0098E7D0 0x0098EFF0 0x009902D0 0x009913D0 |

engine/CGetMaxComboStage.h is new and has no switch; 0x00733910 and 0x00733950 include it. engine/ECreatureAnim.h gets the whole enum of the PDBs, 37 names; 0x008D8DD0 uses CREATURE_ANIM_BLOCKING.

engine/CCombatAbility.h is new among the changed headers since the first build; its switch works only under `FABLE_RETAIL_CCOMBATABILITY_MEMBERS`.

engine/CTCCombat.h also gets the right signatures under two old switches: `HasAppropriateFollowingCombo` and `SetNextComboChainPos`. engine/CCombatManager.h declares `RegisterSequence` as private, as in the PDBs, under the old switch of RegisterCombatSequences. No row outside the kit sets these three old switches.

Two headers also carry lines of other kits, word for word: engine/CTCHeroExperience.h those of C_ONE_08 (`FABLE_RETAIL_CTCHEROEXPERIENCE_FLAT_GETEXPERIENCEPICKUPMULTIPLIER_ONE`) and engine/CCombatManager.h those of C_NTEXT_1 (`FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT`, row 0x006EDC50). No row of this kit sets these two switches. The order of landing does not matter for engine/CTCHeroExperience.h. C_NTEXT_1 has engine/CCombatManager.h with the old declaration of `RegisterCombatSequence`, because it has no row 0x008B0D10: it lands before this kit or leaves the header out. `UpdateAttackingCombatantsList` is declared under the switch of C_NTEXT_1 and under `FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKING_CALLEES`; no file sets both.

## Switches that steer the compiler

- `FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS` (old switch) in 0x0071FAC0 0x007203A0 0x007204B0 0x00720960. Without it 0x00720960 is not equal (it differs from its third byte on), and all four objects hold a copy of `std::less<CCharString>::operator()` that differs from its home 0x0042AAB3.
- `FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30` (as at HEAD) in 0x0098E7D0. Without it the row is equal, but the object holds a differing copy of the vector function 0x00464ACE.
- **One optimize pragma that HEAD does not have:** 0x005DAB10 ends with `#pragma optimize("s", on)`. VC7.1 compiles the instances of templates in the mode at the end of the file. With it the object's copies of `PeekTC`, `CVectorMap::LowerBound` and `bitset::test` are the small code of their homes, among them 0x0058104F, which has its real name now. Without it four copies have other bytes, and the row itself is not equal.
- `FABLE_RETAIL_CCHARSTRING_LESS_INLINE` (old switch) in the same four rows as FORCEINLINE_LESS: the comparison of the strings stands in the row itself. Without it the rows have 20 to 99 bytes less.
- `FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE` (old switch) in 0x006EBA60: the comparison is only declared, as Fable.exe calls it from the sort. Without it the object holds copies of the comparison and of three functions of C3DVector.
- `FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE` (old switch) in 0x008D8DD0: `CAnimSet::IsFinished` is written out. Without it the object holds one more copy of it; the row stays equal.
- `FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL`, `FABLE_STLP_OUTOFLINE_UNINIT_COPY` and `FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE` (old switches) in 0x009E72C0 (the first two) and 0x009E7C70: these helpers of the vector stay functions of their own, as in Fable.exe. Without the first both rows differ; without the second 0x009E72C0 differs and in 0x009E7C70 the used copies of `reserve` and `_M_range_insert`; without the third the used copy of `_M_range_insert`.
- `FABLE_RETAIL_CCOMBATABILITY_RESET_BODY` (new switch of engine/CCombatAbility.h) in 0x00733F70 0x007340B0: the body of `Reset` stands in the class. Without it both rows call the function.
- `FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27` (old switch) in the same two rows: the unused copy of `_Rb_global<bool>::_M_increment` in the object is the 44 bytes of its home 0x004292C0. Without it the copy has 54 bytes; both rows stay equal.

## Tests

- 66 rows have a test that runs the code of the row. 6 keep a test with a model (named on top).
- One of them, 0x006EBA60, takes in its source instead of linking its object: the function stands in an unnamed namespace, and the number in its link name comes from the path of the compiled file. A test with that name links in one build folder only. The cases are the same as before; the test passes from two folders with other paths.
- **Control.** 2,145 objects with one error each in the function of the row: the tests failed on 1,973.
- The 172 changed objects that pass are listed in controls.tsv, sorted by the kind of the instruction. They are not proven one by one. For 0x006EBA60 the numbers are those of its object with the same cases (78 changed, 74 fail); in the test as it is now 6 changed instructions and 11 changed texts of the row all fail.
- One error is: a jump turned round, a constant or a field offset changed, a store taken out.
- Every row with such a test has a control with at least one error.

## Proof

- **Bytes.** All 72 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 10 objects of the kit hold class tables; vtgate2.py agrees with Fable.exe for all 10 (gate step 6), and no table is lost (vtleft 0).
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours. Last line of exe.py: `rows 72 equal to Fable.exe 72 other bytes 0 other target 0`.
- **Copies that the rows use.** 0 used copies differ from their home (usedcopies.py, homes.py). One line of usedcopies.py names no home: 0x0098FE70, called by 0x0098E770. It is a row of this kit with a new name.
- **Copies outside the kit (step 6b).** 0 clashes, and no copy outside the kit differs from a home. 22 landed objects hold identical pick-any copies of the new names. Two pairs stood at HEAD already: 0x00733F70 and 0x007340B0 hold an unused copy of `CCombatAbility::Reset`, equal to the strong home 0x007330E0.
- **Selection change (step 7d).** 72 rows measured, 61 unchanged, 11 changed: the three homes of HOME_CHANGE.tsv and the eight template members and deleting destructors named on top.
- **Step 7b (owner link).** Not run in the builder's check; it runs at the landing.
- **Tests.** 72 rows, 0 not PASS (kit_tests.log); six of the tests hold a model (on top).
- **Call targets (step 4c).** 810 references, 0 to a wrong address, 0 to a stand-in, 0 without a home or binding.
- **Things (ROWDATA).** 72 rows read, 144 things compared, 0 differ.
- **Local models.** local_models.py: 0 new models.

**Names closed.** 59 addresses: 40 end as agree_pdb, 8 as agree_std, 11 as agree_descriptive (EXPECTED_MOVES.tsv, as measured).

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line.

**Not checked.** The game was not run.

**Gate.** The builder's check (LAND_BUILDER=1: steps 0 to 6b and the tracker) passed on FullDecomp-C cd877e6c79; stage sha a7771fa19376557bf2ef56456202ac44188d5a50.

## Landing

- Queue subject: land: combat manager, weapons, threaded files and bank files stand on the shared classes under their real names
- Body: 72 rows. The rows use the shared classes instead of classes written for one row, and have the names of the PDBs. 10 shared headers get declarations behind switches, one header is new. 66 rows have a test that runs the code of the row.

## Local classes that stay

| row | class | why it stays |
|---|---|---|
| 0x00733950 | CIsCombatAnimAppropriateFollowingCombo | search class, no shared header has it |
| 0x008D8DD0 | CModeBlock | no shared header has it |
| 0x0098E770 | CRemoveObjectFromPendingMapReference | the helper of the scaffolding, as at HEAD |
