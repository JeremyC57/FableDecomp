# C_COMPDELETE_1: the component pointer's DeleteData deletes the component, and the rows that wrote another copy of it, 18 rows

Account C link-first kit. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe itself, on the built objects:** all 18 functions have its bytes and its target at every relocation (exe.py: `rows 18 equal to Fable.exe 18 other bytes 0 other target 0`; retail.sh, with exception tables, strings and unwind blocks: 18 EQUAL). The two strings of an unnamed namespace in 0x005AE6AF 0x005AE9DE 0x005AEAEE stand at 0x013B8B80 (BUY_ITEM_DESC_STRING) and 0x013B8B7C (SELL_ITEM_DESC_STRING): Fable.exe fills them there with the texts Buy_Item_Desc (0x0121AA1D) and Sell_Item_Desc (0x0121AA00).
- **DeleteData 0x00428B10 deletes a component through slot 0 of its class table.** In 16 rows the class of the component was incomplete or had no virtual destructor, so their copy of DeleteData freed the memory and destroyed nothing. Fable.exe has no such copy. No row but 0x00428B10 itself expands the delete, so the wrong free sat only in these copies.
- **0x00428B10 is a strong function at HEAD and becomes a pick-any copy.** It is a member of a class template. FableWin.pdb has its line in a header, lib_counted_pointer.hpp 121.
- **Rows with real source changes:** 0x00428B10 (the shared class and one explicit instantiation in place of a function with a class of its own), 0x00558770, 0x00626E40 and 0x006276F0. In the 14 others the text of the function moves from classes of the row's own to the shared headers.
- **Unit 0x00626E40** (ConstructItemCategoryList) defines GetItemsListUI 0x006276F0 too; the row 0x006276F0 includes the file. Fable.exe's code for 0x006276F0 assumes that the vectors it hands to 0x00626E40 do not escape, and VC7.1 knows that only when it sees that body.
- **Scaffolding, not retail** (each place has a Fidelity comment). VC7.1 gives an explicit specialisation the optimize state at its place, so these stand in the rows under "s" with the text of the shared header: in 0x00558770 `SetStaticCast<CComponent>` 0x0042A2CA; in 0x00626E40 the constructor of CCountedPointer<CComponent> 0x00429C15 and `_M_insert_overflow` of vector<pair<long,long> > 0x0059400C.
- **Inline controls:** five rows have a compiler flag (CATALOG_EDITS.tsv: 0x00546320 0x00549230 0x005566A0 0x00626E40 0x006276F0), and two files have one `__declspec(noinline)` each. Each is named in an `// Inline-budget:` line of its row; see the table below.
- **18 rows, not the 19 of the first draft:** 0x005FB7E0 has landed with C_GETDEFUI_1 since, and with it the four strong copies of GetDef<CUIMiscThingsDef> on which this kit waited.

**Copies that were wrong at HEAD.** 81 copies in the 18 rows, of 33 functions, had other bytes than their home, 39 of them used by the row. Now every copy that the rows still write has the bytes of its home.

| Home | Function | Rows, copy used | Rows, copy not used |
|---|---|---|---|
| 0x0040DCE0 | IS_THING_ALIVE<CThing*> | - | 0x00626E40 0x006276F0 |
| 0x004118C0 | CThing::HasTC | - | 0x006276F0 |
| 0x00428928 | CCountedPointer<CComponent>: copy constructor | 0x005820E7 0x00582673 | - |
| 0x00428B10 | CCountedPointer<CComponent>::DeleteData | all rows but 0x00428B10 0x00626E40 | - |
| 0x0042925C | CCountedPointer<CText>::ReleaseData | - | 0x00558770 |
| 0x00429460 | CCountedPointer<CText>::ShareData | - | 0x00558770 |
| 0x00429C15 | CCountedPointer<CComponent>: constructor from a component | 0x00546320 0x00549230 0x005566A0 0x00558770 0x005820E7 0x00582673 0x005AE6AF 0x005AE9DE 0x005AEAEE | 0x00626E40 0x006276F0 |
| 0x00429C53 | CCountedPointer<CComponent>: destructor | - | 0x00546320 0x00549230 0x005566A0 0x00558770 0x00626E40 0x006276F0 |
| 0x0042A008 | list<CComponent*>::_M_create_node | - | 0x00626E40 0x006276F0 |
| 0x0042A18F | _List_base<CComponent*>::clear | 0x00626E40 | 0x006276F0 |
| 0x0042A2CA | CCountedPointer<CText>::SetStaticCast<CComponent> | 0x00558770 | - |
| 0x0042AA96 | pair<const unsigned long,CUIState>: constructor | - | 0x00546320 |
| 0x0042AB8A | list<CComponent*>::insert | - | 0x00626E40 0x006276F0 |
| 0x0042ABAF | _List_base<CComponent*>: constructor | - | 0x00626E40 0x006276F0 |
| 0x0042ABCA | _List_base<CComponent*>: destructor | 0x00626E40 0x006276F0 | - |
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

**Inline controls**

| Row | Device | Why |
|---|---|---|
| 0x00546320 | /d2inlT55 | Fable.exe calls the pointer's constructor 0x00429C15 at 0x00546428 and 0x005464D5. T55 and T61 give 648 bytes, T50 and T54 611, T62 and the default 733 |
| 0x00549230 | /d2inlT39 | the same constructor, called at 0x0054924D and 0x005492CD. T39 and T61 give 515 bytes, T38 451, T62 and the default 595 |
| 0x005566A0 | /d2inlT39 | the same constructor, called at 0x005566EE. T39 and T61 give 257 bytes, T38 228, T62 and the default 303 |
| 0x00626E40 and 0x006276F0 | /d2inlT59 | one file, one flag. T59 to T61 are right for both. At T58 0x006276F0 has 1,252 bytes for 1,260, at T62 0x00626E40 has 1,497 for 1,471 |
| 0x00626E40 | `__declspec(noinline)` on vector<pair<long,long> >::_M_insert_overflow | 0x006276F0 calls 0x0059400C from the push_back that it expands (0x006278C0). Without the mark it has 1,412 bytes for 1,260, with the function only declared 1,244 |
| 0x00558770 | `__declspec(noinline)` on CCountedPointer<CText>::SetStaticCast<CComponent> | Fable.exe calls 0x0042A2CA at 0x0055881A and 0x005588D2. Without the mark the row has 518 bytes for 472, with the function only declared 497. No flag does it (T10 to T70 tried in steps of ten) |

## 1. What changes

18 rows. No function takes another name; one call gets another name. Shared headers: 1 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|
| 0x00535AD0 | `void std::vector<CCountedPointer<NUISystem::CComponent>>::push_back(CCountedPointer<NUISystem::CComponent> const &)` | 0x00558770 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00546320 - -> /O2 /Oy /W3 /d2inlT55, 0x00549230 - -> /O2 /Oy /W3 /d2inlT39, 0x005566A0 - -> /O2 /Oy /W3 /d2inlT39, 0x00626E40 - -> /O2 /Oy /W3 /d2inlT59, 0x006276F0 - -> /O2 /Oy /W3 /d2inlT59.

**Not a plain rename.** Rows were landed with classes of their own beside the shared headers, so their copies of the template functions had other bytes than the one function that Fable.exe kept. The kit has 18 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F83C | `NUISystem::CActionParam` | 1 | 1 | 1 | 1 | 0 | 0x00549230 |
| 0x0122F844 | `NUISystem::CActionParamULONG` | 1 | 1 | 1 | 1 | 0 | 0x00549230 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00428B10 | Obj | none |
| 0x00546320 | C2DBoxF CCharString CComponent CComponentContainer CManager CSprite CText CWideString | none |
| 0x00549230 | CAction CActionParam CActionParamULONG CChangingStateComponent CComponent CDraggableInterface CDrawableInterface CRetailList CRetailListIterator CRetailListNode CRetailVector CTextSlider | none |
| 0x005566A0 | C2DVector CComponent CDefPointer CDefVirtual CManager CRedefinerList CRedefinerListDef CRefCounted CScrollableList | none |
| 0x00558770 | C2DVector CChildVector CClickable CComponent CDefPointer CDefVirtual CKeyRedefiner CManager CRedefinerListDef CRefCounted CText SCountBlock | none |
| 0x005820E7 | CCharString CComponent CDataBank CMainGameComponent CManager CTCInventory CWideString | none |
| 0x00582673 | CCharString CComponent CDataBank CMainGameComponent CManager CTCInventory CWideString | none |
| 0x005AE6AF | CCharString CComponent CDeletion CTCInventoryTrade CViewport _Rb_global _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base map | none |
| 0x005AE9DE | CCharString CComponent CDeletion CTCInventoryTrade CViewport _Rb_global _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base map | none |
| 0x005AEAEE | CCharString CComponent CDeletion CTCInventoryTrade CViewport _Rb_global _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base map | none |
| 0x005B358C | CCharString CComponent CDataBank CMainGameComponent CManager CTCInventoryClothing CWideString | none |
| 0x005B3613 | CCharString CComponent CDataBank CMainGameComponent CManager CTCInventoryClothing CWideString | none |
| 0x005CCF0E | CCharString CComponent CManager CTCInventoryStats CWideString | none |
| 0x005CCFFC | CCharString CComponent CManager CTCInventoryStats CWideString | none |
| 0x005CDD86 | C2DCoordI CCharString CComponent CDataBank CMainGameComponent CManager CRGBColour CTCBase CTCHeroExperience CTCInventoryExperience CTCInventoryStats CThing CWideString allocator bitset pair vector | none |
| 0x005D64DD | C2DCoordI CArray CComponent CKeyPairCompareLess CManager CRGBColour CRGBFloatColour CTCHeroExperience CTCInventoryAbilities CTCInventoryExperience CTCInventoryStats CThing CUIState CVectorMap CWideString allocator bitset less map pair vector | none |
| 0x006276F0 | CCharString CComponent CDataBank CDeletion CList CMainGameComponent CManager CTCInventory CTCInventoryBase CTCInventoryItem CTCInventoryStats CTCQuickAccessMenu CTCTargetingBase CThing CWideString _Base_bitset _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base __false_type allocator binary_function less list map pair vector | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/NUISystem_CManager.h | FABLE_RETAIL_CMANAGER_LEVELSLIDER | NUISystem_CManager.h: CreateLevelSlider 0x00427DC9, declared only (Ego_r.pdb, public) | 0x005CDD86 |

**Tests.** Every row has a new test that runs the row's own code; at HEAD all 18 were models. 15 tests link the object of the row. The three trade rows 0x005AE6AF 0x005AE9DE 0x005AEAEE use strings of an unnamed namespace, whose names depend on the path of the file, so their tests include the row's file. Where the row hands a component to a parent, both cases are run: the parent keeps it (one reference is left) and the parent does not (the component is destroyed once through slot 0, the count block is freed once). In 0x00558770 the child vector of the redefiner always keeps it.

Controls: in 15 rows one instruction of the row's own object was changed at a time (a jump turned round, a constant, field offset or stack place 4 higher); in the three trade rows one place of the text. The test must then fail.

| Row | Changes | Test fails |
|---|---|---|
| 0x00428B10 | 2 | 2 |
| 0x00546320 | 99 | 95 |
| 0x00549230 | 52 | 49 |
| 0x005566A0 | 27 | 26 |
| 0x00558770 | 60 | 45 |
| 0x005820E7 | 8 | 7 |
| 0x00582673 | 8 | 7 |
| 0x005AE6AF | 26 (text) | 26 |
| 0x005AE9DE | 16 (text) | 16 |
| 0x005AEAEE | 16 (text) | 16 |
| 0x005B358C | 8 | 7 |
| 0x005B3613 | 8 | 7 |
| 0x005CCF0E | 9 | 8 |
| 0x005CCFFC | 9 | 8 |
| 0x005CDD86 | 50 | 46 |
| 0x005D64DD | 38 | 34 |
| 0x00626E40 | 238 | 193 |
| 0x006276F0 | 195 | 171 |

705 of 811 changed objects and 58 of 58 changed texts make the test fail. These 106 changed objects still pass:

| What the change does | Places | Rows and offsets |
|---|---|---|
| The branch is not run: the last release of a component or of its count block while another owner keeps it, no component or no count block, a component type that is missing, a list with a wrong size | 16 | 0x00546320 +5f; 0x00549230 +1e1 +1ee; 0x00558770 +84 +8a +94 +13a +140 +14a +1a4 +1b0; 0x00626E40 +12c +2e6 +3e0 +3e4; 0x006276F0 +9d |
| A block is not given back, or a map that goes away is walked wrongly. The blocks come from malloc and the test does not count them | 25 | 0x005CDD86 +34e; 0x00626E40 +51d +529 +52f +534 +53a +543 +559 +560 +567 +56a +56e +574; 0x006276F0 +449 +450 +45b +461 +46c +472 +47d +483 +48e +494 +49f +4a5 |
| The value is written and never read, read and never used, or the place holds it already: start values that are written over, pointers that are cleared at their end, the links and the colour of the head node of an empty list or map, empty tag objects | 26 | 0x00546320 +17b +21f +223; 0x00558770 +2a +18e; 0x00626E40 +183 +195 +19d +1b0 +1f2 +203 +211 +218 +339 +43f +451 +459 +46c +4eb +4ef +521 +525 +5a8 +5ac; 0x006276F0 +1c5 |
| The answer of the test in the code stays the same: a count of 1 held against 0 or 4, the room of a vector in place of its size when only empty or not is asked, another true value for true, another bit pattern that has the bit asked for | 15 | 0x00558770 +7b +7f +131 +135; 0x00626E40 +21d +227 +322; 0x006276F0 +6a +f6 +1c1 +204 +212 +21c +226 +374 |
| The end of the type table or the compare behind the search. Both matter only when the type is missing | 9 | 0x005CDD86 +46 +88; 0x005D64DD +2f +75 +b4; 0x00626E40 +35a +361; 0x006276F0 +8a +91 |
| A larger block from malloc or a larger stack frame | 15 | 0x00549230 +19c; 0x005566A0 +0; 0x005820E7 +3; 0x00582673 +3; 0x005B358C +3; 0x005B3613 +3; 0x005CCF0E +3; 0x005CCFFC +3; 0x005CDD86 +3; 0x005D64DD +3; 0x00626E40 +175 +18f +1f0 +431 +44b |

**Comments.** Head comments that named a removed class, a helper or a wrong slot are corrected: the two components of 0x00558770 are texts (PActionText, PKeyText), not lists; slot 144 is SetValue, slot 60 AddChildDynamically, slot 108 LoadAndReturnDef; 0x00549230 has 515 bytes, not 528. No row changes its name. One made-up spelling of a callee goes: 0x00558770 called 0x00535AD0 as `push_back` of a class CChildVector; it calls vector<CCountedPointer<CComponent> >::push_back now, the name that reloc_bindings.tsv has already. The binding line of the old spelling has no other user and goes. 0x005CDD86 and 0x005D64DD look their components up with the one-argument GetTC and PeekTC of the shared CThing, the functions of FableWin.pdb and Ego_d.pdb; at HEAD 0x005CDD86 had a GetTC of its own.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00549230.
- Slot names against the homes: all 2 slots of the 2 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- CAction::AddParam 0x0053FDB0: 0x00549230 pushes the parameter into the list of the action directly, as FableWin.exe does. The landed rows 0x00549B20 and 0x0054B4B0, not in this kit, set FABLE_RETAIL_CACTION_ADDPARAM_INLINE and write a pick-any copy of that strong function (ui_actionparam.cpp 9 to 11 in FableWin.pdb). The same change is due there.
- The tests do not see a block of malloc that is never freed (the nodes of the map, the block of a vector); see the table of the controls.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 18.
- Behaviour tests (`logs/kit_tests.log`): 18 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 18 rows pass, 0 stop.
- Call targets (step 4c): C_COMPDELETE_1: 368 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_COMPDELETE_1: 18 rows read, 46 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 18 row objects, 0 clashes; 12 new self names, 110 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_COMPDELETE_1 renamed homes 11 call sites 60 groups to look at 0
- Local classes (`local_models.py`): 18 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 350 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00428B10, go from strong to pick-any: 1 template function or member of a class template (0x00428B10).
- Full gate, all steps, on this stage: GATES_PASS on 7c73b56daf (`logs/land_check.log`).

## Landing

- Queue subject: land: the component pointer's delete goes through the component's destructor in every row (18 rows)
- Body: 0x00428B10 CCountedPointer<NUISystem::CComponent>::DeleteData is the member of the shared template now, and the 16 rows that wrote a copy of it which only freed the memory write the same one. The 81 copies with other bytes than their homes in these rows are gone. The rows stand on the shared headers, 0x00626E40 and 0x006276F0 are one file, and 18 new tests run the rows' own code. No function changes its bytes or its name.
