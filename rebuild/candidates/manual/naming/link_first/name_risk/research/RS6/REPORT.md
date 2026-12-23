# RS6: the 9,281 names used for a landed row that has another name

| input | auto | by hand | open | no code uses the name | another researcher renames the row | account B's plan | account C's range |
|---|---|---|---|---|---|---|---|
| 9,281 | 1,486 | 3,855 | 398 | 365 | 103 | 349 | 2,725 |

C: the coordinator's count was 2,678; by the address of the landed row it is 2,725 (FOR_C.tsv, decided but not edited). 53 of the auto names also have a caller in B's lines (FOR_B.tsv).

**Auto.** 1,776 rows, 120 shared headers, 33 groups. All patches were put into one tree and every row compiled from it: own function equal to Fable.exe, every other function and every class table as before, calls under the landed name (PROVEN.tsv). By form: 961 plain, 240 with the old body kept as an inline function, 22 explicit specializations, 263 with a one-line class in the row.

**Curve** (closed names after N rows): 60 = 79, 120 = 139, 299 = 318, 590 = 553, 830 = 808, 1,085 = 1,180, 1,776 = 1,486.

**Order.** H000 (headers) first, always.
- G001-G007: 410 rows, 357 names; nothing else needed. Two of the groups also wait for a rename by RS3 or RS5 (GROUPS.tsv `comes_after`; so do some later groups).
- G008-G012: 241 rows, 246 names; owner question 2. G013-G016: 194 rows, 211 names; owner question 3.
- G017-G030: 803 rows, 623 names; files that a claim, another researcher or C also edits.
- G031-G033: 128 rows, 49 names; proven, but 52 landed rows must first get their right name by hand (WAIT_ROWS.tsv), and 5 callers must follow. Applied earlier, their callers name a function that does not exist.
- HU, HT, HR, HS, HG: the hand lines, each with the declaration to write.

**How to apply** (repo root): `python3 RS6/tools/apply.py WORKTREE H000 G001 [--check]`, then `respell_batch.py build RS6/groups/G001/KIT.tsv OUT --hand RS6/groups/G001/HAND.tsv --headers`. HEADERS.txt in each group lists the headers it needs.

**Copies.** 1,547 of the names are defined by other objects too (the list said 1,573; 26 not reconciled): COPIES_OF_ALIASES.tsv. 326 of them are used and not the same as the row: COPIES_FIRST.tsv, do these first; most need a hand.

**Pitfalls**
- 23 renamed rows take a name of which another object has a different copy (RENAME_CLASH.tsv): take that copy away in the same kit.
- `tools/closure.py` shows after any regrouping whether each new name exists on its row and no caller keeps a name its row gives up.
- H000 adds lines to headers: run `pin_asserts.py` after it. Declarations are opt-in under new macros `FABLE_RETAIL_<CLASS>_<NAME>_DECL`.
- Adding a virtual declaration to a class model changes its size or makes the object emit a class table; those rows went to hand (88 for the table).
- VC7.1's cl never ends on some texts: use a time limit.
- Tests that declare a renamed row under its old name will not link.

**Checked.** 11,819 uses read in Fable.exe: 11,817 go to the landed row, 2 elsewhere (in OPEN.tsv). 20 random cases of that and 20 random name decisions read by hand: 20 and 18 held; the other 2 (00c2d800, 004534a6) rest on a landed or used name without a second source. Deliberate mistakes: 60 of 60 changed bytes, 241 of 241 swapped table slots, 517 of 517 shifted targets found; selftest.py 7 of 7.

**Not done.** 153 open names are rows to which RS3 and RS5 give different names (owner question 4). The landing gate, link and tests were not run, and `respell_batch.py build` was not run on these kits (only its reader was tried on them: 2,172 lines, every one with its pair). 5,822 uses outside the caller's own function were not checked against an address. C's range was not edited. The tree is the snapshot at ef54e71a97; run `--check` first on a newer one.
