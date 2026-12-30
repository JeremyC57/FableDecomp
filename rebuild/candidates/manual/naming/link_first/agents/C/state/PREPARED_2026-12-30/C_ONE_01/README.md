# C_ONE_01: 262 addresses get one name each

Account C kit. 178 rows (and 2 thin rows that include two of them), 5 respelled tests, 9 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Texts and tables are made and measured at d5d3f82560 and again at 8dc416d35d (no row, test or header of the kit changed between); built at BUILTSHA, gated at GATEDSHA.

**On top: open work and what needs reading**

- **OPEN WORK, 78 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function. The old tests pass, but they do not link the row's object.
- **Copies without a home: 419 in 79 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 208 (no proof of the name); not found: 74; too short to search: 137.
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
- **99 rows change in names only:** their object is HEAD's byte for byte, only symbol names differ. 95 of them keep the old test too (MODEL_TESTS.tsv, reason "names only"). Five rows have a test that links their object: 0x00401296 0x0056C840 0x006A8BE0 0x008913F0 0x00BC64D0.
- **Classes that stood at HEAD:** 74 rows still define classes of their own that have a shared header (130 class names, 234 pairs, LOCAL_KEPT.tsv). They stood there before; none is new. Seven that the names of the kit would have made were replaced by the shared headers: `EObjectAugmentationType` 0x004E8CE9, `EHeroAbility` 0x00579CFB, `CTCInventoryBase` 0x005BCA46, `EAnimComponent` 0x005E26E0 0x005E2E00 0x005E3AD0, `CIVCountedPointer` 0x005E26E0 0x005E2E00.
- **Declarations without layout and casts:** 18 rows declare 21 classes without layout (instead of a stand-in that stood at HEAD); 31 rows have 41 casts that HEAD's text does not have.
- **0x008645E0:** `IsAwareOfThingImplementation` is a function in an unnamed namespace; the rows 0x008645E0 and 0x00864D00 have a copy of their own and call it at 0x00864250. The checker `exe.py` reports one name at two addresses for both rows; all bytes and targets are equal. File-local, no double.
- **27 of the 120 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller; 93 are instances of a template whose form follows from the types of the users. A second reader has read the 27 and accepted them: all are template instances whose types follow from their users.
- **0x00517650 0x00669DF0 0x00850240 keep the placeholder that HEAD has** (decision 20 of the owner). No PDB name was found for them.
- **Header proof, run once at 0ab0bf9a15 over the 9 headers** (the headers have not changed since): 3,725 rows read them, 142 preprocessed texts differ, only in line numbers inside the names of the assert macros. The 141 of them outside the kit were compiled with both header sets: 139 objects are the same, 2 (0x005BF32D 0x00621A20) differ in the number of a local `$L` label. 23 tests that read them were compared as text only, with the same result.

## What it does

- 196 addresses with more than one name, or with a stand-in, keep one: the home gets the proven name (or the home had it and its callers take it). 32 of kind A, 51 of kind B, 113 of kind D (names1/PLAN.md).
- 0x00864250 joined the planned rows: it was the last landed row that called 0x00661600 by its made-up name (`CanSeeOrSmellPerceivedThing`, now `IsThingPerceived` as in both PDBs).
- 0x005FE830 had a stand-in (`Dest_val`). It is `CTCInventoryMap::FindMarkerPositionsForActiveRegion`, a private member in all three PDBs; in FableWin.exe (0x0208E840) it is the only caller of `FindTeleportsForActiveRegion` and calls the same two functions as 0x005FE830.
- 0x006D4CE0 joined too (the check of names that leave, `taken.py`, stops on it with one line; the coordinator accepted it: the name does not leave the program, it stays with its home 0x005CBDBD): HEAD gives it the name of 0x005CBDBD (`IS_THING_DEAD<CThing *>`, whose caller 0x005CA68E passes a `CThing *`). It gets `IS_THING_DEAD<CThingBuilding *>`: one PDB (FableWin 0x02498B60, directly behind the functions of CTCFollowed, where Fable.exe has this address). No row calls it. Found by the pre-check (one name, one address).
- **Cures for step 6b of the gate** (the reader found 20 clashes with used copies in landed rows; now 0):
  - 0x00462CA2 0x0056C820 0x0056C840 0x005E0940 are members of templates: written as instances of the shared template, pick-any. 0x00661600 `IsThingPerceived` is inline (tc_perceive_thing.hpp line 41), pick-any; its line stands in the MAY list of home_change.py and in HOME_CHANGE.tsv. So does 0x006A92B0, the constructor of `CJoystick::CInitRumble`, inline in engine/CJoystick.h.
  - 0x008645E0 `IsAwareOfThing` is ordinary (ai_helpers.cpp 148-150), strong. 0x00864250 only declares it: nothing is respelt in that row, a function that it held beside its own is gone. The build got it on its `--model` list (rows without a respelt name), so its unchanged own function is proven by leafeq.py; 0x00864D00 joined: it expands the body in place and defines no second copy.
  - 0x005E07F0 0x005E26E0 (destructor of `CIVCountedPointer<CAnimComponentBase>`, home 0x005E0110) and 0x00D766C0 (`vector<float>::clear`, home 0x0049BAE0): their unused copies differed from the home; now equal, or no longer made.
  - 0x00675980 and 0x0086ECA0 joined with their thin rows 0x00675820 and 0x0086E740: their copies of 0x00675790 and 0x0086E920 called the assignment of `CArray<CBodyPartMesh>`; it is `vector`'s, as in the home. Own functions unchanged.
  - Out of the kit, for C_ONE_15 (texts and what was tried: names1/later/C_ONE_15): 0x005F8992 0x005F9714 0x005F9C88 with row 0x005F9E60 (differing copies in 0x005F1B10 and 0x005EEFF2), and 0x006A4DF0 `IsInRange` with row 0x008445A0 (0x00854DD0 holds a body of its own; without it one addition of its own function changes its operand order, 24 spellings tried).
- 66 more addresses had a second name only in the binding table. No landed object binds it: 74 delete lines (TABLE_ADD.tsv, proof logs/TABLEONLY.tsv). 0x007100A0, 0x00807B70 and 0x00A0CCD0 were clean already.
- **The 77 lines of TABLE_ADD.tsv stand in TABLE_CHANGES.tsv**, put there by a script right after the packer (`after_finish.sh` of the lane; no tool of the repository reads TABLE_ADD.tsv). Three of them (0x004CFCF0 0x004CFCB0 0x004B9480) `respell_batch` would hold back, because 0x0071EC60 has no census entry; its object does not hold the spellings.
- **RESIDUAL_ADD.txt stands behind RESIDUAL_OK.tsv** (same script): 42 deleted spellings whose bare name also stands in other sources. Same proof as `respell_batch` gives, by `names1/resid.py`: no landed row with the name binds the spelling at that address. Five rows without a census entry (RESIDUAL_OWN.tsv) were compiled and their symbols read.

## Headers (new switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way |
|---|---|
| engine/CAppearanceModifierGraphics.h | 2,440 |
| engine/CCategory.h | 873 |
| engine/CSubtitleRenderer.h | 355 |
| engine/CQuestManager.h | 268 |
| engine/CThingManager.h | 153 |
| engine/CTCInventoryAbilities.h | 108 |
| engine/CTCInventoryMap.h | 89 |
| engine/CEnvironmentSpellEffectInterpolator.h | 87 |
| engine/CTimeAppearanceFadeDef.h | 4 |

## Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: 180 of 180 rows EQUAL, the two thin rows included (`retail.sh`); section alignment as in Fable.exe: 177, not read: 0x00864250 (below); `exe.py` 175 equal, 3 name matters of the unnamed namespace (0x00864250; 0x008645E0 and 0x00864D00, above).
- 0x00864250 has an own name with the number of an unnamed namespace, which follows from the compile path. `exe.py` finds it only with the object's own spelling, and then it is equal; `aligncheck.py` has no such way. Its own function has the bytes of HEAD's object; the object no longer defines `IsAwareOfThing`, and one name differs: `IsThingPerceived`.
- Class tables: 178 rows, no stop. No `scalar deleting destructor` without a home.
- Helpers that make the compiler emit a function: `MakeSome` (0x00567EA0), `EmitConstructor` (0x006A92B0), `UseHandle` (0x00BC5E90), `~PairArray` (0x0056C820 0x0056C840), `ReferencePerceived` (0x00661600).
- 0x004638A1 0x00462B4E 0x004D0F80 0x004D24F0 0x006813A0 get `/alternatename` linker lines from a shared header that stands at HEAD.
- Pre-check without a build: at d5d3f82560 `KIT_C_ONE_01_PRECHECK_PASS` with 261 moves of 261. Again at 8dc416d35d with 0x005FE830: 262 moves of 262; the only one that ended otherwise than predicted is 0x005FE830 (its catalog line still had the stand-in; the kit writes that line at the build). 0 names gained outside, 0 names left without an address while an outside row holds them, names with several addresses 19 (HEAD 19).
- Type records of Ego_r.pdb and FableWin.pdb read for the member names of the kit (names1/typerec.py, names1/typerecord_check.tsv): every member whose class has a record stands in its method list; five names have a class without a record.
- Step 6b ahead of the build, before the last nine texts changed (the official `sd7.sh`, 180 objects with the two thin rows, 2,050 landed objects compiled with the kit's headers): 0 clashes, 99 pick-any copies outside identical, 2 old debts of HEAD.
- New `#pragma optimize` lines stand in an `_MSC_VER` block (`msvcguard.py`: 0 open).

## Not checked

- The build, the links, the gate itself, and errors put into the objects.
- The 48 landed rows without an entry in the object census at the base (none is a row of this kit).
