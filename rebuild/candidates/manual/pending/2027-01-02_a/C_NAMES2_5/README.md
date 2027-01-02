# C_NAMES2_5: the sort of CWideString is one file, and each of its functions has one name

Eighteen rows and one shared header. Sixteen rows are the sort of CWideString; seven of its functions change their name. The two others, 0x00662820 and 0x009C7EF0, get their right line in self_symbols.tsv. All eighteen tests are new and run the row's own object.

## Read this first

- **Each address keeps a function of its own.** Sixteen addresses have a function before the kit and sixteen after it. 0x004977D0 is the file, the other fifteen are thin rows of it, and its object has a function for each of the sixteen addresses.
- **No call gets another target.** Before the kit, seven functions stood outside `std` and their callers called them so, while the other nine stood in `std`. Now every call inside the sort goes to the `std` function. The local models of CWideString are gone too. Three of them, in 0x004975E0, 0x00497740 and 0x004977D0, declared 0x0099AF10 as `operator const wchar_t*()`; none called it. Every call of 0x0099AF10 in the sort is `GetAsCharArray`, its one name.
- **The text is plain.** stlport/fable_sort.h holds STLport's sort as templates, without noinline and without __forceinline. VC7.1 with /Gr expands the helpers and calls them as Fable.exe does, and writes the functions in the order of their addresses.
- **The object has eight functions more, and Fable.exe has them too.** They have no row; see below.

## Names

| Address | Was | Is |
|---|---|---|
| 0x00497060 | `_Push_heap`, outside `std` | `std::__push_heap` |
| 0x00497200 | `__unguarded_partition`, outside `std` | `std::__unguarded_partition` |
| 0x00497350 | `__make_heap`, outside `std` | `std::__make_heap` |
| 0x00497500 | `__linear_insert`, outside `std` | `std::__linear_insert` |
| 0x004975E0 | `__insertion_sort`, outside `std` | `std::__insertion_sort` |
| 0x00497620 | `__partial_sort`, outside `std` | `std::__partial_sort` |
| 0x00497740 | `__introsort_loop`, outside `std` | `std::__introsort_loop` |

All seven are templates over `CWideString*` and `NGameComponentHelpers::CCaseInsensitiveStringCompare`. They are descriptive (DESCRIPTIVE.tsv, seven lines), because no PDB has STLport. FableWin.pdb has this sort in frontend_game_component.obj with another library: `_Sort`, `_Push_heap`, `_Insertion_sort1` and others, with this comparator. The nine other names stay as they are. MANIFEST_RELABEL.tsv gives 0x00497060 and 0x00497160 their names in the list of addresses; they were `_Push_heap` and `_Adjust_heap` of no module there.

## Two old lines in self_symbols.tsv

| Address | Name in the table | Name in the source and in both PDBs |
|---|---|---|
| 0x00662820 | `CThingCreatureBase_Methods::IsAnimCombinationAnim` | `?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z` |
| 0x009C7EF0 | `CDataBank::ConvertNarratorNameToIndex` | `?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z` |

Their sources took the real class in an earlier port (HP7 and NF502, by their comments), and that port did not change the table. The builder takes a row only when a file of it changes, so each source has one changed comment line; the code is the same. Every line of the table was compared with the `// Leaf:` line of its row, and only these two are old. In six unwind rows the comment is old and the table right: 0x01212EE0, 0x01212EEB, 0x01212EF3, 0x01213050, 0x01213690, 0x01216318.

## Callers outside the sort

| Caller | Calls | Name that it calls |
|---|---|---|
| CFrontendGameComponent::GetWorldNames 0x00495890 | 0x004977D0 | `std::sort<CWideString*, CCaseInsensitiveStringCompare>` |
| CFrontendGameComponent::GetProfileNames 0x004959E0 | 0x004977D0 | the same |
| `std::__linear_insert` with `less<CWideString>` 0x009B58B0 | 0x00497460 | `std::copy_backward<CWideString*, CWideString*>` |

These are all the calls from outside (every `call` and `jmp` of .text, and every stored address). They used these names before, and neither the callers nor the two functions change their name.

## Eight functions of the object without a row

They stand between the sixteen in Fable.exe, at the places where our object has them. Nothing there calls them, and no address of them is stored. I compared all eight with Fable.exe, and all are equal.

| Address | Function | Bytes |
|---|---|---|
| 0x00496F90 | `std::swap<CWideString>` | 50 |
| 0x004970F0 | `std::iter_swap` | 50 |
| 0x004973A0 | `std::__copy_backward_ptrs` | 49 |
| 0x004973E0 | `std::__pop_heap_aux` | 81 |
| 0x00497440 | `std::make_heap` | 17 |
| 0x004974A0 | `std::pop_heap` | 81 |
| 0x004976C0 | `std::__final_insertion_sort` | 64 |
| 0x00497700 | `std::partial_sort` | 20 |

This kit makes no rows for them.

## Headers

- **stlport/fable_sort.h** is on the head already, committed alone. This kit is its first reader. It refuses 20 switches of stlport/fable_containers.h that would give a second form of a function (logs/log_switches.txt).
- **engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h, FABLE_RETAIL_CCASEINSENSITIVESTRINGCOMPARE_BODY**, off by default, set by 0x004977D0 only: `operator()` has its body in the class, as FableWin.pdb has it in game_component_helpers.hpp, lines 20-22.
- Header proof: 4 landed rows in 4 files, preprocessed with the header of the head and the new one: 0 differ; with a class planted in the header: 4 differ. These are the files that read the header at the head: 0x00495890, 0x004959E0, 0x00496EE0 and 0x004977D0. The builder's line "18 includers, 16 differ" below counts after the kit: the sixteen rows of the sort, which the kit changes, and the two callers, which do not differ.

## Homes

Eight homes go from strong to pick-any, none goes to strong: 0x00497060, 0x00497160, 0x00497200, 0x00497350, 0x00497500, 0x004975E0, 0x00497620 and 0x00497740. All are templates now, so they need no MAY line. Outside the kit no landed row defines one of the names, so no copy can stand before a home.

## Tests

Each test of the sort links the row's object and has its own string functions: copy constructor, destructor, `operator=`, `GetAsCharArray` and `_wcsicmp`. They write down every call. A model in the test writes down what has to come, and the test compares all calls in their order, every string of the array and of the places around it, the result, the stack and the registers that the caller must find unchanged. None links without the object (logs/selflink.txt).

logs/variants.txt: 612 planted mistakes, one instruction at a time, 585 rejected. The 27 left change nothing that Fable.exe's code could show:

- 11 read another stack word as the comparator, which has no members and whose value nothing uses;
- 5 are in filler instructions;
- 5 pass another number than 0 in the argument that only carries a type;
- 4 take the same value from another register;
- 2 change a mask by a bit that the following comparison does not see.

## Checks

```
build: 18 rows proven, 16 renames, 18 leafeq, 9 self respells, 14 table lines, 7 predicted moves (tracker check: matches (7 moves)), 0 lines left
--headers: 18 includers of 1 headers, 16 differ
3d: orphan_check rc 0
orphan check: 9 symbols lose their last address
strong-definition pre-check: 18 row objects, 18 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 10 new selves (0 homes define no copy, 0 anonymous-namespace), 57 candidate objects read (7 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_NAMES2_5: 18 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_NAMES2_5: 105 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 0 objects, 0 bad
strict leaf + headers: 18 / 18 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_NAMES2_5 18 rows, 0 not PASS
PKGATE C_NAMES2_5 PASS
alignment: 18 rows, 0 differ
KIT_C_NAMES2_5_PRECHECK_PASS
```

- logs/copies.txt: 684 landed rows whose own text names the comparator or `copy_backward`, compiled at the head. Only rows of this kit define a function of the sort, and every copy is equal to Fable.exe.
- HAND.tsv has 16 lines. Nine are own names of rows: the seven of the table above and the two old lines. The other seven are calls inside the sort; kt/pairs.py read them from the objects, old and new name at the same place, with the address from Fable.exe (logs/callee_pairs.txt). None was typed.
- The nine names that lose their last address are the same nine.
- home_change.py --report, both directions: 18 rows measured, 10 unchanged, 8 changed, 0 not measured. logs/home_change.txt.
- EXPECTED_MOVES.tsv was written before the build, from the names. logs/moves_expected.txt is that list, logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- Seven rows get /Gr in the catalog (CATALOG_EDITS.tsv), as the nine others have it, because the unit has one set of flags.
- Stage hash 44baa86b635da09ccd05efb8b68c47155117922e (37 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the sort of wide strings is one file, and each of its functions has one name`
- Body: `Seven of the sixteen functions stood outside std and were called so. The sixteen are now one file on stlport/fable_sort.h, with the STLport names. Sixteen tests run the object and compare every string call with a model.`
