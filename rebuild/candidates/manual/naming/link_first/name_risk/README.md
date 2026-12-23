# Names that can send a call to the wrong function

2026-12-23, snapshot 83b8c40e2a. Owner: new builds wait until the names are consistent; this comes first. The test exe itself has no known
wrong binding, because the link generators bind by retail's address. These lists are what they correct, so what the source must learn to say itself.
Scope is consistency: a consistent stand-in name may stay, making it retail's is the later cosmetic job.

| order | list | what | size | effect in a plain link |
|---|---|---|---:|---|
| 1 | `CALLS.tsv` | a use in code whose name is not that of the row at retail's address | 558 name pairs; in rows' own code 798 uses in 642 rows | wrong function without a message where the name is defined elsewhere (34 uses mean another row, 566 a copy, 132 a shared name), else an open name |
| 2 | `SHARED.tsv` | one name on several rows | 142 names, 667 rows | one body for all. 91 names (298 rows) have the same code in all their rows, so the call does the same; 51 names (369 rows) do not |
| 3 | `TABLES_BY_CLASS.tsv` | class tables whose slots name the wrong function | 14,453 slots in 2,558 tables; 2,184 tables have no right copy | virtual calls reach the wrong function (6,340 slots another row, 1,257 a copy), else open names |
| 4 | `COPIES.tsv` | a landed function of which other objects carry a differing copy | 3,339 functions, 14,596 copies; 400 of them differ only in rows with other flags (no naming fault) | link.exe may take the copy instead of the row |
| 5 | `../LINK_OWN_NAMES.tsv` and the alias list | a call under another spelling | 9,281 names, 7,708 of them defined nowhere | an open name; no wrong call |

Where one edit closes many: 20 classes name 77 % of the wrong slots, 100 classes 87 %; 100 functions have 55 % of the differing copies. So the unit
of work is the class declaration in the shared header, not the single name. Not in the lists: 3,455 functions without a landed row whose copies differ
(`../PRIVATE_COPIES.tsv`); the exe reaches one of them.

Made by `mv2.py`, `copies.py`, `more.py` and `out.py` from the third link's folders (paths by `$S`). They are for ordering the work: no test with deliberate mistakes
yet, and `copies.py` ignores the offset behind a file-private name. A work list must be checked against `check_link.py` first.
Done means: `check_link.py` on the uncut objects without an alias list finds no wrong use and no open name.
