# C_WSCRIPT_2: 90 rows make their copies of shared functions with the homes' bytes

Account C kit, made on C's second machine. 90 rows (73 functions of STLport trees, vectors and lists and of the component lookup, 17 others; 0x0042B98B to 0x00CD3093), 90 new tests, no shared header changed, 29 rows with one new compiler flag. No own function changes a byte and none changes its name. Built with VC7.1 RTM (cl 13.10.3077) at 6f19eb851e, gated at be03216f90.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| in total | 103 in 90 rows | 0 |
| unused copies that differ | 66 | 2, new 0 |

**On top: what is open or odd**

- **Four rows of the order are not here:** 0x004313E9, 0x005808A0, 0x00580D21 and 0x00CD3A16. Their texts are finished, but rows outside the kit hold used copies that differ from them (0x00553E60 and 0x005542F0; 0x006A02B0, 0x008C7280 and 0x008CDD40; 0x00CBFB7D), and step 6b stops when such a home gets its name. They follow when those rows are cured (C_NCURE_18, C_NCURE_7, and the next kit with 0x00CBFB7D).
- **Three callees have the right name here and an older one in their own rows:** `_M_find` 0x005B1A43 and 0x005B1A8D (as the member template it is; C_NTEXT_2 renames the rows) and `__copy` 0x0059266B (C_NTEXT_1). The callers had these names at HEAD and bind by address.
- **17 rows keep stand-in names, as at HEAD:** 0x0042C43F to 0x0042C8F4, `CTC_FindInterface_0x10e` and the like. They are `CThing::GetTC<..>` or `PeekTC<..>` for the interface types 270, 17, 23, 4, 25, 22, 41, 232, 27, 111, 19, 20, 18, 246, 269, 208 and 252 (engine/ETCInterfaceType.h: TCI_PHOTOJOURNAL_CAPTURE, TCI_INVENTORY, TCI_INVENTORY_TRADE and so on). Nothing in Fable.exe calls them, and the two templates have the same bytes, so which of the two each one is was not settled. They got a `Leaf` line with the name they have.
- **One pair is as at HEAD:** 0x005F6BD6 has a pick-any copy of `CTCInventoryAbilities::IsAbilityAvailable` beside the strong home 0x005EDF08 (logs/HEAD_PAIRS.tsv). One early check of this builder's own build line, before the build (clash_t.py), lets through only pairs that the objects of the same rows at HEAD have too, with the same name, home, row and selections (the user's answer of 2026-12-28 for that check: "Let old ones through"). The full gate is unchanged and knows no such list; step 6b counts this pair as a debt of HEAD, not as a clash.
- **No row is a script Main** or has an endless loop, so the loop form of the script Mains has no use here. No row has an `inline_depth` region.
- **Local classes that stay** are listed in section 3, with the reason or the try.
- **0x007884F5: the test includes the row's source** and does not link its object. The row uses `STrapReset` of an unnamed namespace, and that name holds the path of the file.

The three tests of the owner, in one line each: *matches retail:* own functions (13,488 bytes with their tables) are equal to Fable.exe in 90 of 90 rows, with the target of every reference (logs/retail.tsv), and no used copy differs any more. *Behaves as retail:* 89 tests run the rows' own functions from the rows' objects, one runs it from the source. *Clean portable C++:* no asm, no volatile, 19 rows lost local classes for shared headers and 17 more an empty local enum, new pragmas stand under `_MSC_VER`.

## 1. The cause and the cure

VC7.1 compiles the copies of template functions in a file with the settings at its end. An ordinary inline function of a header takes the size or speed mode of the place where the header stands.

- **64 rows lose `#pragma optimize("y", off)`.** It gave every copy a frame pointer that the homes do not have. The rows' own functions keep theirs: size mode (`optimize("s", on)`) does that alone. Comments that named the pragma are corrected.
- **26 rows end with `#pragma optimize("", on)`** under `_MSC_VER`: their copies (in 22 rows `CVectorMap::LowerBound` 0x0040F020, 61 bytes) are speed-optimized in Fable.exe, the rows' own functions are size-optimized.
- **29 of the 30 tree inserts `_M_insert` get the flag /d2inlS20** (CATALOG_EDITS.tsv) with its `Inline-budget` line. Their copy of `_M_create_node` has STLport's `_Construct` expanded in Fable.exe; plain VC7.1 calls it. Measured: without the flag all 29 have the used copy wrong (32 or 33 bytes for the home's), and the own function is equal with and without it. In 28 of them the row of that `_M_create_node` has the same flag at HEAD.

- **10 rows switch to size mode after their includes, not before** (0x0059DB82, 0x0059E6BD, 0x0059FAFE, 0x0065FA0A, 0x0065FA34, 0x0065FA88, 0x0065FAB2, 0x0066000A, 0x00660B5D, 0x007BC004). Fable.exe has the small inline functions of the headers in speed mode: the two `operator!=` 0x0041C7C0 and 0x0041C830 and `_M_incr` 0x0041C7A0. The unused copies of them in nine rows are equal now. 0x007BC004 takes the `Cross` of 0x00C25860 with the three switches of that row, and its unused copy is equal too.
- **Two unused copies still differ, both as at HEAD:** `CThing::HasTC` 0x004118C0 in 0x0057B783 and 0x005BF32D (8 bytes that jump to `bitset::test`; Fable.exe has `test` expanded there). Nothing in the objects refers to them.

## 2. Leaf lines

22 rows had no `Leaf` line or a short one; all 90 have the whole symbol now. 0x005F9714 (`insert_unique` of the tree of `CTCInventoryAbilities::EUISpellCategory`) had a cut one.

## 3. Local classes

| Rows | Local before | Now |
|---|---|---|
| 0x00593BD6 0x005940EC 0x0059B35C 0x005F9714 0x005F9853 | STLport's tree, about 280 to 385 lines a file | stlport/fable_map.h; the enums from engine/FRONTEND_SCREEN.h, engine/EHeroAbility.h, engine/CTCInventoryAbilities.h |
| 0x0059310D 0x00593139 0x0059485B 0x005F8750 0x005F87C0 | vector, `CTCInventory`, `CFadeInFadeOutBase` | stlport/fable_containers.h, engine/CTCInventory.h, engine/CFadeInFadeOutBase.h |
| 0x00457936 | `CSpecialAbilitiesDrainLifeDef` | its engine header; the helper that makes the compiler write the destructor stands in an unnamed namespace now and was a strong function before |
| 0x0059DB82 | `CTCInventoryTrade` | its engine header |
| 0x0059FAFE | `NUISystem::CComponent` with 66 numbered slots, `CList`, two views | engine/NUISystem_CList.h, engine/NUISystem_CDeletion.h. The "amount left" of slot 63 is `GetDeletion().Method`; comment corrected here, in 0x0059DB82 and in 0x0059E6BD |
| 0x00CBF6DC | `CCharString`, vector | fable_string.h, stlport/fable_containers.h |
| 0x0057B783 | the action and its base class, `CThingCreatureBase`, `CThingPlayerCreature`, `CPlayer`, `CTCBase`, `CTCHeroOnlineScoreboard`, `CTCHeroOpinionDeedLog`, `CGameDefinitionManager`, `CHeroStatsDef`, `CWorld`, `CMainGameComponent`, `EOpinionPostDeedType` | their engine headers and engine/GFRandom.h. The numbers 7 and 15 are `OPINION_POST_DEED_TYPE_ALL` and `OSA_PUKINGS` now, and three fields of the hero's definition have their PDB names (`MinVomitTime`, `MaxVomitTime`, `PintsOfSobrietyPerSecondOfPuke`) |
| 0x005958F5 | `CManager`, `CWideString`, and a `CTBaseSingleton` that nothing used | engine/NUISystem_CManager.h; the input manager is set with its `SetInputManager` |
| 0x004E5BA7 | `CCompareDefString` | engine/CFireEffectCreationSet.h |
| 0x005F957E | `EHeroAbility` | engine/EHeroAbility.h |
| 0x00656D5E | `CCharString` | fable_string.h |
| 0x0042C43F to 0x0042C8F4 (17 rows) | an empty `ETCInterfaceType` | engine/ETCInterfaceType.h |

Local classes that stay, as at HEAD:

| Rows | Class | Why |
|---|---|---|
| 0x005F957E | vector, pair | tried: with stlport/fable_containers.h the own function has other bytes |
| 0x00656D5E 0x007893AE | vector, pair | tried: own function equal, but used copies come out wrong (0x006568CF; 0x004A9710 and 0x00A01C50) |
| 0x005958F5 | `CFrontEndManager`, `CUserProfileManager` | engine/CFrontEndManager.h does not declare `Init`, engine/CUserProfileManager.h does not declare `DeleteTempSavesForProfile` |
| 0x0059E6BD 0x0059FAFE | `CTCInventoryTrade` | engine/CTCInventoryTrade.h does not declare `RecurseRefreshEntriesAmountsAndAvailabilitiesPC` |
| 0x0057B783 | `CTCHeroStats` | engine/CTCHeroStats.h does not declare `Vomit`. The local class stands on the shared `CTCBase` now |
| 0x0042C43F to 0x0042C8F4 (17 rows) | the stand-in classes | they go when the names are settled |

## 4. The tests

All 90 are new. 89 of the old tests linked without the row's object: they held models of the functions.

- **30 tree inserts:** where the node goes for every kind of call (empty tree, header, smaller, greater and equal key, x given, w given), leftmost, rightmost and root, the links before the balancing call, the count, the value. Two keys are compared without a sign, 28 with one; each test has the key that tells them apart.
- **6 unique inserts:** two without a hint and four with one, on a tree of four nodes, also with keys that pass zero.
- **23 component lookups:** the bit test, the entry in every position, the missing entry (Fable.exe gives what stands at the map's end), the missing bit.
- **5 vector erases, 3 growth inserts, 5 `find_if`** and one vector copy constructor.
- **The other 17** each with stand-ins for what they call, which check what they are given and write a log.
- **Error control in the linked tests:** in each own function every conditional jump turned round and every store through a register changed, one at a time; where a function has fewer than three such places or no store, its fields and numbers too. 1,504 errors in 89 rows, 1,473 noticed; in 72 rows all are (CONTROL.tsv).
  The 31 others: the address of an empty tag or predicate object, or of a result or scratch place that nobody reads again (15); a null argument that is never read (5); a flag of 1 that becomes 5 (2); a size test before a loop that then does not run (4); an overwritten store and two products with zero (3); in 0x005F6BD6 the address of a zero whose neighbour in the test's frame is zero too; in 0x0057B783 a hero without a scoreboard, where Fable.exe itself reads a word it never wrote.
- **0x007884F5:** nine errors in the source, nine noticed.
- **Linking:** 89 tests do not link without the row's object.

## 5. Evidence

**On the built objects:** 90 of 90 own functions equal to Fable.exe with the target of every reference (logs/retail.tsv). Used copies: 131 equal, 0 different; unused and different: 2, both as at HEAD. No copy that differed at HEAD differs in another way now. 90 tests pass (logs/kit_tests.log). Step 6b: 0 clashes, 1 debt of HEAD. No address moves in the name tracker. The access letters of all names are the PDBs'.

A second comparison with Fable.exe (logs/exe.txt) has 90 rows equal, targets included. The row 0x007884F5 needs one line for it (logs/EXE_NAMES.tsv): the name `STrapReset` of the unnamed namespace holds the file path, so it is another word in each folder; its address is 0x013BADFC, as retail's. With another address in that line the comparison stops at this row (logs/exe_control.txt).

On trial objects, before the build:

- **Against Fable.exe:** 90 of 90 own functions equal, every reference with its target, no name unknown (logs/retail.tsv). Used copies: 131 equal, 0 different; at HEAD 24 equal, 103 different and one without a home.
- **Step 6b:** 0 clashes, one pair that HEAD has. logs/HEAD_PAIRS_CONTROL.txt shows that a new pair would stop the line.
- **Call targets:** 480 functions compared; 7 differ from the lists only by the three names on top, with equal bytes.
- **Model check:** 0 new local classes. Class tables: 2 tables, 6 slots, as in Fable.exe. Selections: none changed. New strong names: 0.
- **New names in the objects** are members of STLport's templates and of `CCountedPointer` from the shared headers, the inline `CManager::SetInputManager` of its header (0x005958F5, expanded in place), `C3DVector::operator^` (0x007BC004, expanded in its unused `Cross`), and the helper `DestroyDirectly` of 0x00457936, which is never called.
- Rows outside the kit that include a source of it: 0. Callers to change: 0.

## 6. Not checked

- The order of functions in a linked image.
- Memory after it is freed is not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 2: 0x0057B783 0x005BF32D | none |

## Landing
- Queue subject: `land: 90 rows make their copies of shared functions with the homes' bytes (C_WSCRIPT_2)`
- Body: `Tree inserts, component lookups, vector and list helpers and 17 other functions lose the compiler settings that spoiled their copies of shared functions: used copies that differ go from 103 to 0. No own function changes a byte. 90 new tests, 19 rows use shared headers in the place of local classes.`
