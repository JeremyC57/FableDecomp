# C_WSCRIPT_1: the template copies of 93 rows are the ones of Fable.exe

Account C kit (second builder machine). 93 changed rows (54 functions of STLport trees, lists and vectors, 39 others: user interface, inventory, village tasks; 0x0041DB64 to 0x00943AA0). Five shared headers get one switch each, off by default. Two rows get the compiler flag `/d2inlS20`. No new row. No own function changes a byte and none changes its name. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 130 in 93 rows | 0 |
| unused | 83 in 61 rows | 1, as at HEAD |

**On top: what needs reading**

- **Tests: 10 rows keep a landed test that does not link the row's object** (`MODEL_TESTS.tsv`). In these rows the own function is as at HEAD and only template copies change, each to the bytes of Fable.exe (`logs/co.tsv`). Their tests compile and pass; they are open work, not evidence. The other 83 rows have tests that run the function out of the row's own object; 82 of them are new, 0x00864FF0 keeps its landed one with two checks more.
- **Five shared headers, one switch each, off by default** (section 3): `CFrontEndManager.h`, `CNewFrontendGameComponent.h`, `CTCInventoryExperience.h`, `CAbilityDef.h`, `CAIStateGroup_NonVillageGuardPatrol.h`. They add declarations and three small inline functions, no member and no layout change. 3,008 rows read one of them in their source or test; with the switches off the preprocessed text of none of them changes (`logs/readers.log`; 5 rows that include the source of another row show only another path in `__FILE__`, which comes from the trial tree, `logs/rdpath.log`).
- **Two rows get `/d2inlS20`** (`CATALOG_EDITS.tsv`): 0x0045DC78 and 0x005796FE, `_M_insert` of two STLport trees. Fable.exe expands `_Construct` in `_M_create_node` (0x0045D901, 0x005794A1; 34 bytes each). Without the flag these copies have 32 bytes and call it. The own functions have their 136 bytes both ways. The landed sister 0x0045E0FA has the same flag for the same reason.
- **0x004940AC is not here.** It goes with C_NTEXT_8, with the same text.
- **One unused copy differs, with the same bytes as at HEAD:** `CThing::HasTC` 0x004118C0 in 0x005C47D5 (8 bytes that jump to `bitset::test`, which Fable.exe has expanded). Nothing in the object refers to it.
- **Two switches in 0x00794D90 are scaffolding, not retail's text.** The unit is speed-optimized, and two copies in it are size-optimized in Fable.exe: `_Rb_global<bool>::_M_increment` 0x004292C0 (44 bytes, 54 without its switch) and the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` 0x004D6915 (28 bytes, 30 without its switch). Both switches are landed ones of the shared headers (`FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27`, `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`).
- **One address, two names, as at HEAD:** the class table in 0x006B1960 names its slots 0x006B1580 and 0x006B15C0 `CAtmosProcess::CMyAtmosMap::GetBlockValue` and `::GetBlockHeight` (the class name is in Fable.exe's type information); the rows of these two addresses, which are not in this kit, write `CMyAtmosMap` without `CAtmosProcess`. LATER_ROWS: 0x006B1580, 0x006B15C0.
- **No row is a script Main** or has an endless loop, so the loop form of the script Mains has no use here. No row has an `inline_depth` region, a helper or a named variable that is there only for a destructor call.

The three tests of the owner, in one line each: *matches retail:* the own functions are equal to Fable.exe in 93 of 93 rows, with the target of every reference (`logs/retail.tsv`), and no used copy differs any more. *Behaves as retail:* 83 tests run the rows' own functions. *Clean portable C++:* no assembler, no `volatile`; 27 rows lost local classes for shared headers, 65 lost a `#pragma optimize("y", off)`, two gained a compiler flag.

**Pairs of HEAD that the check before the build let through: two names.** `CCountedPointer<CComponent>::DeleteData` 0x00428B10 in ten rows and `CDefClassBase::GetSubDef<CWeaponDef>` 0x0042B1A6 in 0x005C47D5: pick-any copies beside a strong home. HEAD has the same. What let them through is one early check of this builder's own build line (clash_t.py, before the build; the user's answer of 2026-12-28 for it: "Let old ones through"): it passes only pairs that HEAD has with the same name, home, row and selections. The full gate is unchanged and knows no such list; its step 6b compares with HEAD by itself: in the trial before the build it gave 0 clashes and 10 debts of HEAD.

## 1. The cause and the cure

VC7.1 compiles the template copies of a file with the settings at its end, and an ordinary inline function of a header with the settings where the header stands. Fable.exe has these copies in size mode, without a frame pointer.

- **65 rows lose `#pragma optimize("y", off)`.** It gave every copy a frame pointer that the homes do not have. The own functions keep theirs: size mode does that alone.
- **19 rows end with `#pragma optimize("s", on)`** under `_MSC_VER`. Their own functions are speed-optimized, the copies in them are size-optimized in Fable.exe.
- **13 rows leave the destructor of `CAction` to its home** (0x0053FD00, switch `FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26` of the shared header). Their copy called another list destructor than Fable.exe does.
- **0x005C47D5** takes `CVectorMap::LowerBound` with the speed-mode switch of its header, as its home has it.
- **Five rows switch to size mode behind the STLport headers** (0x0042B4C3, 0x0056F30B, 0x005726A0, 0x00584B86, 0x005F0DC5): the two `operator!=` 0x0041C7C0 and 0x0041C830 and `_M_incr` 0x0041C7A0 are speed-optimized in Fable.exe. Their unused copies are equal now.
- **0x0054E980 and 0x00541120** have `__copy_trivial` 0x00405BA0 as an inline `__fastcall` function, as Fable.exe does (switch `FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW` of the shared header). The own functions expand it, the size-optimized copy of `vector<CComponent*>::erase` 0x00485468 calls it and has its 35 bytes. Without the switch the copy has 40 bytes (42 at HEAD in 0x0054E980).
- Comments that named the pragma are corrected, and every row has its whole symbol in the `Leaf` line.

## 2. Evidence

- Checks before the gate, with the kit applied at PREBASE: STEPS
- Against Fable.exe on the built objects: `logs/retail.tsv`, `logs/exe.txt`.
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.
- **Error control:** in each own function up to eight places are changed, one at a time (a field, a small number, a condition). 536 errors in 83 rows, 524 noticed; in 72 rows all are (`CONTROL.tsv`, with the reason for each one that is not noticed). Each test notices at least one, passes first without an error, and none links without the row's object.
  Not noticed: a jump that is never taken because the two bytes compared before it always differ (0x0042C082, 0x0042C1C1, 0x0042C300 and 0x0042D2C6 at +0x11D); the null distance pointer that `__copy` never reads (0x0053CD69, 0x005798A3, 0x0057FD32, 0x0058034C); the place on the stack for an iterator that `erase` gives back and nobody reads (0x0053C7D9 at +0xA); filler instructions before a loop (0x00794D90 at +0x9D, never executed, and 0x00864FF0 at +0xD3, whose jump then meets a `nop` before the same loop); the backward link of a list head that is given back next (0x00864FF0 at +0xBB)
  The test of 0x00584B86, the newest, was also run against 40 changed places and with each of the 34 stores of the function taken out, one at a time: all are noticed (`logs/control_00584b86.txt`).
- Class tables, gate step 6: STEP6.
- Names: no address moves in the name tracker. The access letters are the PDBs' in all 1,250 names. Of the 93 own names, 41 stand in two or three of the PDBs (Ego_r, FableWin, Ego_d); the other 52 are spellings of STLport templates or take an STLport type, which these PDBs do not list. All are the names of HEAD.
- New strong names: 0. Selections of the rows: none changed. Rows outside the kit that include a source of it: 0.

## 3. Local classes and headers

These rows now stand on shared headers: STLport's tree in 0x0042C082, 0x0042C1C1, 0x0042C300, 0x0045DC78, 0x005796FE and 0x00579958 (170 to 428 lines a file less), its vector in 0x00493FF8, 0x004941F2, 0x004E3526, 0x0053CD69, 0x005798A3, 0x0057FD32 and 0x0058034C, and engine classes in 0x004695B3, 0x0042E98F, 0x004E5B21, 0x005331A0, 0x0056F177, 0x0056F30B, 0x00584B86, 0x006B1960, 0x009106E0, 0x0093CA60, 0x0093CAB0, 0x0093CB20, 0x00541120 and 0x00794D90. In 0x0056F30B the number 0x4A is `MESSAGE_EVENT_LEAVING_EXPERIENCE_SPEND_SCREEN` now.

Four of them needed a declaration that the shared header did not have. Each stands behind its own switch, with the name, the access and the form (not virtual) of the PDBs, found by a raw search of the three files:

| Row | Header | Switch | What it adds |
|---|---|---|---|
| 0x0042E98F | `CFrontEndManager.h` | `FABLE_RETAIL_CFRONTENDMANAGER_INIT` | `Init` 0x005958F5 (three PDBs); `SetGameComponent` and `SetQuitFromGame` (FableWin.pdb, Ego_d.pdb), inline: FableWin.pdb has them on lines 86 and 58 of `ui_frontend_manager.hpp`, Fable.exe expands both here |
| 0x0042E98F | `CNewFrontendGameComponent.h` | `FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_INITIALISE` | `InitialiseGraphics` 0x0042DDB3, `InitialiseSounds` 0x0042E17C, `InitialiseInput` 0x0042DEC5, private (three PDBs) |
| 0x0056F177 | `CTCInventoryExperience.h` | `FABLE_RETAIL_CTCINVENTORYEXPERIENCE_STATPIC` | `GetExperienceStatPic` (three PDBs) |
| 0x00584B86 | `CAbilityDef.h` | `FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME` | `StatGetTypeName` (FableWin.pdb, Ego_d.pdb), inline: line 13 of `ability_def.hpp` |
| 0x0093CAB0 | `CAIStateGroup_NonVillageGuardPatrol.h` | `FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_FINDNEXT` | `FindNextGuardPatrolPosition`, private (three PDBs) |

The own functions of these rows are equal to Fable.exe with the shared classes (256, 248, 854 and 104 bytes) and no copy differs. In 0x0042E98F the renamed second `CFrontEndManager` is gone, and the row no longer writes the members of that class itself.

Local classes that stay, as at HEAD: five, all in one row (`logs/localdefs.txt`). All were tried:

| Row | Class | What the try gave |
|---|---|---|
| 0x006B1960 | `CDefPointeeBase`, `CDefPointer`, `CSoundDef`, `CDefinitionManager`, `CGameDefinitionManager` | with the header of `CDefPointer` the function has 203 bytes, not 185; the others stand on it |

`CDefClassBase::GetSubDef` stands in two rows, 0x005C47D5 and 0x005C5F11: as at HEAD, one and the same text. A later kit, C_GETSUBDEF_4, replaces the lookups.

## 4. Not checked

- The order of functions in a linked image.
- In rows whose text did not change, casts that HEAD has were not tried away.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

NONAMELINE

## Copies that differ from their landed function at HEAD already

NEQOLD

## Landing
- Queue subject: `land: the template copies of 93 rows are the ones of Fable.exe (C_WSCRIPT_1)`
- Body: `STLport trees, lists and vectors and 39 functions of the user interface, the inventory and the village tasks lose the compiler settings that spoiled their copies of shared functions: used copies that differ go from 130 to 0. No own function changes a byte. 82 new tests; 27 rows use shared headers in the place of local classes. Five shared headers gain a switch that is off by default, two rows the flag /d2inlS20.`
