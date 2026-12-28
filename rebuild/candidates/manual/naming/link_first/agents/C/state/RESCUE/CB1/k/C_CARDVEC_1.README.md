# C_CARDVEC_1: the vectors of the tavern cards' definitions, two Transfer functions and three tree constructors from the shared headers

Account C link-first kit, 34 rows, all edited.

**Open work, first.** The tests of 14 rows are models: each runs a copy of its function that is written in the test, does not link the row's object and shows nothing about its source. Ten of them are copy loops or a single _Construct (0x004EBDB0 0x004EBDF1 0x004EC03F 0x004EC08A 0x004F9DB7 0x004F9F62 0x004FA087 0x004FA22C 0x004FA3E3 0x004FA516). The other four, 0x004FA277 0x0067CAD0 0x0067CC50 0x0067CDD0, call functions of their own object that need whole definitions; a test for them needs a stand-in for the definition's base and its vectors.

**On top.** One row more than first planned: 0x004FA0A9, see below. Seven proof lines for three pick-any copies that differ from their homes: see "Copies that differ". Two switches exist only because VC7.1 calls what Fable.exe expands: FABLE_RETAIL_STLP_COPY_FORCEINLINE and FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE.

**Claims.** 0x004FA22C and 0x004FA516 were released by account B. 0x0067CDD0 was taken from ED4; no HAND.tsv of A's plans has it. ED1's CALLS_5 and ALLRS6 name the callees 0x004EBDF1 and 0x004EC08A, the first of them for the row 0x004EBEDB; the names are the same as here.

**0x004FA0A9, TransferVectorOfSubComponents<CCardDef>, comes along** because its object at HEAD defines and uses a copy of `vector<CCardDef>::erase` with 71 bytes, and 0x004FA1F0, 60 bytes, gets that name here. Its source keeps its flags and its text; two lines are new:

- FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: resize 0x004FA1A8 is only declared, so the copies of resize, erase and `CCardDef::operator=`, which all differed from their homes, are gone.
- `#pragma optimize("y", on)` behind the instantiation: VC7.1 compiles the deleting destructor of CCardDef at the end of the file with the settings that hold there. With it the copy equals its home 0x004EC0D4 (28 bytes; 31 at HEAD).

**Order.** stlport/fable_containers.h stands on the text of C_OPENTAB_3, 0x004EBDF1 on C_OPENTAB_2.

## What was wrong

- 29 rows declared their classes in the file, 159 class definitions in the sources of HEAD (nested ones included), the vectors and their allocators among them. The three tree constructors were free functions, 0x004EBDF1 is on the shared headers since C_OPENTAB_2.
- 14 rows had a name that is not the function's: see "Names".
- **0x004EBDF1 said "Name: Ego_d.pdb".** That was my mistake in C_OPENTAB_2: no PDB has the symbol. The name stays; this kit corrects the comment and adds the line in descriptive_names.tsv.

## What to read

- **3 rows have a body of more than one line, or helper text:** 0x004EBC16 0x004EC0B3 0x004F9A90
- 0 rows are one function with a body of one line on the shared class.
- 25 rows have no body of their own, only the instance of an STLport template: 0x004DA61A 0x004DA636 0x004EBCA9 0x004EBD8D 0x004EBDB0 0x004EBDF1 0x004EBE62 0x004EBEDB 0x004EBF32 0x004EC01C 0x004EC03F 0x004EC08A 0x004EC10F 0x004F9D7B 0x004F9DB7 0x004F9F62 0x004F9FA3 0x004FA087 0x004FA0A9 0x004FA1F0 0x004FA22C 0x004FA277 0x004FA3E3 0x004FA434 0x004FA516
- 6 rows are thin: they include another row's file (table below).

## What changes

- **The vector of CCardPositionsDef and the vector of CCardDef** are now instances of the shared STLport 4.6 text, with the shared element classes. The functions of one vector:

| function | CCardPositionsDef | CCardDef |
|---|---|---|
| operator= | 0x004EBCA9 | 0x004EBF32 |
| _M_allocate_and_copy | 0x004EBEDB | 0x004EC10F |
| _M_clear | 0x004EBD8D | 0x004EC01C |
| erase | 0x004F9D7B | 0x004FA1F0 |
| _M_fill_insert | 0x004F9DF8, not in the kit | 0x004FA277 |
| _M_insert_overflow | 0x004F9FA3 | 0x004FA434 |
| __copy_ptrs, from const | 0x004EBDB0 | 0x004EC03F |
| __copy_ptrs | 0x004F9DB7 | 0x004FA22C |
| __copy_backward_ptrs | 0x004F9F62 | 0x004FA3E3 |
| uninitialized_fill_n | 0x004FA087 | 0x004FA516 |
| __destroy_aux | 0x004DA61A | 0x004DA636 |
| _Construct | 0x004EBDF1 | 0x004EC08A |

- **0x004EBC16 CTavernGameCardBaseDef::operator=** is the compiler's own in both class records. The members are written out in the row in their order, because the compiler's own form is not at hand under this row's settings.
- **0x004F9A90 and 0x004EC0B3** are the Transfer functions of CTavernGameCardBaseDef and CCardDef on the shared classes.
- **One file for a class.** The thin rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x004E26BC `CShopDef::Alloc` | 0x004DBAAF |
| 0x004EC526 `CObjectAugmentationsDef::Alloc` | 0x004DB97B 0x004DB9C8 |
| 0x0067C720 `std::fill<CBlurredAttitudesDef>` | 0x0067CAD0 0x0067CC50 0x0067CDD0 |

- **These headers get opt-ins,** all off by default:

| header | opt-in | what it does | rows that need it |
|---|---|---|---|
| stlport/fable_containers.h | FABLE_RETAIL_STLP_COPY_FORCEINLINE | expands the copy loop in __copy_ptrs | 0x004EBDB0 0x004F9DB7 0x004EC03F 0x004FA22C |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_COPY_BACKWARD_PTRS_DECL_ONLY | only declares __copy_backward_ptrs, so the caller sets the tag it passes, as Fable.exe does | 0x004FA277 |
| engine/CCardDef.h | FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE | copy constructor and assignment with a body, expanded | 0x004EC03F 0x004EC08A 0x004FA22C 0x004FA277 0x004FA3E3 |
| engine/CTavernGameCardBaseDef.h | FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_PACKOFFSET | the member PackOffset (C2DVector, +0x64) in place of two floats | 0x004EBC16 0x004F9A90 |

- **Why FABLE_RETAIL_STLP_COPY_FORCEINLINE is a switch of its own.** FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE has the same text for __copy, but it also expands __copy_ptrs into its caller. The four rows are that __copy_ptrs, a function of its own in Fable.exe.
- **Scaffolding.** The opt-in in engine/CCardDef.h is not retail text. Both class records mark the two functions as the compiler's own. Fable.exe expands them in the five rows, VC7.1 calls them when they are left to the compiler.
- **PackOffset** has this name and type in Ego_r.pdb (+0x64). The header had PackOffsetX and PackOffsetY; rows without the opt-in keep them.

## Names

- **14 rows get another symbol:**

| what was wrong | rows |
|---|---|
| a function named after the size of its block (`Alloc_64ByteStruct`, `Alloc_24ByteStruct_6`, `Alloc_24ByteStruct_8`); it is the constructor of the tree's base | 0x004DB97B 0x004DB9C8 0x004DBAAF |
| the vector without its allocator argument | 0x004EBCA9 0x004EBEDB 0x004EBF32 0x004EC10F 0x004F9FA3 0x004FA434 |
| public in place of protected | 0x004EBD8D 0x004EC01C |
| other template arguments | 0x004EBDB0 0x004EC03F |
| a class of its own, `CBlurredAttitudesDefVector` | 0x0067CC50 |

- **In all three PDBs:** 0x004EBC16 0x004EBCA9 0x004EBF32 0x004EC0B3 0x004F9A90.
- **In no PDB:** all others. They are STLport 4.6 instances, and the PDB builds use another STL. The name follows from the template of STLport 4.6 and from the element, which the calls and the element's size give. Those whose spelling changes, and 0x004EBDF1, get a line in descriptive_names.tsv.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object.

| table | class | slots | rows |
|---|---|---|---|
| 0x01230BA0 | CDefPointeeBase | 10 | 0x004DB97B 0x004DB9C8 0x004DBAAF 0x0067CAD0 0x0067CC50 0x0067CDD0 |
| 0x01230BCC | CDefClassBase | 25 | 0x0067CAD0 0x0067CC50 0x0067CDD0 |
| 0x01230CBC | CParentDefClassBase | 25 | 0x0067CAD0 0x0067CC50 0x0067CDD0 |
| 0x01241F9C | CShopDef | 25 | 0x004DBAAF |
| 0x01243974 | CObjectAugmentationsDef | 25 | 0x004DB97B 0x004DB9C8 |
| 0x012439DC | CCardPositionsDef | 25 | 0x004EBDF1 |
| 0x01243A44 | CCardDef | 25 | 0x004EC08A 0x004FA0A9 0x004FA277 |
| 0x0125B8AC | CBlurredAttitudesDef | 25 | 0x0067CAD0 0x0067CC50 0x0067CDD0 |

## Copies that differ

Two copies stand as at HEAD and nothing refers to them: `CCardDef::CCardDef` in 0x004FA0A9 (18 bytes; home 0x007D7A00, 51) and `CCardDef::~CCardDef` in 0x004FA0A9 and 0x004FA277 (5 bytes; home 0x007D7950, 33). They need no proof line.

Four rows' objects hold seven pick-any copies that differ from their homes. No function that the rows use refers to one of them. Each has a proof line in DIFFCOPY_OK.txt: emu_valid.py runs home and copy side by side, every block of both runs, and every mistake that it plants is found (logs/control). Each home stands before the row in link_order.txt, so the linker takes the home; the line numbers are in the table (head b7a983488c, as in the proof lines; at 9cbcf46579 all but 1137 are two lower, in the same order).

| Row (line) | Copy | Home (line) | Bytes, copy for home | Refers to the copy | Refers to those |
|---|---|---|---|---|---|
| 0x004FA277 (21693) | `CCardDef::operator=` | 0x007D79C0 (21690) | 33 for 63 | nothing | - |
| 0x0067CAD0 (14466), 0x0067CC50 (14468), 0x0067CDD0 (14470) | `CDefClassBase::operator=` | 0x00431F10 (1137) | 102 for 77 | the copies of `CParentDefClassBase::operator=` 0x00431ED0 and `CBlurredAttitudesDef::operator=` 0x0067C490 | nothing |
| 0x0067CAD0 (14466), 0x0067CC50 (14468), 0x0067CDD0 (14470) | `vector<EOpinionAttitudeType>::~vector` | 0x00472033 (3355) | 14 for 5 | nothing | - |

The file of the three rows, 0x0067C720, stands in line 14460. Three settings of it were tried. Bytes of each function, a wrong size in bold:

| setting | 0x0067C720 | 0x0067CAD0 | 0x0067CC50 | 0x0067CDD0 | `CDefClassBase::operator=` | `~vector` |
|---|---|---|---|---|---|---|
| wanted | 177 | 77 | 344 | 100 | 77 | 5 |
| as the file is | 177 | 77 | 344 | 100 | **102** | **14** |
| FABLE_RETAIL_CRESOURCE_ASSIGN | **145** | 77 | 344 | 100 | 77 | **14** |
| FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY | 177 | 77 | **328** | 100 | **102** | 5 |
| `#pragma optimize("s", on)` at the end of the file | **31** | **52** | **237** | **73** | **72** | **14** |

So neither copy can be cured in this file without a change of a row that equals Fable.exe. The home of `~vector` is a jump to `~_Vector_base` 0x00472038, 14 bytes; the copy has that body in place.

- **Why 0x004FA277 differs.** The home comes from a unit compiled for speed and has CParentDefClassBase's assignment expanded, the copy calls it. HEAD's object of the row has the copy too, with a frame pointer.
- **Why the three others differ.** They are thin rows of 0x0067C720, `std::fill` for the same element, whose object has the same two copies at HEAD.
- Cures tried for 0x004FA277 0x007D79C0: with the class header included before `optimize("s")`, the row equals Fable.exe, but the copy of ??_GCCardDef 0x004EC0D4 differs then, and the class table holds that one.
- Cures tried for 0x0067CAD0 0x00431F10: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_CRESOURCE_ASSIGN the copy calls the assignment of CResource, but 0x0067C720 has 145 bytes then, not 177, because Fable.exe has the assignment expanded there. With the size setting at the end of the file 0x0067C720 and all three rows differ.
- Cures tried for 0x0067CAD0 0x00472033: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY the copy is equal, but 0x0067CC50 differs then (328 bytes, not 344), and so do the copies of the destructors 0x00430300 and 0x0067C370. With the size setting at the end of the file 0x0067C720 and all three rows differ.
- Cures tried for 0x0067CC50 0x00431F10: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_CRESOURCE_ASSIGN the copy calls the assignment of CResource, but 0x0067C720 has 145 bytes then, not 177, because Fable.exe has the assignment expanded there. With the size setting at the end of the file 0x0067C720 and all three rows differ.
- Cures tried for 0x0067CC50 0x00472033: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY the copy is equal, but 0x0067CC50 differs then (328 bytes, not 344), and so do the copies of the destructors 0x00430300 and 0x0067C370. With the size setting at the end of the file 0x0067C720 and all three rows differ.
- Cures tried for 0x0067CDD0 0x00431F10: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_CRESOURCE_ASSIGN the copy calls the assignment of CResource, but 0x0067C720 has 145 bytes then, not 177, because Fable.exe has the assignment expanded there. With the size setting at the end of the file 0x0067C720 and all three rows differ.
- Cures tried for 0x0067CDD0 0x00472033: the row includes the file of 0x0067C720, whose object has the same two copies at HEAD. With FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY the copy is equal, but 0x0067CC50 differs then (328 bytes, not 344), and so do the copies of the destructors 0x00430300 and 0x0067C370. With the size setting at the end of the file 0x0067C720 and all three rows differ.

## Tests

- **18 rows have a new test that links the row's object:** 0x004DB97B 0x004DB9C8 0x004DBAAF 0x004EBC16 0x004EBCA9 0x004EBD8D 0x004EBE62 0x004EBEDB 0x004EBF32 0x004EC01C 0x004EC0B3 0x004EC10F 0x004F9A90 0x004F9D7B 0x004F9FA3 0x004FA0A9 0x004FA1F0 0x004FA434. The functions that a row calls are the test's own and write down their arguments; the test compares the whole list of calls and the state of the vector or the definition behind it. The Transfer tests compare the offset and the type of every field.
- **Old tests they replace.** Those were models too. The ones of 0x004EBD8D and 0x004EC01C defined __destroy_aux, which the rows now bring as a copy.
- **Control.** In the object of each of these rows one instruction at a time was changed (a jump turned round, a constant or a field's offset raised by 4) and the test linked with it: 212 changed objects, 201 fail. The 11 that pass do the same as the function:

| row | changed instruction | why the function does the same |
|---|---|---|
| 0x004EBE62 | the first store of 0 to `_M_finish` goes to `_M_end_of_storage` | both words are written again before anyone reads them |
| 0x004DB97B 0x004DB9C8 0x004DBAAF | `and` of the header word with 4, not 0 | the block's address is written over it |
| 0x004FA0A9 | `sub esp` takes four more bytes of stack | nothing reads them, and `leave` restores the stack |
| 0x004FA0A9 | `jg` at +0x6C turned to `jle` (upper half of the 64-bit stream position) | the upper half is always 0; the jump passes only the test "lower half below 0", unsigned, which is never true |
| 0x004EBF32 | four more bytes of stack | nothing reads them, and the frame pointer restores the stack |
| 0x004F9FA3 0x004FA434 | `and` of the local block pointer with 4, not 0 (new length 0) | the word holds the old size there, which is 0 |
| 0x004F9FA3 0x004FA434 | the comparison of the count with 1 becomes one with 5 | the branch for one element does what one turn of the loop does |

- For 0x004EBD8D and 0x004EC01C a control that never frees and one that frees twice both fail too.
- The other 16 tests are as at HEAD. Those of 0x004DA61A and 0x004DA636 link the row's object, 14 are models (see on top).

## Proof

- **Bytes.** All 34 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 10 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** 0 differ. The copies that differ are used by nothing, or only by copies that nothing uses: 0x00431F10 in three rows, see "Copies that differ" (usedcopies.py calls that "used").
- **Copies outside the kit (step 6b).** 0 clashes. Two landed rows, 0x00679560 and 0x0067C570, hold a pick-any copy of 0x004DBAAF's function (`_Rb_tree_base` of the map from EOpinionAttitudeType to float) that differs from the home, 27 bytes for 22. Nothing in the two objects refers to it, and it is the same as at HEAD; step 6b lists it because 0x004DBAAF gets that name here (logs/OUTSIDE_COPIES.txt).
- **Selection change (step 7d).** 4 homes, 0x004DB97B, 0x004DB9C8, 0x004DBAAF, 0x0067CC50, go from strong to pick-any. 4 are members of class templates (0x004DB97B 0x004DB9C8 0x004DBAAF 0x0067CC50): the language rule makes them pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 34 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 34576 landed rows outside the kit include one of the 3 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 111 references to landed or bound functions, 0 to a wrong address or value. calltgt.sh shows seven calls to a home whose binding line still has another name, in the constructors and the destructor that the headers bring into the tree rows: 0x004DB97B and 0x004DB9C8 to 0x004DF8AD, 0x004EBAB0 and 0x004EB98F, 0x004DBAAF to 0x004DF92A. The homes' own Leaf lines have the names used here. The copies have the homes' bytes, and their references were compared one by one: 0x004DD301, 0x004DD2D7, 0x004E8212 with 0x00BFEA14 (free), 0x004DD3C4.
- **Things (ROWDATA).** 34 rows read, 1 thing compared, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 34 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0). localmodel.py: three hits, 0x004EBC16 0x004EBCA9 0x004EBF32, "defines an operator"; the three rows are assignment operators themselves.

**Names closed.** EXPECTED_MOVES.tsv has 25 addresses that got a name: 13 end as agree_descriptive, 8 end as agree_std, 4 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): four names. `erase` 0x004F9D7B, 0x004FA1F0 and 0x0067CAD0: the PDBs' signature has the iterator classes of their STL; in STLport 4.6 the iterator of a vector is a pointer. `resize(n, value)` 0x0067CDD0: the PDBs list only the overload with one argument for this vector; Fable.exe's function takes two, and Fable.exe is built with STLport 4.6, which has this one.

**LEFT.tsv.** No line: the build proved all 34 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x004F9DF8,** _M_fill_insert of the vector of CCardPositionsDef, keeps its local classes. Its object has the class table 0x012439DC, whose slot 0 names a copy of ??_GCCardPositionsDef that must equal the 38 bytes of 0x004EBE96. On the shared headers the copy calls the destructor and has 31 bytes. More than 60 combinations of settings were tried; only `inline_depth` expands the destructor there, which is not allowed.

## Landing

- Queue subject: land: the vectors of the tavern cards' definitions from the shared headers, 34 rows
- Body: 34 rows. The functions of vector<CCardPositionsDef> and vector<CCardDef> are instances of the shared STLport text; 14 rows get their right names, and 0x004EBDF1's name source is corrected.
