# What is left at 685261addd: the match of all plans (part 1 of the second round)

**Left** = a landed row (or an address with two or more names) that has at least one open point. A point is open when, at this head,
1. a name in the row's code or in the binding table differs from the right name of the address (users read from the relocation census for rows whose census is current, else from the binding table and the words of the file); or the row's own name is wrong;
2. a class table the row stores differs from the one Fable.exe has; 3. a copy that the row uses differs from the landed home; 4. a constructor has a second strong definition.
An unused copy, and a name that is right everywhere, is not a point. CLOSED needs the wrong name or copy gone from source AND table; "file changed since" is never used as proof.
A row takes the weakest of its points; a point takes the strongest of its plans. READY and UNTRIED repeat what the plan's own columns prove; I compiled nothing.

## Numbers (last column: addresses with two or more names, each with the state of its weakest user; kinds: 1 names, 2 class table, 3 used copy, 4 rest)
| heap | rows | kind 1 | kind 2 | kind 3 | kind 4 | held by A | held by C | addresses with 2+ names |
|---|---|---|---|---|---|---|---|---|
| CLOSED | 2788 | 15 | 169 | 0 | 0 | 582 | 2206 | 17 |
| INKIT | 772 | 225 | 281 | 165 | 99 | 0 | 772 | 93 |
| INFLIGHT_A | 3019 | 1524 | 483 | 652 | 154 | 2961 | 58 | 926 |
| BDRAFT | 476 | 316 | 13 | 12 | 135 | 66 | 410 | 478 |
| READY | 2020 | 669 | 710 | 376 | 265 | 489 | 1531 | 509 |
| UNTRIED | 571 | 24 | 128 | 416 | 3 | 59 | 512 | 13 |
| STALE | 128 | 25 | 53 | 21 | 29 | 47 | 81 | 16 |
| HAND | 4839 | 3425 | 409 | 206 | 799 | 3273 | 1566 | 2896 |
| OPEN | 818 | 466 | 122 | 205 | 25 | 309 | 509 | 17 |
| NONE | 2291 | 1653 | 6 | 593 | 39 | 1807 | 484 | 459 |
| all | 17722 | 8342 | 2374 | 2646 | 1548 | 9593 | 8129 | 5424 |

**Left without kits and A's work: 11143 rows and 4388 addresses with 2+ names (2391 of these stand on no row of their own: the row is right, its users are not).**
In readers' lists: 7036 rows. Not in them: READY 2020, BDRAFT 476, UNTRIED 571 (builders); 700 rows of the cure table that stay with A (251 of them have another open point too); 340 plain respells with the name settled by script (DECIDED.tsv: 328 addresses).

## Bridge to A's 6,662 rows / 5,426 addresses
A's script gives 6991 rows at this head; A's 6,662 is the same script on an earlier head, less the kits then queued; I did not trace that difference (329 rows) row by row.
| step | rows |
|---|---|
| A script at this head (work lists and claims of C, less every file a landing touched) | 6991 |
| - of these: in a kit of C | -761 |
| - of these: in A's work | -2210 |
| - of these: closed, or nothing open in the row itself | -350 |
| + 1. on a list, but dropped because a landing touched the file; a point is still open | 431 |
| + 2. has an open edit in a plan (mostly hand lines), but stands on no work list | 4903 |
| + 3. uses a second name and no plan names the row (users read from the census, not from one witness) | 1335 |
| + 4. known only from the later lists: cure table, ~CSpawnedFuncBase, double constructors | 804 |
| = rows left here (without INKIT and INFLIGHT_A) | 11143 |

Addresses: A 5,426, here 5424 (the later head; the 2 are not traced); less 17 closed, 93 in kits, 926 in A's work = 4388 left.

## Faults found
- A's script: (1) drops a row once any landing touched its file, open point or not; (2) counts a row as planned when its address is in a plan, an `auto` line hides the `hand` lines (RS6 has about 5,400); (3) reads users from one witness line per spelling, so further users are missed; (4) all claims of C count as claimed, also closed ones.
- RS2: 4 of the `auto_row` lines and 63 `hand` lines with a new class in the row are not allowed (ruling RS2 1): now HAND, new shared header first.
- RS4: its proven texts are not in the repository (153 rows): UNTRIED or STALE, `RS4/tools/batch.py` makes them again.
- RS6 `for B`: lines where name used = right name (nothing to do) are dropped; lines that name the row instead of the called address are resolved from the census.
- Patches that are each proven alone but touch the same file (287 READY rows): the note says so, prove them together.
- RS1 G01/G03 (predicate class): 54 rows were landed by C_PREDBASE_1 and _2 in another form than the plan's patch, so the patch neither applies nor reverses: CLOSED. 33 further STALE rows whose old text is gone are marked `probably closed, look first`.

## Not decided, and why
- 235 addresses where the plans name different names (235 in CONFLICTS.tsv with the names asked): readers, first in the order; 32 settled by script (table stored by Fable.exe or PDB name that fits).
- 274 addresses without a name in any plan (globals, class tables of the library, functions): no list and no string gives a name; readers.
- 60 rows where the text cannot show whether the edit is in, 48 where only words of the old name still stand, 8 drafts of B without a base text: kept in the weaker heap.
- Cure table: "none" for constructors and destructors is not final (wrong declarations were tried): treat as not tried.
- The table line of a row can be behind the source: a CLOSED row is closed in both; 4 rows are STALE for the table line alone.

## Checks
- Apply check against `git apply --check` on 210 patches: 204 equal, 6 differ (all `edit is in` here against `cannot be reversed` there: lines around it changed; I compared the changed lines of five with the file, all are in; in the sixth, 006f9f90, the removed switch is gone and only two comment lines of the patch are missing).
- Sample by hand: seed 101: 47 read, 3 wrong; seed 202: 48 read, 0 wrong; seed 303: 46 read, 1 wrong; seed 404: 40 read, 1 wrong; seed 505: 40 read, 0 wrong; seed 606: 40 read, 0 wrong. Causes corrected each time, then everything run again: for-B line with old name = right name, for-B line without the address, per-file number called OPEN / user line said "settled" although the plans still disagree (19 rows) / edit is in, but the old class stands in no file at all (18 rows). Two faults the first reading of the samples passed over, found by later counts: 67 rows of RS2 called READY against the ruling, and the predicate rows above called STALE (9 of the rows read). So the first five samples had 14 wrong of 221 read, in five kinds, all corrected; the last sample was drawn after all corrections but one (a wrong note, heap right, corrected since).
