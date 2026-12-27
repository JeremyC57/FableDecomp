# C_ACTTAB_3: the bed action and the base creature action on the shared headers, with their whole class tables

Account C kit, made on C's second machine. 5 rows, 4 new tests, one shared header with declarations behind switches that are off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at d88b53eec3, gated at d678e2f70e.

**On top: what needs reading**

- **Changes its selection, strong to pick-any:** 0x004DABBC, the constructor of `CTCActionUseBed` (MAY list of A; HOME_CHANGE.tsv). It is written in the class now, as in the original: the line table of FableWin.pdb puts it at tc_action_use_bed.hpp, line 14 (A's srclines.py). FableWin.pdb has the function in tc_register.obj, next to the functions that only that object uses, and tc_action_use_bed.obj has no constructor. The callers in FableWin.exe agree (A's fwcallers.py): the constructor (function 248) has one user, `Alloc` (246), and stands behind it; between them is only `StatGetClassTypeName` (247).
- **Two more rows are pick-any under their new names:** 0x004DAC1A, a deleting destructor that the compiler writes, and 0x00696830, a member of a class template.
- **Two rows get their real names:**
  - 0x004DAC1A: `??_GCTCActionUseBed@@UAEPAXI@Z` for a free function with a made-up name. It becomes a thin row of 0x004DABBC (Option S); it had a hand-written body.
  - 0x00696830: `CCountedPointer<CAnimationEntry>::Reset`, `?Reset@?$CCountedPointer@VCAnimationEntry@@@@QAEXPAVCAnimationEntry@@@Z`. Its caller 0x00693C70 passes a new `CAnimationEntry` for the member `PAnimEntry`. It had `CCountedPointer_00696560::Reset`.
- **Two moves in the name tracker** (EXPECTED_MOVES.tsv): 0x00696560 and 0x00696830 go from "several spellings, none known" to "several spellings, one from a PDB". They stay open: 0x00696560 still has its old name as a row, and 0x00693030 still calls 0x00696830 by an old one (section 4).
- **0x00693C70 names the global 0x013BA8B4 `CCreatureActionBase::StaticCurrentActionID`** (Ego_r.pdb, FableWin.pdb and Ego_d.pdb); it had the made-up `NextActionID`. 0x00692450 has the real name already.
- **`optimize("s")` at the end of 0x007EBDD0 is new:** the copies of the template functions, which VC7.1 writes at the end of the file, are compiled for size as their homes are. It makes two copies equal, homes 0x004D696C and 0x004D995F. The own function is behind neither pragma of the row: `optimize("", on)` stands in front of it. The row has a second `optimize("s")`, round the header and the helper, so that the copies of the constructor and the deleting destructor equal their homes 0x004DABBC and 0x004DAC1A.
- **Two never-called helpers** in an unnamed namespace, marked "Fidelity: scaffolding, not retail", in 0x004DABBC and 0x007EBDD0. The first makes the unit write its own pick-any function; the second is the first user of the class table, and VC7.1 gives the copy of the deleting destructor the mode of that first user.
- **The used `??_GCTCActionUseBed` in 0x007EBDD0 has the 28 bytes of its home 0x004DAC1A** because the never-called helper makes the compiler write it in the size mode; without the helper it has 83.
- **Two unused copies in 0x00693C70 differ from their homes, both new:** the two constructors of the tree of `map<long, CCharString>`, homes 0x00450E6E (22 bytes, copy 27) and 0x0045170F (42 bytes, copy 56). The homes are compiled for size. Nothing in the object refers to the copies. DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name them; the order pairs are in link_order_first.tsv since 2464cd0e1d.
- Cures tried for 0x00693C70 0x00450E6E: the size mode at the end of the file (the own function has 399 bytes for 321). Declaring the constructor only is no cure: the own function has it expanded.
- Cures tried for 0x00693C70 0x0045170F: the size mode at the end of the file (the own function has 399 bytes for 321). Declaring the constructor only is no cure: the own function has it expanded.
- **`// Leaf:` lines written:** new in 0x004DAC1A 0x00696830; name changed or made full in 0x007EBDD0.
- **The kit corrects tables, names and copies; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x004DABBC, constructor of `CTCActionUseBed` | the shared class since C_APPEAR_1, the constructor written in the row | the constructor written in the class, engine/CTCActionUseBed.h |
| 0x004DAC1A, its deleting destructor | a free function | thin row of 0x004DABBC |
| 0x007EBDD0, its destructor | local classes, 1 of 32 functions | engine/CTCActionUseBed.h |
| 0x00693C70, constructor of `CCreatureActionBase` | local classes for the string, the pointers, the containers and the action; the 70 slots of its own table were right, the tables of the two pointers had an invented second slot | engine/CCreatureActionBase.h, CAnimationEntry.h, CThingCreatureBase.h and the shared pointers and containers |
| 0x00696830, `CCountedPointer<CAnimationEntry>::Reset` | a local class made for the one function | an explicit instantiation of the member of engine/CCountedPointer.h |

- **engine/CTCActionUseBed.h**, on top of the version of C_APPEAR_1: `FABLE_RETAIL_CTCACTIONUSEBED_INLINE_CTOR`, off by default, writes the constructor in the class; without it the declaration of C_APPEAR_1 stays. With the switch off, the 3 rows that see the header have the same text after the preprocessor as at HEAD.
- The code of 0x007EBDD0 is aligned to 16, as at HEAD.

## 2. Evidence

- **Before the build, on 4b37a93047 and again on 3364ed7b55 (with C_APPEAR_1):** own functions equal in 5 of 5 rows. The rest of this line on 4b37a93047: 6 class tables, 168 slots, every one right by name. Calls and data targets of 26 functions compared with their homes: 0 new wrong names. One symbol changes its selection, the constructor above. Strong-definition check: 0 clashes. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new. At HEAD there were two: `??_GCTCActionUseBed` in 0x007EBDD0 (83 bytes for 28) and the deleting destructor of the creature pointer in 0x00693C70 (home 0x004D6915). An unused copy that differed at HEAD in 0x007EBDD0, `~CTCActionUseBase` (home 0x004DA967), equals its home now.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 5 of 5 missing none | names with another letter 0. The used copies are the same as above.
- **On the built objects,** no function, table or data refers to any of the unused copies (logs/control/unreferenced.txt), and they have the bytes of the copies that were run.
- **The two unused copies were run against their homes** from Fable.exe with account B's `emu_valid.py --mut` (logs/control/): 90 runs the same for each, all blocks run (1 of 1), mistakes found 2 of 2 and 4 of 4.
- **Tests.** Four rows have a new test that runs the row's own function from the row's object. Those of 0x004DAC1A and 0x007EBDD0 are account C's second builder's (D2); two stand-ins were added to the last. 0x004DABBC keeps its test from C_APPEAR_1, of the same kind; it passes on the new object. All pass with freed blocks filled with 0xDD, and none asks anything of freed memory. The expected values were taken from the code of Fable.exe.
- **Control:** at least one conditional jump turned round in each function (a changed store in 0x004DABBC, which has none); the tests notice every one.

## 3. Counts by list entry

- **Two rows get their class tables right** (0x007EBDD0, 0x00693C70): every slot name right, and no copy that a slot uses differs from its home. 0x004DABBC and its thin row 0x004DAC1A write the table right too; 0x004DABBC did so since C_APPEAR_1. 0x00696830 stores no class table.
- 0x007EBDD0 and 0x00693C70 stand on account C's list of the 35 rows that are left; with this kit they leave it.

## 4. Not checked, and left out

- **Open names of 0x00696560:** its home still has the spelling `CCountedPointer<CIVRecord_00696560>::DeleteData`; 0x00696830 calls it by its real one, `CCountedPointer<CAnimationEntry>::DeleteData`. The home is not in the kit.
- **Open names of 0x00696830:** 0x00693030 still calls it by `CAnimationEntryPointer::Reset`.
- **Open name of 0x013BA8B4:** 0x00693B30 still writes `g_NextCreatureActionID`. 0x00693DC0 already has the real name in its text; neither row is in the kit, and both still have a class of their own.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: both are in the tree, 0x00450E6E and 0x0045170F before 0x00693C70. Nothing to add for A.
- Queue subject: `land: the bed action and the base creature action use the shared headers, with their whole class tables (C_ACTTAB_3)`
- Body: `The local class of the bed in the destructor declared 1 of 32 virtual functions, and the pointers in the creature action had an invented one. The deleting destructor of CTCActionUseBed comes from the compiler, and the counted pointer to an animation entry has its real name.`
