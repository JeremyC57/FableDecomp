# Used copies that differ from their home, compared with Fable.exe (2026-12-23 21:47)

`USED_COPIES.tsv`: every pair of `rebuild/oracles/link_order_first.tsv` whose copy is in use (7,662 pairs, 1,429 functions), read from the objects of the morning of 2026-12-23. Made by `coordinator/used_copies_scan.py`.
In all of them the home stands first in our link order, so our own link takes the right version. The rule is in EXTRA_RULES.md, "2026-12-23 21:41 owner decision".

| Result | Pairs | Functions | Meaning |
|---|---|---|---|
| not in retail | 4,913 | 981 | to fix; 20 functions make 2,727 of them (~CSpawnedFuncBase 519, _Rb_global step functions 546, placement new 243, ~CScriptGameResourceObjectMovieBase 184) |
| shape only, call targets differ | 638 | 82 | to fix; the same shape stands in retail as another function |
| form in retail elsewhere, call targets fit | 1,938 | 449 | a reader decides: "?" behind an address means that a called name has no address in self_symbols.tsv; a match under another class proves nothing |
| equals the home now | 171 | 73 | settled, the pair can leave the link order list |
| not in the object of this morning | 2 | 1 | look again |

The column "behaviour" is RS4's word: 471 of the pairs are "differs" and come first.
