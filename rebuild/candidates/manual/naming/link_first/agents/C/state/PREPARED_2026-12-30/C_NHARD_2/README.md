# C_NHARD_2: @@NALL@@ rows on the shared classes, called and named as in the PDBs (combat manager, weapons, combat component, threaded files, bank files, the hero-guide opinion man)

Account C link-first kit, @@NALL@@ rows, small switches in 9 shared headers and one new header. No function of these rows changes its bytes. The kit holds four orders of the combined list: C_NHARD_2, C_NHARD_9, C_NHARD_13, C_NHARD_14.

**On top.**

- **6 rows keep a test that does not run the object of the row:** 0x008B0D10 0x0098F0E0 0x0098F370 0x00CFEE30 0x00D3A9B0 0x00D3ACE0. Their objects differ from HEAD's in names only, and the test holds a model or a copy of the function. MODEL_TESTS.tsv lists them. Open work.
- **20 names stand in no PDB:** 0x006E7C40 0x006EFC30 0x006F0A20 0x006F1410 0x006F19A0 0x006FB960 0x006FB9C0 0x006FBD60 0x006FBFD0 0x006FC070 0x006FCEA0 0x0071FAC0 0x007203A0 0x00738D10 0x0098FE70 0x009902D0 0x009D7670 0x009D7A90 0x009D7B80 0x009E6270. All are instances of STLport templates. DESCRIPTIVE.tsv gives the reason of each.
- **Two rows of the orders are left out,** at HEAD's text. 0x00733750 (`CTCCombat::GetCombatAbilityData`, const): the landed 0x00734C60 defines this function too, so under its real name there would be two strong homes. It needs 0x00734C60 in the kit, with a test that runs 1,639 bytes. 0x00EF7AB0 (`~CIsThingConscious`): nine landed `Main` rows hold a copy with other bytes, and the check of the strong definitions stops when the kit takes the row in.
- **One row joined the list of the orders in the preparation:** 0x005DAA40 (`CTCWeapon::IsProjectileWeapon`). At HEAD its file holds a copy of `GetWeaponClass`, which 0x005DA7F0 now defines under that name; the file of 0x005DA7F0 holds both functions now, and 0x005DAA40 is a thin row of it with no code of its own. Both stand in tc_weapon.cpp (FableWin.pdb).
- **A second row joined for the build:** 0x006FCEA0 (`std::__partial_sort`). It is the only landed caller of 0x006FBFD0, 0x006FC070 and 0x006FCB90; at HEAD it called them by the old names that this kit takes away, and the check of the residual names stops there. It is written like its neighbours now, as an instance of the template in stlport/fable_containers.h, without its own copies of four classes and templates.
- **Three rows keep a strong home although a header holds their text:** 0x00CFEE30 (q_awakeningtheoracle.hpp 289), 0x00D3A9B0 and 0x00D3ACE0 (q_fireheart.hpp 1025 and 1058). Only their names change here. Pick-any would be right; open work.
- **Three homes go from strong to pick-any** (HOME_CHANGE.tsv; the lines stand in the MAY list): 0x006F2F60 is an implicit destructor; 0x00EF7800 and 0x00EF84D0 are written in jonathan_test_scripts.hpp lines 1164-1178 and 1409-1419 (FableWin.pdb), so they are inline.
- **Helpers that are not in Fable.exe,** each with a comment "Fidelity: scaffolding", in an unnamed namespace, called by nobody. 0x006F2F60 has `DestroyDialogueManager`: without it the object holds no destructor. The file of 0x00EF84D0, which seven other rows take in, has `CreateConsciousPredicate`, `CreateFollower` and `CreateOpinionMan`: they make the compiler write the class tables and both `Main` functions in the order of Fable.exe. It takes in the landed file of 0x00E20600, which brings its own three helpers. 0x0098E770 has the helper of HEAD. The check of foreign definitions stops at 49 of these names; FOREIGN_OK.tsv lists them one by one.
- **0x0070D390 calls `CAnimSet::Update` by its PDB name; the home 0x0070D030 still has the old one** (`?Update@CAnimSet@@QAEXABUCAnimSetUpdateInfo@@@Z`). C_NTEXT_2 renames the home and should land next. Another caller, 0x0070E8B0, uses the PDB name at HEAD already.
- **0x00733910 and 0x00733950 read `Anims` as two plain pointers,** `First` and `Last`, a switch of engine/CAnimationSet.h; the two names are descriptive. With `Anims.begin()` and `Anims.end()` 40 trials gave 64 to 83 bytes, never the code of Fable.exe, which reads one end before and one end behind the pushes of the functor. Both rows take the functor `CGetMaxComboStage` from the new header engine/CGetMaxComboStage.h.
- **0x00733950 has one inline function that no PDB has,** `GetComboChain`. The debug build calls `entry.GetComponent(&combo)` directly. Written that way, every trial gave 144 to 146 bytes of other code.
- **Three classes still stand in the rows themselves:** the list is at the end. No shared header has them.
- **0x006EBA60 keeps a short Leaf line.** The function stands in an unnamed namespace, so the line stops at the number of the file, as in the landed rows of this kind. The full name was given to the tools by hand.
- **9 shared headers change and one is new:** declarations, corrected signatures, one enum, two plain pointers in CAnimationSet and one small inline function (`CCombatManager::IsCreatureOuterRingPreferrer`) behind switches that are off by default. No layout changes. The list is below.

## What was wrong

The files of these rows defined 385 classes and enums of their own, 283 of them under a name that a shared header has (localdefs.py). 3 are left, none with a shared header. Many functions had names of helper classes (`CTCWeapon_Getters`, `CTCCombat_Methods`, `CRetailTree_erase009d7430`), of a class they do not belong to (`CAttachingThingsDialog::SetAttachingThingTypeName` for `CCombatManager::RegisterSequence`, `CFishCompOrganiser::SpeakConversationLine` for `CFH_Prisoner::MakeComment`, `CTCCarryable` for the set of bank reads) or names with an address in them.

## What to read

- **Combat manager:** 0x006EAB60 0x006EBA60 0x006EC7D0 0x006ED510 0x008B0D10, and the map of the dialogue manager 0x006EFC30 0x006F0A20 0x006F19A0 0x006F2350 0x006F2F60.
- **Weapons and speed of the strikes:** 0x005DA540 0x005DA5A0 0x005DA7F0 0x005DA850 0x005DAA40 0x005DAB10 0x005DAD60 0x006655A0 0x006A98D0 0x006D6530 0x006D6540.
- **Combat component and actions:** 0x00733690 0x00733910 0x00733950 0x00734570 0x00738D10 0x008574D0 0x00857520 0x008D8DD0, `CTCStealth` 0x00747790, `CTCLook` 0x00751B70.
- **Animation events:** the heap functions of the sorted event lists, 0x006FB960 to 0x006FCEA0; `CAnimateThing::UpdateCombinationAnimList` 0x0070D390.
- **Maps of the hero's morphs:** 0x0071FAC0 0x007203A0 0x007204B0 0x00720960.
- **Threaded files:** 0x0098E770 to 0x009902D0. The two `find` functions are member templates (one switch in stlport/fable_map.h).
- **Bank files:** 0x009CAE40 0x009D5630 0x009D5A90 0x009D5B60 and the set of waiting reads 0x009D7670 0x009D7A90 0x009D7B80 0x009D7E50; the symbol map 0x009E6270 0x009E72C0 0x009E7C70.
- **Lip sync:** 0x00A42DF0 0x00A42E70 are compiled with /Gr now (CATALOG_EDITS.tsv).
- **Quest scripts:** 0x00CFEE30 0x00D3A9B0 0x00D3ACE0. **Test scripts:** 0x00EF7800 to 0x00EF8780 are one file; the rows take in the file of 0x00EF84D0.

## Shared headers

| header | switch | rows that set it |
|---|---|---|
| engine/CAnimationSet.h | FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS | 0x00733910 0x00733950 |
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKING_CALLEES | 0x006ED510 |
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_OUTERRINGPREFERRER | 0x006EBA60 |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_GETBLOCKINGANIMATIONENTRY_DECL | 0x00733690 0x008D8DD0 |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_GETCOMBOMAXSTAGE_DECL | 0x00733910 |
| engine/CTCHeroExperience.h | FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED | 0x006655A0 0x006D6530 0x006D6540 |
| engine/CTCWeapon.h | FABLE_RETAIL_CTCWEAPON_SHEATHEANIMS_DECL | 0x005DA540 0x005DA5A0 |
| engine/CThingPlayerCreature.h | FABLE_RETAIL_CTHINGPLAYERCREATURE_GETHEROCOMBATDEF | 0x005DAB10 0x006A98D0 |
| engine/ECreatureAnim.h | FABLE_RETAIL_ECREATUREANIM_ALL | 0x008D8DD0 |
| fable_threaded_file.h | FABLE_RETAIL_CTHREADEDFILE_ADDOBJECT_DECL | 0x009D5A90 |
| stlport/fable_map.h | FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES | 0x0098E770 0x0098E7D0 0x0098EFF0 0x009902D0 |

engine/CGetMaxComboStage.h is new and has no switch; 0x00733910 and 0x00733950 include it. engine/ECreatureAnim.h gets the whole enum of the PDBs, 37 names; 0x008D8DD0 uses CREATURE_ANIM_BLOCKING.

engine/CTCCombat.h also gets the right signatures under two old switches: `HasAppropriateFollowingCombo` and `SetNextComboChainPos`. engine/CCombatManager.h declares `RegisterSequence` as private, as in the PDBs, under the old switch of RegisterCombatSequences. No row outside the kit sets these three old switches. C_NCURE_2 adds another switch to engine/CTCHeroExperience.h; the two changes apply one after the other.

## Switches that steer the compiler

- `FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS` (old switch) in 0x0071FAC0 0x007203A0 0x007204B0 0x00720960. Without it 0x00720960 is not equal (it differs from its third byte on), and all four objects hold a copy of `std::less<CCharString>::operator()` that differs from its home 0x0042AAB3.
- `FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30` (as at HEAD) in 0x0098E7D0. Without it the row is equal, but the object holds a differing copy of the vector function 0x00464ACE.

## Tests

- 74 rows have a test that runs the code of the row. 6 keep a test with a model (named on top).
- **Control.** 2,229 objects with one error each in the function of the row: the tests failed on 2,031.
- The 198 changed objects that pass are listed in controls.tsv, sorted by the kind of the instruction. They are not proven one by one.
- One error is: a jump turned round, a constant or a field offset changed, a store taken out.
- Every row with such a test has a control with at least one error.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours. Last line of exe.py: `rows 80 equal to Fable.exe 80 other bytes 0 other target 0`.
- **Copies that the rows use.** 0 used copies differ from their home (usedcopies.py, homes.py). One line of usedcopies.py names no home: 0x0098FE70, called by 0x0098E770. It is a row of this kit with a new name.
- **Copies outside the kit (step 6b).** @@STEP6B@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Call targets (step 4c).** @@CALLT@@
- **Things (ROWDATA).** @@ROWD@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Landing

- Queue subject: land: combat manager, weapons, threaded files and bank files stand on the shared classes under their real names
- Body: @@NALL@@ rows. The rows use the shared classes instead of classes written for one row, and have the names of the PDBs. 9 shared headers get declarations behind switches, one header is new. 74 rows have a test that runs the code of the row.

## Local classes that stay

| row | class | why it stays |
|---|---|---|
| 0x00733950 | CIsCombatAnimAppropriateFollowingCombo | search class, no shared header has it |
| 0x008D8DD0 | CModeBlock | no shared header has it |
| 0x0098E770 | CRemoveObjectFromPendingMapReference | the helper of the scaffolding, as at HEAD |
