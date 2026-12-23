# RS5: calls that reach the wrong function (state of the repo: ef54e71a97; objects: snapshot 83b8c40e2a)

| input | auto | hand | for B | open | right as it is | sum |
|---|---|---|---|---|---|---|
| CALLS (558) | 234 | 143 | 173 | 6 | 2 | 558 |
| SHARED names (142, 667 rows) | 61 | 54 | 21 | 6 | | 142 |
| SPLIT_VARIABLES (74) | 52 | 22 | | | | 74 |

Every entry has its own line in `ENTRIES.tsv`. "for B" = the 185 addresses and rows that a plan of B rewrites (`FOR_B.tsv`, no edit of mine).
`EDITS.tsv`: 1,161 edits, 882 ready (patches/ 722, rows/ 92, thin/ 62 of 66 files, 6 done at HEAD), 279 by hand. `closes` counts an entry at its last edit; 566 entries.
Curve in file order: 50 edits 15 %, 200: 35 %, 400: 51 %, 882 (all ready ones): 60 %, 1,161: 100 %. A name on many rows closes only with its last row (98 rows for one name).

How to use: `patch -p1 < patches/<row>.*.diff`; `rows/<row>.cpp` replaces the row's file (92 tree rows); `thin/<row>.cpp` also replaces it and the row takes the owner's compiler flags.
`USES.tsv` (491 lines) = every other spelling at an address that gets a new name: same kit as the new name. A pointer-table edit holds several names in one cell: use its patch, not respell_batch. No header block is needed.

Proof: all 722 patches were applied to copies and compiled with the lane's cl: the row's own function equals retail in every one (address fields masked). Rows and thin rows: the same; two differ by one callee name (009580E0 thin, 009AAD20 tree).
Call targets: 4,692 address fields of the edited functions were compared with the name of the retail address; the edits bring in no name that belongs to another row, except where `CALLEES.tsv` says so. 12 tree and sort rows therefore take a new name too (group "companion names", 9 rows; 3 are B's).
Checks: pointer tables 20 of 20, thin rows 20 of 20, tree order 58 of 58, table-named destructors 63 of 63, `ScalarDeletingDestructor` 124 of 124, own destructors 25 of 27 (2 explained by hand), `??_G` 17 of 21 (4: table without RTTI or in no table), map `clear` 21 of 24 (weakest rule).
Deliberate mistakes were found: wrong class, wrong table, flipped code byte, one name at two addresses, wrong variable address, a dropped entry. No 20-case check: names typed by the callers (66 rows).

Pitfalls
- `ScalarDeletingDestructor_<addr>` and `<stem>_<addr>` are link-only names. 11 rows keep a proven name by choice (OPEN Q2).
- 5 pointer-table rows change their own name with the pointer type (the evidence says so).
- respell_batch will refuse 3 names (0052E830, 0055B9D0, 0055AEF0): other rows use them wrongly for derived overrides.
- The typed-list patches call names that the `retail destructors` rows of 0x00C2xxxx bring: same kit.
- s_unit_check, respell_batch and the land gates were not run. An owner of thin rows needs a full `// Leaf:` line.

Not done / not checked
- By hand, not compiled: deleting destructors with an RTTI table, 14 CVectorMap / list rows (headers do not compile alone or hang cl), 8 tree rows, rows typed by their callers, 26 initializer / atexit pairs (4 without a proven name).
- 48 entries are file statics or anonymous types with the right name on both sides: only a common unit would close them (OPEN Q1).
- 9 addresses that the lists could not read are answered through the name, not the call.
- The rows in USES were not compiled with the new names.
- Corrected 2026-12-23 (ED1, E1_CLEAR_1): the `clear()` names of this list are not to be used. In a pair the lower address is `_Rb_tree::clear`, the higher `map::clear` / `set::clear`; five pairs here are reversed (0x0047C880, 0x00528340, 0x0052DE50, 0x00783D90, 0x007ACE20), and 0x00674790 is `map::clear`, 0x00638E50 `set::clear`.
