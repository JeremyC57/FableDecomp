# C_ONE_01: 243 addresses get one name each

Account C kit. 182 rows (and 2 thin rows that include two of them), 5 respelled tests, 10 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Texts and tables are made and measured at d5d3f82560 and again at 8dc416d35d (no row, test or header of the kit changed between); built at 3716148568 (tables, census and tracker once more at 783765ce1d).

**On top: open work and what needs reading**

- **OPEN WORK, 79 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function. The old tests pass, but they do not link the row's object.
- **OPEN WORK, 3 rows call or refer to a copy that differs from its home, as at HEAD:** 0x00675820 0x00675980 (`std::__destroy_aux<CArray<CBodyPartMesh>*>`, home 0x00675850), 0x0091DD30 (`CIntelligentPointer<CThingCreatureBase>` scalar deleting destructor, home 0x004D6915). Name, bytes and targets of each copy are those of HEAD's object. The home stands before the copy in the link order for all of them, so the linker takes the home.
- **12 unused copies differ from their home, as at HEAD** (bytes and every target the same as in HEAD's object, compared one by one; nothing calls them, the kit does not change them): ~CArray<CBodyPartMesh> and its deleting destructor in 0x00675820 0x00675980, the first also in 0x0086E740 0x0086ECA0; _M_increment and PeekTC<CTCCreatureOpinionOfHero const> in 0x006D1E30; Release and the destructor of CDefPointer<CDefClassBase> in 0x007D8E20; IsIncludedInThingScans in 0x0092BF50; less<CCharString>::operator() in 0x009D34E0.
- **Copies without a home: 442 in 75 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 215 (no proof of the name); not found: 75; too short to search: 152.
- **Copies that still differ from another variant of the same name.** No trial gave the other variant with the own function and all copies with a home still right. Tried: optimize pragmas at the end of the file for 0x004638C8 0x004E0750 0x00584157 0x00462B4E, switches of the shared headers for `Release` in 0x005E1F30 and 0x00BC5E90 and for 0x004E0750. NOT tried: `Reset` in 0x00BC5E90 and `max` in 0x009CE050.

| Row | Copy | State |
|---|---|---|
| 0x004638C8 | `std::allocator<_List_node<CStringParserCommentBoundaries> >::allocate` | not found in Fable.exe; the variant of 0x004959E0's object is |
| 0x005E1F30, 0x00BC5E90 | `CIVCountedPointeeBase::Release` | not found; the variant of 19 objects is (0x00403610). 55 objects have the variant of these two rows |
| 0x00BC5E90 | `CIVCountedPointer<CEnginePersistentPrimitiveBase>::Reset` | not found; the variant of 9 objects is (0x0041BCD0). 18 objects have the variant of this row |
| 0x004E0750 | `CSubDefClassBase::operator=` | not found; the variant of 0x007D24F0's object is (0x00674180) |
| 0x00584157 | `CThing::HasTC`, `CThing::GetTC<CTCHero>` | neither variant found; HEAD's object of this row has the other one. With that one `CVectorMap::LowerBound` is wrong |
| 0x00462B4E | `std::_Construct<CBrainBehaviour>` | neither variant found; one HEAD object has the name (0x00467465), with the other one, so by the rule for the most objects that one would be right |
| 0x009CE050 | `std::max<unsigned int>` | neither found; the variant of the most objects (131 against 21) |

  "The variant of the same name" was compared against the about 1,960 HEAD objects at hand, not against all landed objects.
- **New `#pragma optimize` lines in 12 rows** (in brackets how many against HEAD; all between `#ifdef _MSC_VER` and `#endif`, none changes the own function, none is an inline control). Size mode for one template member that Fable.exe has in size mode, where the text is now an instance of the shared template or a specialisation of it: optimize("s") in 0x004A08D0 (`vector<CCharString>::clear`), 0x0057F092 (the `pair` constructor), 0x00579CFB, 0x006D1E30 (`GFLimitReturn`), 0x004EBACE (`CVectorMap::Sort`). A last line optimize("y", on), so that the copies of inline helpers have no frame, as in Fable.exe: 0x0065B6DD 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA; 0x0065F4E2 and 0x0065F50A have optimize("s", on) once more before it.
- **98 rows change in names only:** their object is HEAD's byte for byte, only symbol names differ. 94 of them keep the old test too (MODEL_TESTS.tsv, reason "names only"). Five rows have a test that links their object: 0x00401296 0x0056C840 0x006A8BE0 0x008913F0 0x00BC64D0.
- **Classes that stood at HEAD:** 72 rows still define classes of their own that have a shared header (127 class names, 230 pairs, LOCAL_KEPT.tsv). They stood there before, some under another name. Seven that the names of the kit would have made were replaced by the shared headers: `EObjectAugmentationType` 0x004E8CE9, `EHeroAbility` 0x00579CFB, `CTCInventoryBase` 0x005BCA46, `EAnimComponent` 0x005E26E0 0x005E2E00 0x005E3AD0, `CIVCountedPointer` 0x005E26E0 0x005E2E00.
- **14 rows take their types from the shared headers** (stlport/fable_containers.h, fable_map.h, fable_list_base_decl.h) instead of local stand-ins (`std::vector`, `std::pair`, `std::list` and its base) that stood in two or more files: 0x0047747C 0x004E249B 0x004E910F 0x00517650 0x0056C820 0x0056C840 0x00580500 0x005810AE 0x00581376 0x00625630 0x00644CE2 0x00671160 0x006724F0 0x00850240. No header changed for them. `kit/local_models.py` ends OK.
- **Eight more rows take the shared headers** (30 Dec; each one's own class had the name of a class that a shared header has): 0x004C6080 `CBulletTimeManager` (new switch `FABLE_RETAIL_CBULLETTIMEMANAGER_PREPAREFORLOAD`, one declaration), 0x004E8CE9 `std::map`, 0x0050EE40 `CFileLargeThemePalette` (engine/CFileFormatBrush.h, new switch `FABLE_RETAIL_CFILELARGETHEMEPALETTEENTRY_CTOR_BODY`: the constructor of the entry has its body, because Fable.exe expands it there), 0x00550C60 `std::_Rb_tree`, `std::map` and `std::vector`, 0x00579CFB `std::pair`, 0x005E26E0 `std::pair`, `random_access_iterator_tag` and `CKeyPairCompareLess`, 0x006A73C0 `CThingFilter_IsInCreatureFOV` (engine/NTargeting_ThingFilters.h), 0x009CE050 `CBankFile`, `CCRC`, `CVectorMap` and the containers.
- **Six class names have no shared header** (`local_models.py` prints them as REVIEW, each stands in one file only): `SFind` 0x004B14F0 (a holder for the row's own search function), `CCountedPointee` 0x005E2E00 (a counted object with its two slots), `CCountedPointer_Row` 0x0062EDD0 (the 8 bytes of a counted pointer), `CThingMapInfoAccess` 0x006393D0 (opens the protected nested class of engine/CThingMapManager.h), `CThingFilter_IsAnAlly` 0x006A7A40 and `CThingFilter_IsRegionEntranceActive` 0x006A8BE0 (two filters that engine/NTargeting_ThingFilters.h does not hold).
- **LATER_ROWS.tsv:** 0x004E8CE9 still has its own `CWeaponDef`, as at HEAD; engine/CWeaponDef.h was not tried.
- **Declarations without layout and casts:** 18 rows declare 21 classes without layout (instead of a stand-in that stood at HEAD); 31 rows have 41 casts that HEAD's text does not have.
- **0x008645E0:** `IsAwareOfThingImplementation` is a function in an unnamed namespace; the rows 0x008645E0 and 0x00864D00 have a copy of their own and call it at 0x00864250. The checker `exe.py` reports one name at two addresses for both rows; all bytes and targets are equal. File-local, no double.
- **27 of the 120 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller; 93 are instances of a template whose form follows from the types of the users. A second reader has read the 27 and accepted them: all are template instances whose types follow from their users.
- **0x00517650 0x00669DF0 0x00850240 keep the placeholder that HEAD has** (decision 20 of the owner). No PDB name was found for them.
- **Header proof at f8b051176a:** 2,877 landed rows read the changed headers; their preprocessed texts, source and test, with the line numbers of the asserts, are the same with the headers of this kit: 0 differ.
- **146 rows left the kit on 30 Dec** (logs/ROWS_OUT.tsv). They had no changed text and stood here only because engine/CTCInventoryAbilities.h moved their assert lines. That header's text, with the two switches that rows of this kit use, lands with C_NCURE_6, and this kit no longer changes it. **This kit lands after C_NCURE_6.**

## What it does

- 196 addresses with more than one name, or with a stand-in, keep one: the home gets the proven name (or the home had it and its callers take it). 32 of kind A, 51 of kind B, 113 of kind D (names1/PLAN.md).
- 0x00864250 joined the planned rows: it was the last landed row that called 0x00661600 by its made-up name (`CanSeeOrSmellPerceivedThing`, now `IsThingPerceived` as in both PDBs).
- 0x005FE830 had a stand-in (`Dest_val`). It is `CTCInventoryMap::FindMarkerPositionsForActiveRegion`, a private member in all three PDBs; in FableWin.exe (0x0208E840) it is the only caller of `FindTeleportsForActiveRegion` and calls the same two functions as 0x005FE830.
- 0x006D4CE0 joined too (the check of names that leave, `taken.py`, stops on it with one line; the coordinator accepted it: the name does not leave the program, it stays with its home 0x005CBDBD): HEAD gives it the name of 0x005CBDBD (`IS_THING_DEAD<CThing *>`, whose caller 0x005CA68E passes a `CThing *`). It gets `IS_THING_DEAD<CThingBuilding *>`: one PDB (FableWin 0x02498B60, directly behind the functions of CTCFollowed, where Fable.exe has this address). No row calls it. Found by the pre-check (one name, one address).
- **Cures for step 6b of the gate** (the reader found 20 clashes with used copies in landed rows; now 0):
  - 0x00462CA2 0x0056C820 0x0056C840 0x005E0940 are members of templates: written as instances of the shared template, pick-any. 0x00661600 `IsThingPerceived` is inline (tc_perceive_thing.hpp line 41), pick-any; its line stands in the MAY list of home_change.py and in HOME_CHANGE.tsv. So does 0x006A92B0, the constructor of `CJoystick::CInitRumble`, inline in engine/CJoystick.h.
- Homes that go from strong to pick-any because they are now what they are in retail, instances of the shared templates (step 7d: "template"): 0x00462B4E 0x004638A1 0x00467062 0x00476F4F 0x004B99E0 0x004BA100 0x004C1F80 0x004C2000 0x004C2C70 0x004C2D10 0x004CBE80 0x004D0F80 0x004D24F0 0x004DBE8E 0x004EBACE 0x00516F80 0x00528610 0x00567EA0 0x00579CFB 0x0057F092 0x00580407 0x00580500 0x005810AE 0x00581376 0x005CBDBD 0x005E26E0 0x00615520 0x0062EE60 0x00655125 0x00655BA9 0x00655BE9 0x00655C34 0x00655FB0 0x0065F359 0x0065F3FE 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA 0x0065FD14 0x0066051F 0x00673CA0 0x00675790 0x00680DC0 0x006813A0 0x0086E770 0x0086E920 0x0086E950 0x009D34E0 0x00ADC120.
  - 0x008645E0 `IsAwareOfThing` is ordinary (ai_helpers.cpp 148-150), strong. 0x00864250 only declares it: nothing is respelt in that row, a function that it held beside its own is gone. The build got it on its `--model` list (rows without a respelt name), so its unchanged own function is proven by leafeq.py; 0x00864D00 joined: it expands the body in place and defines no second copy.
  - 0x005E07F0 0x005E26E0 (destructor of `CIVCountedPointer<CAnimComponentBase>`, home 0x005E0110) and 0x00D766C0 (`vector<float>::clear`, home 0x0049BAE0): their unused copies differed from the home; now equal, or no longer made.
  - 0x00675980 and 0x0086ECA0 joined with their thin rows 0x00675820 and 0x0086E740: their copies of 0x00675790 and 0x0086E920 called the assignment of `CArray<CBodyPartMesh>`; it is `vector`'s, as in the home. Own functions unchanged.
  - Out of the kit, for C_ONE_15 (texts and what was tried: names1/later/C_ONE_15): 0x005F8992 0x005F9714 0x005F9C88 with row 0x005F9E60 (differing copies in 0x005F1B10 and 0x005EEFF2), and 0x006A4DF0 `IsInRange` with row 0x008445A0 (0x00854DD0 holds a body of its own; without it one addition of its own function changes its operand order, 24 spellings tried).
- 46 more addresses had a second name only in the binding table. No landed object binds it: 51 delete lines (TABLE_ADD.tsv, proof logs/TABLEONLY.tsv). 0x007100A0, 0x00807B70 and 0x00A0CCD0 were clean already.
- **54 of the 77 lines of TABLE_ADD.tsv stand in TABLE_CHANGES.tsv**, put there by a script right after the packer (`after_finish.sh` of the lane; no tool of the repository reads TABLE_ADD.tsv). Three of them (0x004CFCF0 0x004CFCB0 0x004B9480) `respell_batch` would hold back, because 0x0071EC60 has no census entry; its object does not hold the spellings.
- **RESIDUAL_ADD.txt stands behind RESIDUAL_OK.tsv** (same script): 32 deleted spellings whose bare name also stands in other sources. Same proof as `respell_batch` gives, by `names1/resid.py`: no landed row with the name binds the spelling at that address. Five rows without a census entry (RESIDUAL_OWN.tsv) were compiled and their symbols read.

## Headers (new switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way |
|---|---|
| engine/CAppearanceModifierGraphics.h | 2,983 |
| engine/CCategory.h | 1,008 |
| engine/CSubtitleRenderer.h | 433 |
| engine/CQuestManager.h | 316 |
| engine/CThingManager.h | 194 |
| engine/CTCInventoryMap.h | 100 |
| engine/CEnvironmentSpellEffectInterpolator.h | 99 |
| engine/CBulletTimeManager.h | 43 |
| engine/CFileFormatBrush.h | 22 |
| engine/CTimeAppearanceFadeDef.h | 8 |

- **Step 3d of the gate, run ahead (30 Dec): 23 of the prepared delete lines were wrong and are out.** Landed rows outside the kit still define or refer to those names. 21 lines of the binding table stay as at HEAD, 2 get another witness (0x006755A0 from 0x00675770, 0x004AB490 from 0x0063E950), because their witness is a row of the kit. So 20 addresses keep two names for now, and the counts were 242 addresses, not 262; with 0x00856AC0 (its letter is the one of the PDBs now) 243. A later kit takes them together with the outside rows. After that: pre-check passed, step 3d without a stop.

## Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: 184 of 184 rows EQUAL, the two thin rows included (`retail.sh`); `exe.py`: 184 of 184 equal, 0 other targets. The objects of 176 rows are those of the last built stage, whose texts did not change; the 8 rows of 30 Dec are new.
- 0x00864250 has an own name with the number of an unnamed namespace, which follows from the compile path. `exe.py` finds it only with the object's own spelling, and then it is equal; `aligncheck.py` has no such way. Its own function has the bytes of HEAD's object; the object no longer defines `IsAwareOfThing`, and one name differs: `IsThingPerceived`.
- Class tables: 178 rows, no stop. No `scalar deleting destructor` without a home.
- Helpers that make the compiler emit a function: `MakeSome` (0x00567EA0), `EmitConstructor` (0x006A92B0), `UseHandle` (0x00BC5E90), `~PairArray` (0x0056C820 0x0056C840), `ReferencePerceived` (0x00661600).
- 0x004638A1 0x00462B4E 0x004D0F80 0x004D24F0 0x006813A0 get `/alternatename` linker lines from a shared header that stands at HEAD.
- Pre-check without a build: at d5d3f82560 `KIT_C_ONE_01_PRECHECK_PASS` with 261 moves of 261. Again at 8dc416d35d with 0x005FE830: 262 moves of 262; the only one that ended otherwise than predicted is 0x005FE830 (its catalog line still had the stand-in; the kit writes that line at the build). 0 names gained outside, 0 names left without an address while an outside row holds them, names with several addresses 19 (HEAD 19).
- Type records of Ego_r.pdb and FableWin.pdb read for the member names of the kit (names1/typerec.py, names1/typerecord_check.tsv): every member whose class has a record stands in its method list; five names have a class without a record.
- Step 6b ahead of the build, at f8b051176a on the present texts (the official `sd7.sh`, 184 objects with the two thin rows, 2,230 landed objects compiled with the kit's headers): 0 clashes, 99 pick-any copies outside identical, 2 old debts of HEAD.
- New `#pragma optimize` lines stand in an `_MSC_VER` block (`msvcguard.py`: 0 open).

## Not checked

- Errors put into the built objects.

**Gate.** The builder's check (LAND_BUILDER=1: steps 0 to 6b and the tracker) passed on FullDecomp-C f8b051176a; stage sha 94d3c79c386c5574c62ef3042eb40d8770e6508a.

## Landing

- Old tests that stay (rule of 29 Dec 19:00 for the C_ONE kits): the old test of a row may stay when its own function equals Fable.exe, bytes and every target, at HEAD and now, no flag changes, and every new or changed copy with a home equals Fable.exe there. Each copy without a home must not be called by the row's own function, also not through another copy; its bytes are searched in Fable.exe (found, not found, too short); where HEAD's objects hold the same name with other bytes, the row uses the variant that Fable.exe has, else the variant of HEAD's object of the same row, else that of the most objects. What still differs is named on top with address and symbol. These rows are open work, not evidence and not passed tests.
- Queue subject: `land: 243 addresses that had several names, or a stand-in, keep one name each (C_ONE_01)`
- Body: `Homes take the names of the PDBs or of the templates that they are, and their callers use the same names. 46 of the addresses had their second name only in the binding table. The headers only gain switches that are off by default. No own function changes a byte.`
