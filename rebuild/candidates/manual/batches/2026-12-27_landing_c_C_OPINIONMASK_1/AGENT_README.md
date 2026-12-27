# C_OPINIONMASK_1: COpinionReactionMaskDef stands on its shared header, the compiler makes its constructor

Account C link-first kit, 8 rows, one shared header, one name.

## What was wrong

- **The constructor 0x00456CE1** was written out on a class of its own. Ego_r.pdb and FableWin.pdb mark it as the compiler's own in their class records, and the line table of FableWin.pdb has no line for it.
- engine/COpinionReactionMaskDef.h declared the constructor, so that Alloc 0x0045DE51 could call the written one.
- 0x00456CFB (GetSizeofClass) had a class of its own too and returned the number 0x48.
- 0x00450828 had a wrong name.

## What to read

Three files:

| file | what it holds | thin rows on it |
|---|---|---|
| 0x0045DE51 | COpinionReactionMaskDef::Alloc | 0x00456CE1 (constructor), 0x00456CFF (deleting destructor), 0x00453447 (map constructor), 0x00451957 (tree constructor), 0x00451135 (tree base) |
| 0x00456CFB | COpinionReactionMaskDef::GetSizeofClass | none |
| 0x00453465, outside the kit | map<EOpinionDeedType, bool>::map() | 0x00450828 |

The table of the class, 0x01233D84 with 25 slots, stands in the object of 0x0045DE51.

## What changes

- **engine/COpinionReactionMaskDef.h:** the opt-in FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES loses the declaration of the constructor. Its one user at HEAD is 0x0045DE51.
- **0x00456CE1 goes from strong to pick-any** (HOME_CHANGE.tsv). Source: the class records of both PDBs (tmp1/compgen2.py). Its one reference in Fable.exe is the `jmp` at 0x0045DE5F in Alloc.
- 0x00451135, 0x00451957 and 0x00456CFF have been thin rows of 0x00456CE1 since C_TREEBASE_1. They include the file of Alloc now, as 0x00456CE1 and 0x00453447 do, so all six name one file.

**On top.** 0x00456CFB returns `sizeof(COpinionReactionMaskDef)` in place of 0x48.

## Names

| Address | New | Old |
|---|---|---|
| 0x00450828 | `_Rb_tree<EOpinionDeedType, ...>::_M_erase(node*)` of map<EOpinionDeedType, bool> | `CTree::BuildTreeArray` |

- Its calls are 0x0045083A in itself and 0x00451167 in `clear` 0x00451159 of the same tree. No PDB lists it, because the PDB builds use another STL; it gets a line in descriptive_names.tsv.
- The other names are as at HEAD: 0x00456CE1, 0x00456CFB, 0x00456CFF and 0x0045DE51 stand in all three PDBs, 0x00453447 in FableWin.pdb and Ego_d.pdb.

## Tests

- **Five tests are new:** 0x00450828, 0x00453447, 0x00456CE1, 0x00456CFB and 0x0045DE51. They were models that ran a copy of the code in the test itself. All run the row's object now.
- **What they check.** The order of the calls, the object and the arguments of each, what is written, and that nothing else is written. 0x0045DE51 is asked with and without a block from operator new. 0x00450828 frees four subtrees; every node must be freed once, after its right subtree and before its left one.
- **The tests of 0x00451135, 0x00451957 and 0x00456CFF** are those of C_TREEBASE_1 with one more line: Alloc is in their object now, so they define operator new too and fail when it is called.
- **Controls.** 17 wrong objects fail: 3 for 0x00456CE1, 3 for 0x0045DE51, 1 for 0x00456CFB, 5 for 0x00450828 and 5 for 0x00453447. Three right models (0x00456CE1, 0x00450828, 0x00453447) pass.

## Proof

- **Bytes.** All 8 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 6 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 2 homes, 0x00450828 and 0x00456CE1, go from strong to pick-any. 0x00450828 is a member of a class template: the language rule makes it pick-any. The other one stands in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00456CE1). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 8 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 1 landed row outside the kit, 0x00681CD0, includes the changed header. Its text after the preprocessor does not change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 13 references to landed or bound functions, 0 to a wrong address or value, 0 to a home with another name.
- **Things (ROWDATA).** 8 rows read, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 8 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 1 address that got a name, 0x00450828; it ends as agree_descriptive.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no name with another signature.

**LEFT.tsv.** No line: the build proved all 8 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x0045DD05,** operator=, and **0x0045DD00,** Copy. operator= is the compiler's own too by both class records, but its row still writes it out on a class of its own. Only COpinionReactionMaskDef::Copy 0x0045DD00 uses it, so both have to be one unit on the shared header. Built for size that unit equals Fable.exe in both rows, but 0x0045DD00 goes from section alignment 16 to 1 then, and size_stretch.py does not allow it: 3 function starts below it prove alignment 1, 10 are needed. Built for speed, Copy expands operator= (37 bytes for 5). The drafts, tests and controls of both rows are kept in account C's lane.
- **0x0045DE67,** `COpinionReactionMaskDef::Transfer`, still has a class, a map and an iterator of its own. It calls the map's `erase` 0x0045DEBA, which stands under `MapEraseState::Map_EraseNode`; that name has to be right first.
- FableWin.pdb has Alloc and GetSizeofClass on one line of a header, tc_opinion_of_hero_def.hpp line 13, so a macro in the class wrote them. They stay strong functions with a file of their own here, as at HEAD.

**Gate.** The full gate passed on FullDecomp-C 7b4500421b; stage sha bde01dde0ab86852b2bd7ffc3e40aa31fc4644f8.

## Landing

- Queue subject: land: COpinionReactionMaskDef has the compiler's own constructor
- Body: 8 rows. The default constructor of COpinionReactionMaskDef was written out on a class of its own; both PDBs mark it as the compiler's, so the shared class does not declare it and VC7.1 makes it. 0x00450828 was called CTree::BuildTreeArray and is the _M_erase of the EOpinionDeedType tree. Five tests are new and run the row's object.
