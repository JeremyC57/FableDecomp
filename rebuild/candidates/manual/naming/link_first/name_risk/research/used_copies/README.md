# Copies that differ from their home, compared with Fable.exe (2026-12-23, corrected 21:57)

**Correction.** The first version of this file called all 7,662 pairs "used copies". That was wrong: the column `name_used` of `link_order_first.tsv` says that landed code somewhere uses the NAME. Whether the copy itself is used was counted now, from the relocations of its own object: 3,735 copies are, 3,927 are not. Unused copies may stay (owner, "Allow unused copies").

`USED_COPIES.tsv`: the 7,662 pairs, read from the objects of the morning of 2026-12-23. `references_in_object` = 0 means unused. Made by `coordinator/used_copies_scan.py` and `used_copies_refs.py`.
In all of them the home stands first in our link order, so our own link takes the right version. The rule is in EXTRA_RULES.md, "2026-12-23 21:41 owner decision".

| Result | Used copies | Unused | Meaning for a used copy |
|---|---|---|---|
| not in retail | 2,734 | 2,179 | to fix |
| shape only, call targets differ | 177 | 461 | to fix; the same shape stands in retail as another function |
| form in retail elsewhere, call targets fit | 727 | 1,211 | a reader decides: "?" behind an address means that a called name has no address in self_symbols.tsv; a match under another class proves nothing |
| equals the home now | 96 | 75 | settled, the pair can leave the link order list |
| not in the object of this morning | 1 | 1 | look again |

To fix: 2,911 used copies of 865 functions in 2,043 rows; 20 functions make 1,404 of them (~CSpawnedFuncBase 519, ~CScriptGameResourceObjectMovieBase 111, CVectorMap::LowerBound 172, CScriptThing::GetPThing 99).
The column "behaviour" is RS4's word: 315 used copies are "differs" (187 of them to fix) and come first.

**2026-12-24:** USED_COPIES.tsv in this folder is out of date (it leaves out the used `??_G` copies). The full scan over all 58,960 landed rows is in naming/link_first/agents/C/plans/R2/R5/USED_COPIES/: 7,252 used copies differ, 3,263 have no known home.
