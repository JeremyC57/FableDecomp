# C_LASTTABLES_1: two markers of the Hobbe cave stand on the shared script classes, and their class tables are Fable.exe's

Account C kit, made on C's second machine. Two rows, 0x00D907B0 and 0x00D90B30, 2 new tests, 1 shared header with one switch that is off by default, no flag (plain /O2 /Oy /W3). No own function changes a byte (659 and 855). Built with VC7.1 RTM (cl 13.10.3077) at 65e6ebb97d, gated at 62aaaaaa3f.

**Copies that differ from their home** (uc_count.py): used: 0 total / 0 new; unused: 0 new.

**On top: what needs reading**

- **Both rows are on account A's list of faulty class tables of 2026-12-28** (agents/A/table_sweep_2026-12-28). At HEAD both wrote the table of `CScriptThing`, 0x01238C8C, with 1 of its 79 slots under the made-up name `CScriptThingInline`.
- **Both rows change their selection, strong to pick-any** (HOME_CHANGE.tsv, A's list), because `Main` is an inline function of its class. FableWin.pdb and Ego_r.pdb give the lines in the header, q_hobbecave.hpp:

| Class | Alloc and constructor | Init | Main |
|---|---|---|---|
| `CJamesCommentMarker` | 1693 | 1696-1697 | 1700-1740 |
| `CJamesCommentMarkerAdv` | 1744 | 1747-1748 | 1751-1792 |

- **The names change** from the stand-ins `?Main@CJamesCommentMarker@@QAEXXZ` and `?Main@CJamesCommentMarkerAdv@@QAEXXZ` to `?Main@CJamesCommentMarker@CQ_HobbeCaveScript@NScript@@EAEXXZ` and `?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ`. FableWin.pdb, Ego_r.pdb and Ego_d.pdb have each of them once, without an overload. Fable.exe refers to the functions from the class tables 0x012D5A5C and 0x012D5A78 only; no row calls them.
- **One scaffolding function in each file,** marked so, in an unnamed namespace: `CreateMarker` constructs the marker, so that the compiler writes the class table and with it the inline Main. In Fable.exe `Alloc` does that, 0x00D906D0 and 0x00D90A50; these are rows of their own with strong homes.

**Inline-budget:** one place in each file. `inline_depth(0)` at the return of the else branch, where the counter starts again: Fable.exe calls `~CScriptThing` 0x004AA840 there, in the exit it shares with the nested returns. Without the pragma the destructor is expanded there, the exit joins the loop's, and Main has 655 bytes for 659 and 851 for 855. No forced function.

## 1. What changes, and why

At HEAD the rows had their own models of the game interface, the script thing, the handle and the marker, and ended each object by hand at every exit. Now they stand on the shared headers, and the compiler ends the objects.

- **Header:** engine/CQ_HobbeCaveScript.h gets the two marker classes behind `FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMESCOMMENTMARKERS`. The class records of the three PDBs are the same: `ParentClass` +0x14 and `PMasterData` +0x18 protected, `Init` and `Main` private virtual, `GetParentScript` public virtual, `Alloc` public static. 24 rows and one test read the header; with the switch off the preprocessed text of all 25 is the same as at HEAD.
- **Class tables, now all Fable.exe's (vtgate2.py), five in each row:** `CScriptThing` 0x01238C8C with 79 slots, `CIsThingAlive` 0x012C32F0, `CPredicateBase` 0x012C2FF4, `CEntityScriptBase` 0x012C3224, and the marker's own, 0x012D5A5C and 0x012D5A78.
- **Copies equal to their homes, all that have one:** in both rows `~CScriptThing` 0x004AA840 and the deleting destructors 0x004AB170, 0x00CDDB40, 0x00CDEBF0, 0x00CDF160 and the marker's own (0x00D90790, 0x00D90B10); in 0x00D90B30 also `CScriptThing::IsAlive` 0x004AB130 and `IsDead` 0x004AA890.
- **Two things are inferred, no source shows them:** where the pragma stands, and the block round the counter, the distance and the loop. Without the block 3 and 6 bytes differ: the temporary "James" then does not share the counter's place on the stack.
- **The PDB's structure is not followed in one point:** the original has a one-byte local `TRetVoid`, and every exit is `return _Fail_Val.Return();`. With it the functions have 685 and 866 bytes; the rows have plain `return;`, as 0x00EF3F00.
- The size in the comment of 0x00D90B30 was wrong at HEAD (851); it is 855.

**The owner's three tests.** Matches retail: 659 of 659 and 855 of 855 bytes, all copies with a home equal, the class tables equal. Matches retail behaviour: the tests run the rows' own functions through every exit. Clean portable C++: shared classes, no asm, the one pragma stands in `#ifdef _MSC_VER`.

## 2. Evidence

- **Before the build, on the trial objects:** own functions equal; strong-definition check 0 clashes; clash check 0 pairs; class tables 2 of 2 rows; call targets: 0 new differences; local class models 0 new. Rows outside the kit that include a source of it: 0.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 2 of 2 missing none | names with another letter 0. The used copies are the same as above.
- **Tests:** 2 new ones, on the rows' own objects. Hobbes near or not, James near or not, the counter past its time or not, the comment accepted or refused, for the second marker the nymph dead or alive, changing from frame to frame, and the thread ending at each of its first 14 questions. The order of the calls, their arguments and every text, thing and counted block are checked. Tests outside the kit that take in a source of it: 0 (logs/testinc.log). No stand-in of a test is shadowed by the C library (altstage.py).
- **Control:** 119 single changes in the numbers, jumps and members of the two functions, one at a time: the tests notice 113. The other six are the same three in each: the second look at `HobbesCloseby` in one frame, which cannot differ from the first here, and twice another number than 1 for `true`.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- HOME_CHANGE.tsv: 0x00D907B0 and 0x00D90B30, strong to pick-any (account A's list).
- Queue subject: `land: two markers of the Hobbe cave stand on the shared script classes, and their class tables are Fable.exe's (C_LASTTABLES_1)`
- Body: `CJamesCommentMarker::Main and CJamesCommentMarkerAdv::Main are written inline, as both PDBs have them, with plain local objects. No own function changes a byte; both rows become pick-any.`
