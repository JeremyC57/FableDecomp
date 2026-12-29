# C_WSCRIPT_1: the template copies of 93 rows are the ones of Fable.exe

Account C kit (second builder machine). 93 changed rows (54 functions of STLport trees, lists and vectors, 39 others: user interface, inventory, village tasks; 0x0041DB64 to 0x00943AA0). Five shared headers get one switch each, off by default. Two rows get the compiler flag `/d2inlS20`. No new row. No own function changes a byte and none changes its name. Built with `respell_batch.py prep / build` at ff8cc12b1e, gated at 17b8cb046b.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 130 in 93 rows | 0 |
| unused | 83 in 61 rows | 1, as at HEAD |

**On top: what needs reading**

- **Tests: 10 rows keep a landed test that does not link the row's object** (`MODEL_TESTS.tsv`). In these rows the own function is as at HEAD and only template copies change, each to the bytes of Fable.exe (`logs/co.tsv`). Their tests compile and pass; they are open work, not evidence. The other 83 rows have tests that run the function out of the row's own object; 82 of them are new, 0x00864FF0 keeps its landed one with two checks more.
- **Five shared headers, one switch each, off by default** (section 3): `CFrontEndManager.h`, `CNewFrontendGameComponent.h`, `CTCInventoryExperience.h`, `CAbilityDef.h`, `CAIStateGroup_NonVillageGuardPatrol.h`. They add declarations and three small inline functions, no member and no layout change. 3,058 rows read one of them in their source or test; with the switches off the preprocessed text of none of them changes (`logs/readers.log`; 7 rows that include the source of another row show only another path in `__FILE__`, which comes from the trial tree, `logs/rdpath.log`).
- **Two rows get `/d2inlS20`** (`CATALOG_EDITS.tsv`): 0x0045DC78 and 0x005796FE, `_M_insert` of two STLport trees. Fable.exe expands `_Construct` in `_M_create_node` (0x0045D901, 0x005794A1; 34 bytes each). Without the flag these copies have 32 bytes and call it. The own functions have their 136 bytes both ways. The landed sister 0x0045E0FA has the same flag for the same reason.
- **New inline control in 15 rows, one device:** `#pragma optimize("s", on)` at the end of the file, under `_MSC_VER`. It compiles the template copies of the file in size mode, as Fable.exe has them; the own function stands above it and stays speed-optimized (but for 0x0053C7D9, which is a member of a class template itself: it is size-optimized with the copies, as its address in Fable.exe shows). Rows: 0x0041DB64, 0x0041DB74, 0x0042BEAD, 0x00531E90, 0x005331A0, 0x0053C7D9, 0x00541120, 0x0054E980, 0x006B1960, 0x00864FF0, 0x009106E0, 0x0093CA60, 0x0093CAB0, 0x0093CB20 and 0x00940960.
- **0x004940AC is not here.** It goes with C_NTEXT_8, with the same text.
- **One unused copy differs, with the same bytes as at HEAD:** `CThing::HasTC` 0x004118C0 in 0x005C47D5 (8 bytes that jump to `bitset::test`, which Fable.exe has expanded). Nothing in the object refers to it.
- **Two switches in 0x00794D90 are scaffolding, not retail's text.** The unit is speed-optimized, and two copies in it are size-optimized in Fable.exe: `_Rb_global<bool>::_M_increment` 0x004292C0 (44 bytes, 54 without its switch) and the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` 0x004D6915 (28 bytes, 30 without its switch). Both switches are landed ones of the shared headers (`FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27`, `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`).
- **0x0093E870, 0x0093EDB0, 0x009407E0 and 0x00943AA0** include `CIntelligentPointer_SizeDeletingDtor.h` for `CVillageTaskBase`, a landed header that is scaffolding, not retail's text. The rows are speed-optimized: in Fable.exe 0xCC bytes stand directly before each of them, so their alignment is 16. The deleting destructor 0x0065E3A3 in them is size-optimized (28 bytes, 30 without the header).
- **Five calls have a name that is not the one under which their home is landed, all as at HEAD:** 0x004941F2 to 0x00493503 (`allocator<CSubtitleRenderer::CEmbeddedHighlight>::allocate`) and 0x00493617 (its copy constructor), 0x005B6A66 and 0x005B70B8 to 0x005B6881 (`CTCInventoryClothing::ConstructTitleString`, landed as `CTCInventoryClothing_Retail`), 0x005C47D5 to 0x005C30D3 (`CTCInventoryWeapons::RefreshActiveWeaponData`, landed without `const`). The kit changes no name of a call. The homes are rows outside this kit.
- **One address, two names, as at HEAD:** the class table in 0x006B1960 names its slots 0x006B1580 and 0x006B15C0 `CAtmosProcess::CMyAtmosMap::GetBlockValue` and `::GetBlockHeight` (the class name is in Fable.exe's type information); the rows of these two addresses, which are not in this kit, write `CMyAtmosMap` without `CAtmosProcess`. LATER_ROWS: 0x006B1580, 0x006B15C0.
- **No row is a script Main** or has an endless loop, so the loop form of the script Mains has no use here. No row has an `inline_depth` region, a helper or a named variable that is there only for a destructor call.

The three tests of the owner, in one line each: *matches retail:* the own functions are equal to Fable.exe in 93 of 93 rows, with the target of every reference (`logs/retail.tsv`), and no used copy differs any more. *Behaves as retail:* 83 tests run the rows' own functions. *Clean portable C++:* no assembler, no `volatile`; 27 rows lost local classes for shared headers, 65 lost a `#pragma optimize("y", off)`, two gained a compiler flag.

**Pairs of HEAD that the check before the build let through: none.** The ten pairs of `CCountedPointer<CComponent>::DeleteData` 0x00428B10 (a pick-any copy beside a strong home) that these rows had are gone since C_COMPDELETE_1 landed. Step 6b in the trial before the build: 0 clashes, 0 debts of HEAD.

## 1. The cause and the cure

VC7.1 compiles the template copies of a file with the settings at its end, and an ordinary inline function of a header with the settings where the header stands. Fable.exe has these copies in size mode, without a frame pointer.

- **65 rows lose `#pragma optimize("y", off)`.** It gave every copy a frame pointer that the homes do not have. The own functions keep theirs: size mode does that alone.
- **15 rows end with `#pragma optimize("s", on)`** under `_MSC_VER`. Their own functions are speed-optimized (0x0053C7D9 is not), the copies in them are size-optimized in Fable.exe.
- **13 rows leave the destructor of `CAction` to its home** (0x0053FD00, switch `FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26` of the shared header). Their copy called another list destructor than Fable.exe does.
- **0x005C47D5** takes `CVectorMap::LowerBound` with the speed-mode switch of its header, as its home has it.
- **Five rows switch to size mode behind the STLport headers** (0x0042B4C3, 0x0056F30B, 0x005726A0, 0x00584B86, 0x005F0DC5): the two `operator!=` 0x0041C7C0 and 0x0041C830 and `_M_incr` 0x0041C7A0 are speed-optimized in Fable.exe. Their unused copies are equal now.
- **0x0054E980 and 0x00541120** have `__copy_trivial` 0x00405BA0 as an inline `__fastcall` function, as Fable.exe does (switch `FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW` of the shared header). The own functions expand it, the size-optimized copy of `vector<CComponent*>::erase` 0x00485468 calls it and has its 35 bytes. Without the switch the copy has 40 bytes (42 at HEAD in 0x0054E980).
- Comments that named the pragma are corrected, and every row has its whole symbol in the `Leaf` line.

## 2. Evidence

- Checks before the gate, with the kit applied at ff8cc12b1e: pre-check PASS; step 4: 93 of 93 rows; step 4c: 1,249 references, 0 BAD, 5 calls whose name is not that of the home (listed at the top); step 4d: 93 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- **All 93 functions are equal to Fable.exe**, compared with Fable.exe alone: all bytes, the target of every relocation, strings, exception tables and unwind blocks (`logs/retail.tsv`, on the objects of the build). A second program compares own bytes and targets on the same objects (`logs/exe.txt`): 93 equal. 0x005C3444 and 0x005C5F11 use texts of an unnamed namespace, whose number in the name follows from the folder of the compile; for them it reads 5 names with the numbers of these objects from a small table (`logs/names_here.tsv`), every one checked to be the name that the same address has at HEAD but for the number.
- **Section alignment of the own function** (`logs/align.tsv`, on the objects of the build): as at HEAD in 92 rows. In 0x0053C7D9 it goes from 16 to 1: the address is 9 behind a multiple of 16, so 16 cannot be right. In 3 rows (0x0041DB64, 0x0041DB74, 0x0042BEAD) HEAD's 16 does not fit the address either; the kit does not change that.
- Step 3d (names that no row has any more) does not apply: the kit changes no table line, so the pre-check leaves the step out and prints `STOP step 3d: the tables of the kit are not applied`.
- Behaviour tests, `logs/kit_tests.log`: 93 rows, 0 not PASS. For the new text of 0x0093E870, 0x0093EDB0, 0x009407E0 and 0x00943AA0 the error control was not run again: the tool finds no place to change in them (their tests pass on the new objects, and the control on the earlier objects, with the same bytes, noticed its error).
- **Error control:** in each own function up to eight places are changed, one at a time (a field, a small number, a condition). 536 errors in 83 rows, 524 noticed; in 72 rows all are (`CONTROL.tsv`, with the reason for each one that is not noticed). Each test notices at least one, passes first without an error, and none links without the row's object.
  Not noticed: a jump that is never taken because the two bytes compared before it always differ (0x0042C082, 0x0042C1C1, 0x0042C300 and 0x0042D2C6 at +0x11D); the null distance pointer that `__copy` never reads (0x0053CD69, 0x005798A3, 0x0057FD32, 0x0058034C); the place on the stack for an iterator that `erase` gives back and nobody reads (0x0053C7D9 at +0xA); filler instructions before a loop (0x00794D90 at +0x9D, never executed, and 0x00864FF0 at +0xD3, whose jump then meets a `nop` before the same loop); the backward link of a list head that is given back next (0x00864FF0 at +0xBB)
  The test of 0x00584B86, the newest, was also run against 40 changed places and with each of the 34 stores of the function taken out, one at a time: all are noticed (`logs/control_00584b86.txt`).
- Class tables, gate step 6: 92 OK, 1 BETTER.
- Names: no address moves in the name tracker. The access letters are the PDBs' in all 1,250 names. Of the 93 own names, 41 stand in two or three of the PDBs (Ego_r, FableWin, Ego_d); the other 52 are spellings of STLport templates or take an STLport type, which these PDBs do not list. All are the names of HEAD.
- New strong names: 0. Selections of the rows: none changed. Two copies in 0x00493FF8 go from strong to pick-any, as VC7.1 does it for function templates: `__uninitialized_copy` 0x00493959 and `__uninitialized_fill_n` 0x00493984. Their homes are pick-any too, and the copies are identical to them. Rows outside the kit that include a source of it: 0.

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

## 4. Not checked

- The order of functions in a linked image.
- 0x005C47D5 and 0x005C5F11 each write out the body of the template `CDefClassBase::GetSubDef`, as at HEAD. Whether the shared header `CDefClassBase_GetSubDef.h` can take its place was not tried here.
- In rows whose text did not change, casts that HEAD has were not tried away.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x005C47D5 | none |

## Landing
- Queue subject: `land: the template copies of 93 rows are the ones of Fable.exe (C_WSCRIPT_1)`
- Body: `STLport trees, lists and vectors and 39 functions of the user interface, the inventory and the village tasks lose the compiler settings that spoiled their copies of shared functions: used copies that differ go from 130 to 0. No own function changes a byte. 82 new tests; 27 rows use shared headers in the place of local classes. Five shared headers gain a switch that is off by default, two rows the flag /d2inlS20.`
