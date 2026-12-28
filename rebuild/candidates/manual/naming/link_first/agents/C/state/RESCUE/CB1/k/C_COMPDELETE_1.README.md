# C_COMPDELETE_1: the component pointer's DeleteData deletes the component, and the rows that wrote another copy of it

Account C link-first kit, @@NALL@@ rows, two shared headers with additions, no name.

**On top.**

- **Tests of nine rows are models, as at HEAD:** 0x00546320 0x00549230 0x005AE6AF 0x005AE9DE 0x005AEAEE 0x005CDD86 0x005D64DD 0x00626E40 0x006276F0. Each runs a copy of its function that is written in the test and shows nothing about the row's source. The other ten tests are new and link the row's object.
- **Inline controls:** six rows have a compiler flag, 0x00558770 has two `#pragma inline_depth(0)` pairs, the file of 0x00626E40 has one `__declspec(noinline)`. Each is named in an `// Inline-budget:` line of its row; the table is below.
- **Fitted:** the reference `child` in 0x00558770. FableWin.pdb has no such local; with `Children[Children.size() - 1]` as the argument the row has 474 bytes for 472.
- **Scaffolding helpers.** The files of 0x005FB7E0 and 0x00626E40 write three members of CCountedPointer<CComponent> each as explicit specialisations with the text of the shared header, because VC7.1 gives a specialisation the optimize state at its place: both ReleaseData 0x004291DE and the destructor 0x00429C53, 0x005FB7E0 also Reset 0x00429C6F, 0x00626E40 also the constructor 0x00429C15. The file of 0x00626E40 does the same for pair<long,long>: `__uninitialized_copy` 0x00592D43, `_M_insert_overflow` 0x0059400C and `push_back` 0x005947B6. Each place has a Fidelity comment.
- **0x00428B10 is a strong function at HEAD and becomes a pick-any copy.** It is a member of a class template. FableWin.pdb has its line in a header, lib_counted_pointer.hpp 121.
- **0x005FB7E0's copy of GetDef<CUIMiscThingsDef>** has the bytes of its home 0x0042B312 now. B2's kit C_GETSUBDEF_3 builds on this version of the row.
- Unwind rows of renamed parents: 0. No function changes its name.

## What was wrong

- **DeleteData 0x00428B10** deletes a component through slot 0 of its class table. In 17 rows the class of the component was incomplete or had no virtual destructor, so their copy of DeleteData freed the memory and destroyed nothing. Fable.exe has no such copy.
- No row but 0x00428B10 itself expands the delete of the component, so the wrong free sat only in the rows' copies of 0x00428B10.
- 0x00626E40 did not write DeleteData, but it is the unit of 0x006276F0, whose body needs it visible. Both also wrote other copies than their homes.

## What to read

- **0x00428B10:** the shared class and one explicit instantiation. It replaces a function with a class of its own.
- **Unit 0x00626E40** (ConstructItemCategoryList) defines GetItemsListUI 0x006276F0 too; the row 0x006276F0 includes the file. Reason: Fable.exe's code for 0x006276F0 assumes that the vectors it hands to 0x00626E40 do not escape, which VC7.1 knows only when it sees that body.
- **Rows with real source changes:** 0x00428B10, 0x00558770, 0x005FB7E0, 0x00626E40, 0x006276F0. In the 14 others the text of the function moves from classes of the row's own to the shared headers.
- Four families stand together: the UI rows 0x00546320 0x00549230 0x005566A0 0x00558770, the item menus 0x005820E7 0x00582673 0x005B358C 0x005B3613, the trade menus 0x005AE6AF 0x005AE9DE 0x005AEAEE, the statistics menus 0x005CCF0E 0x005CCFFC 0x005CDD86 0x005D64DD.

## Copies that were wrong at HEAD

84 copies in the 18 rows besides 0x00428B10 had other bytes than their home, 41 of them used. Now each copy that the rows still write has the bytes of its home; `map::insert` in 0x00546320 is only called. For each name: the rows equal Fable.exe with all their references, so the call there goes to the home of the table; the table goes by the full name with its argument types, so an overload is another line; and each name has one home.

| home | function | rows, copy used | rows, copy not used |
|---|---|---|---|
| 0x0040DCE0 | IS_THING_ALIVE<CThing*> | - | 0x00626E40 0x006276F0 |
| 0x004118C0 | CThing::HasTC | - | 0x006276F0 |
| 0x00428928 | CCountedPointer<CComponent>: copy constructor | 0x005820E7 0x00582673 | - |
| 0x00428B10 | CCountedPointer<CComponent>::DeleteData | all rows but 0x00428B10 0x00626E40 | - |
| 0x0042925C | CCountedPointer<CText>::ReleaseData | - | 0x00558770 |
| 0x00429460 | CCountedPointer<CText>::ShareData | - | 0x00558770 |
| 0x00429C15 | CCountedPointer<CComponent>: constructor from a component | 0x00546320 0x00549230 0x005566A0 0x00558770 0x005820E7 0x00582673 0x005AE6AF 0x005AE9DE 0x005AEAEE | 0x00626E40 0x006276F0 |
| 0x00429C53 | CCountedPointer<CComponent>: destructor | - | 0x00546320 0x00549230 0x005566A0 0x00558770 0x005FB7E0 0x00626E40 0x006276F0 |
| 0x0042A008 | list<CComponent*>::_M_create_node | - | 0x00626E40 0x006276F0 |
| 0x0042A18F | _List_base<CComponent*>::clear | 0x00626E40 | 0x006276F0 |
| 0x0042A2CA | CCountedPointer<CText>::SetStaticCast<CComponent> | 0x00558770 | - |
| 0x0042AA96 | pair<const unsigned long,CUIState>: constructor | - | 0x00546320 |
| 0x0042AB8A | list<CComponent*>::insert | - | 0x00626E40 0x006276F0 |
| 0x0042ABAF | _List_base<CComponent*>: constructor | - | 0x00626E40 0x006276F0 |
| 0x0042ABCA | _List_base<CComponent*>: destructor | 0x00626E40 0x006276F0 | - |
| 0x0042B312 | CDefinitionManager::GetDef<CUIMiscThingsDef> | 0x005FB7E0 | - |
| 0x0042B4C3 | list<CComponent*>::_M_insert_dispatch | 0x00626E40 0x006276F0 | - |
| 0x0042B945 | list<CComponent*>::insert of a range | - | 0x00626E40 0x006276F0 |
| 0x0042BED4 | CDeletion: constructor | - | 0x00626E40 0x006276F0 |
| 0x0042BF06 | list<CComponent*>: copy constructor | - | 0x00626E40 0x006276F0 |
| 0x0042CD84 | CDeletion: copy constructor | - | 0x00626E40 0x006276F0 |
| 0x0042D4D3 | map<unsigned long,CUIState>::insert | - | 0x00546320 |
| 0x0042D5B1 | map<unsigned long,CUIState>::operator[] | 0x00546320 | - |
| 0x004DA2AC | tree of map<long,long>: _M_erase | 0x00626E40 0x006276F0 | - |
| 0x004DB91F | tree of map<long,long>: clear | - | 0x00626E40 0x006276F0 |
| 0x004DB948 | tree base of map<long,long>: constructor | - | 0x00626E40 0x006276F0 |
| 0x004DD287 | tree of map<long,long>: constructor | - | 0x00626E40 0x006276F0 |
| 0x004DD2B1 | tree of map<long,long>: destructor | - | 0x00626E40 0x006276F0 |
| 0x004DF86C | map<long,long>: constructor | - | 0x006276F0 |
| 0x004DF885 | map<long,long>: destructor | - | 0x00626E40 0x006276F0 |
| 0x00592F92 | tree of map<long,long>: _M_find<long> | - | 0x00626E40 |
| 0x0059400C | vector<pair<long,long> >::_M_insert_overflow | 0x006276F0 | - |
| 0x005947B6 | vector<pair<long,long> >::push_back | 0x006276F0 | - |
| 0x00626E40 | ConstructItemCategoryList | 0x006276F0 | - |

## Inline controls

| row | device | why |
|---|---|---|
| 0x00546320 | /d2inlT55 | Fable.exe calls the pointer's constructor 0x00429C15 at 0x00546428 and 0x005464D5. T55 to T61 give 648 bytes, T50 to T54 611, T62 and more and the default 733 |
| 0x00549230 | /d2inlT39 | the same constructor, called at 0x0054924D and 0x005492CD. T39 to T61 give 515 bytes, T38 451, T62 and the default 595 |
| 0x005566A0 | /d2inlT39 | the same constructor, called at 0x005566EE. T39 to T61 give 257 bytes, T38 228, T62 and the default 303 |
| 0x005FB7E0 | /d2inlT39 | Fable.exe calls Reset 0x00429C6F at 0x005FB87E and expands the destructor. T39 to T58 give 270 bytes, T38 246, T59 and the default 393 |
| 0x00626E40 and 0x006276F0 | /d2inlT59 | one file, one flag. T59 to T61 are right for both. At T58 0x006276F0 is wrong (1,252 bytes for 1,260), at T62 0x00626E40 (1,497 for 1,471) |
| 0x00626E40 | `__declspec(noinline)` on vector<pair<long,long> >::_M_insert_overflow | 0x006276F0 calls 0x0059400C from the push_back that it expands (0x006278C0). Without the mark it has 1,412 bytes for 1,260; with the function only declared 1,244 |
| 0x00558770 | two `#pragma inline_depth(0)` pairs, one statement each | Fable.exe calls SetStaticCast<CComponent> 0x0042A2CA at 0x0055881A and 0x005588D2. Without the first pair 478 bytes for 472, without the second 514, without both 518. No flag does it: /d2inlT10 to T70 and /d2inlS1 to S50 were tried |

- In the unit, `_M_insert_dispatch` only declared, in place of the flag, cannot be tried: the compiler stops with C1001.

## Shared headers

- **stlport/fable_map.h,** the block FABLE_RETAIL_STLP_LONG_LONG_STOCK_MAP_PASS33: three more members of the tree of map<long,long> as size bodies: `_M_erase` 0x004DA2AC, `_M_find<long>` 0x00592F92 and, if FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE is set too, `find<long>` 0x005937E1. No row of HEAD sets the block's name. In this kit two rows set both names: 0x00626E40 and 0x006276F0, one file.
- **engine/NUISystem_CManager.h:** the new opt-in FABLE_RETAIL_CMANAGER_LEVELSLIDER adds the declaration of `CreateLevelSlider` 0x00427DC9 (Ego_r.pdb, public). One row sets it, 0x005CDD86.
- **Header proof.** @@HDR@@

## Names

No name changes, and no line of the self symbols is new.

## Tests

- **Ten new tests link the row's object;** at HEAD all were models.
  - 0x00428B10: the component is destroyed once, through slot 0 with flag 1.
  - 0x005820E7 0x00582673 0x005B358C 0x005B3613: the menu gets the component with the right name, the text of the symbol is set, the result is counted once, and its count block's function destroys the component through slot 0.
  - 0x005CCF0E 0x005CCFFC: both names; a parent that keeps the component holds the only reference afterwards; with a parent that does not, it is destroyed once and the count block is freed once.
  - 0x005566A0: with and without a warning component, order of the eight calls, both kinds of parent, the definition's last reference.
  - 0x00558770: each of the two components with and without a member that is set already, the vector as the only holder, the definition's last reference.
  - 0x005FB7E0: both containers, both kinds of parent, the definition found and not found, its last reference.
- **Control.** In the object one instruction at a time was changed and the test linked with it:

| row | changed objects | fail | what the others change |
|---|---|---|---|
| 0x00428B10 | 2 | 2 | - |
| 0x005820E7 0x00582673 0x005B358C 0x005B3613 | 6 each | 5 each | the size of the stack frame |
| 0x005CCF0E 0x005CCFFC | 7 each | 6 each | the size of the stack frame |
| 0x005566A0 | 16 | 15 | the size of the stack frame |
| 0x005FB7E0 | 13 | 13 | - |
| 0x00558770 | 37 | 28 | one start value that is written over, the clean-up of the stack after a free (three), and five places in the release of a pointer that is not the last one: the child vector still holds the component |

- The nine other tests are models, as at HEAD: see on top. The three trade rows name strings of an unnamed namespace, whose names depend on the path of the source file, so a test cannot supply them by name.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- The nine model tests named on top.
- The one fitted place in 0x00558770.
- **CAction::AddParam 0x0053FDB0.** 0x00549230 pushes the parameter into the action's list directly, as FableWin.exe does (call of list::push_back at 0x02274622). The landed rows 0x00549B20 and 0x0054B4B0, not in this kit, still set FABLE_RETAIL_CACTION_ADDPARAM_INLINE and write a pick-any copy of that strong function (ui_actionparam.cpp 9-11 in FableWin.pdb). The same change is due there.

## Landing

- Queue subject: land: the component pointer's delete goes through the component's destructor in every row
- Body: @@NALL@@ rows. 0x00428B10 is the shared template's member, and 17 rows that wrote a copy of it which only freed the memory now write the same one. All 84 copies with other bytes than their homes in the 18 rows are gone, 0x00626E40 and 0x006276F0 are one file, and ten tests run the rows' own objects.
