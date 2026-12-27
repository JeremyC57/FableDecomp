# C_OPINIONVEC_1: opinion definitions and the hero's opinion deed log write their own class tables, 7 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

7 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_OPINIONVEC_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0047200D | `void * COpinionDeedReactionDef_scalar_deleting_dtor(CEngineSubPrimitiveText *, int, uns...` | `void * COpinionDeedReactionDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00472033 | `_ForwardCall_00472033` | `std::vector<EOpinionAttitudeType>::~vector<EOpinionAttitudeType>(void)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00471F97 | `std::vector<EOpinionAttitudeType>::vector<EOpinionAttitudeType>(std::vector<EOpinionAttitudeType> const &)` | 0x00471F60 |
| 0x00472038 | `std::_Vector_base<EOpinionAttitudeType>::~_Vector_base<EOpinionAttitudeType>(void)` | 0x00472033 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00472033 _global -> std::vector<EOpinionAttitudeType>.

**Not a plain rename.** Two constructors and a copy constructor of the definitions and the destructor of the deed log stood on private copies of their classes with a few empty virtual functions, so the class tables they write had one to three slots. The destructor of the member `Attitudes` had the placeholder `_ForwardCall_00472033`, and the deleting destructor 0x0047200D was a hand-written function with a made-up name. 0x006C9C30 had its right name, but got it from a local class with an empty constructor that Fable.exe does not have. A call through a missing slot would read the bytes behind the table. The kit has 7 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01233FF4 | `COpinionSourceDef` | 25 | 25 | 4 | 25 | 0 | 0x00456FFE |
| 0x012361DC | `COpinionDeedReactionDef` | 25 | 25, 26 | 4, 5 | 25 | 0 | 0x00471F60 0x0047200D 0x00479574 |
| 0x0125EA44 | `CTCHeroOpinionDeedLog` | 28 | 1 | 0 | 28 | 0 | 0x006C5D70 0x006C9C30 |

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0047200D | `?COpinionDeedReactionDef_scalar_deleting_dtor@@YIPAXPAUCEngineSubPrimitiveText@@HI@Z` | `??_GCOpinionDeedReactionDef@@UAEPAXI@Z` |
| 0x00472033 | `_ForwardCall_00472033` | `??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x00471F97 | `??0CAttitudeVector@@QAE@ABV0@@Z` | `??0?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@ABV01@@Z` | 0x00471F60 |
| 0x00472033 | `?COpinionDeedReactionDef_Member_dtor@@YIXPAUCOpinionDeedReactionDef_Member@@@Z` | `??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ` | 0x0047200D |
| 0x00472038 | `_ForwardTarget_00472038` | `??1?$_Vector_base@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ` | 0x00472033 |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0047200D. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00456FFE | COpinionSet COpinionSourceDef allocator less map pair | none |
| 0x00471F60 | CAttitudeVector COpinionDeedReactionDef | none |
| 0x00479574 | CDefString COpinionDeedReactionDef _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x006C5D70 | CCharString COpinionDeed COpinionDeedReaction CTCBase CTCHeroOpinionDeedLog CWitnessesSearchingDeed _List_base _List_node _List_node_base _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less list map pair | none |
| 0x006C9C30 | CTCHeroOpinionDeedLog | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/COpinionDeedReactionDef.h | FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_CTOR | takes the declarations of the default constructor and the copy constructor away | 0x00471F60 0x00479574 |
| engine/COpinionSourceDef.h | FABLE_RETAIL_COPINIONSOURCEDEF_IMPLICIT_CTOR | takes the declaration of the default constructor away | 0x00456FFE |

**Three implicit constructors.** Ego_r.pdb and FableWin.pdb both mark 0x00456FFE, 0x00479574 (default constructors) and 0x00471F60 (copy constructor) as compiler-generated, in the class records. The classes declare none in these files, and each row equals Fable.exe that way. The homes change from strong to pick-any; all three stand on the MAY list.

**0x00472033 is `~vector<EOpinionAttitudeType>`.** Its only caller is the deleting destructor 0x0047200D, slot 0 of 0x012361DC, for the member COpinionDeedReactionDef::Attitudes. FableWin.pdb and Ego_d.pdb have the name. Fable.exe has the function as a 5-byte jump to the base destructor 0x00472038. The line of rebuild/oracles/descriptive_names.tsv for the placeholder is deleted.

**The deed log.** 0x006C5D70 uses the shared headers with the switches of its constructor 0x006C5A80. The tree's `_M_erase` stays a call there, as in Fable.exe (0x006C4F80). 0x0047200D and 0x006C9C30 are thin rows of 0x00479574 and 0x006C5D70. The one stand-in that step 4c counts is there: 0x006C5D70 calls the compiler's own `??_I` (vector destructor iterator, 0x00401400), whose landed row carries the name `VectorDestructorIterator`, as at HEAD.

**Thirteen unused copies of 0x00472033 stay.** 0x0047955B 0x0067C370 0x0067C4D0 0x0067C520 0x0067C6D0 0x0067C720 0x0067C7E0 0x0067C8B0 0x0067C9F0 0x0067CA70 0x0067CB20 0x0067D610 0x0067D6B0 hold a pick-any copy with 14 bytes: the base destructor is expanded where Fable.exe jumps to it. The owner's rule "Allow unused copies" (2026-12-23) covers them:

- (a) Nothing in these objects refers to the copy except its own debug record: read from the objects step 6b compiled with the kit, all relocations (class tables included) and weak aliases (logs/unused_copies.refs.txt).
- (b) The copies stand at HEAD under this name and the kit leaves them as they are. 0x0047955B includes a header of the kit; no other row of the thirteen includes one. The whole objects of all thirteen are the same before and after, apart from the path hash of an unnamed namespace (logs/whole_objects.txt).
- (c) Copy and home do the same, run on the same built objects: 60 runs each, every block run in both, both deliberate mistakes found, for each of the thirteen (logs/control/unused_copies.emu_valid.txt).
- (d) 0x00472033 stands before all thirteen in link_order.txt (line 3386; the first of them, 0x0047955B, line 3562).
- (e) Cures tried, eight forms. None leaves a row as good as it is now:
  1. An empty inline specialization of the destructor, size option and `inline_depth(0)` around it, on all eleven source rows (0x0067C4D0 and 0x0067D610 are thin rows of 0x0067C520, read in its object). The copy equals the home in all thirteen, but every row pays for it, read from the cured objects:
     - Four rows lose their own function: 0x0047955B, 0x0067C370, 0x0067C520 and 0x0067D610.
     - Nine rows keep it, and get a wrong copy that is USED: 0x0067C4D0, 0x0067C6D0, 0x0067C720, 0x0067C7E0, 0x0067C8B0, 0x0067C9F0, 0x0067CA70, 0x0067CB20 and 0x0067D6B0. Their copy of the deleting destructor `??_GCBlurredAttitudesDef` (0x0067C520) has 70 bytes and equals Fable.exe now; with the cure it has 62 and differs. The class table `??_7CBlurredAttitudesDef` in each of the nine objects refers to the weak `??_E`, whose default is this copy. An unused wrong copy would become a used one, which no rule allows. The copy of `~CBlurredAttitudesDef` (0x0067C370) goes from 49 equal bytes to 41 that differ.
  2. The same with STLport's body and without `inline_depth`, tried on 0x0047955B, 0x0067C370 and 0x0067C6D0: the copy stays 14 bytes.
  3. The size option at the end of the file, all thirteen rows: the copy stays 14 bytes, ten rows lose their own function.
  4. and 5. `inline_depth(0)` at the end, with and without the size option, all thirteen rows: the copy equals the home, twelve rows lose their own function, and 0x0067C6D0 calls a wrong name in place of the vector's copy constructor 0x0046EECF.
  6. An explicit instantiation: no effect.
  7. `~_Vector_base` as a function of its own without `inline`, eleven source rows: the copy stays 14 bytes.
  8. A forced inline specialization: the compiler still writes the copy, 14 bytes.

- Cures tried for 0x0047955B 0x00472033: see the list above.
- Cures tried for 0x0067C370 0x00472033: see the list above.
- Cures tried for 0x0067C4D0 0x00472033: see the list above.
- Cures tried for 0x0067C520 0x00472033: see the list above.
- Cures tried for 0x0067C6D0 0x00472033: see the list above.
- Cures tried for 0x0067C720 0x00472033: see the list above.
- Cures tried for 0x0067C7E0 0x00472033: see the list above.
- Cures tried for 0x0067C8B0 0x00472033: see the list above.
- Cures tried for 0x0067C9F0 0x00472033: see the list above.
- Cures tried for 0x0067CA70 0x00472033: see the list above.
- Cures tried for 0x0067CB20 0x00472033: see the list above.
- Cures tried for 0x0067D610 0x00472033: see the list above.
- Cures tried for 0x0067D6B0 0x00472033: see the list above.

**Tests.** 0x0047200D and 0x00472033 have new tests; the old ones worked on models under the made-up names. Every row's test was run with the new text and passes.

**Comments.** The head comments of the seven rows name the shared headers and the class tables now; what they said about local models went with the models.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00456FFE, 0x00471F60, 0x00479574, 0x006C5D70, 0x006C9C30.
- Slot names against the homes: all 156 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work


## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 7.
- Behaviour tests (`logs/kit_tests.log`): 7 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 7 rows pass, 0 stop.
- Call targets (step 4c): C_OPINIONVEC_1: 28 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_OPINIONVEC_1: 7 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 7 row objects, 0 clashes; 7 new self names, 2 identical pick-any copies elsewhere, 13 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 3.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_OPINIONVEC_1 renamed homes 6 call sites 4 groups to look at 0
- Local classes (`local_models.py`): 7 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 173 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the 13 unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.
- **Selection change (step 7d).** 5 homes, 0x00456FFE, 0x00471F60, 0x0047200D, 0x00472033, 0x00479574, go from strong to pick-any: 1 deleting destructor, 1 member of a class template (0x00472033), 3 with the reason in HOME_CHANGE.tsv (0x00456FFE, 0x00471F60, 0x00479574).
- Full gate, all steps, on this stage: GATES_PASS on eca025de13 (`logs/land_check.log`).

## Landing

- Queue subject: land: class tables of the opinion definitions and the opinion deed log, and ~vector<EOpinionAttitudeType> by its own name (7 rows)
- Body: COpinionDeedReactionDef (0x012361DC, 25 slots), COpinionSourceDef (0x01233FF4, 25 slots) and CTCHeroOpinionDeedLog (0x0125EA44, 28 slots) come out of the shared headers now and equal Fable.exe slot by slot. The vector destructor 0x00472033 and the deleting destructor 0x0047200D get their real names.
- Ship with SHIP_UNUSED_OK=1: the kit leaves 13 unused outside copies of 0x00472033, listed in DIFFCOPY_OK.txt (owner, 2026-12-23, "Allow unused copies"; EXTRA_RULES.md). There is no DIFFCOPY_REF.tsv, because no code refers to any of them.
