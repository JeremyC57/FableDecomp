# NFB10 hand-back (BRIEF_NFB10, 2026-12-08): account B's acctB_b12ab8 Quadric name requests + B's 0x00645CE9 recheck

FABLE_ROOT wt_T1B2 (read-only, no git used anywhere). No account-B address touched: every run address checked case-insensitively against
the main checkout's UNMATCHED_ROWS.tsv (0 hits; positive control 0x0040A7F0 = 1 hit); B's 0x00ACCBF0 / 0x00645853 / 0x0048E0A2 read only.
Staleness: every orig/ file (26) equals the main checkout's current file; every deleted table line is in main's reloc_bindings.tsv and no
added (symbol, target) pair is there; the include tree is identical to main's; the manifest lines of the run addresses equal main's.

## Count: 3 runs, 13 rows, 13 ACCEPT, 0 rejected / held; 0 header changes; 12 tracker moves
| run | rows | what | B request | moves |
|---|---|---|---|---|
| quad | 11: 0x00AC7FC0, 0x00AD25D0, 0x00AD4A00, 0x00AD3900, 0x00AC6F50, 0x00AD1FC0, 0x00AD64C0, 0x00ACA450, 0x00AC7940, 0x00AD4CA0, 0x00AC6E80 | the six respells, the binders (0x00ACA450 off X_00aca450; 0x00AC7940 / 0x00AD4CA0 to the spellings B binds; 0x00AD25D0 for 0x00AC7FC0's callee), and 0x00AC6E80 onto the shared header (R3 debt) | acctB_b12ab8 lines 1-6 + R3 debt note | 11 |
| find2580 | 0x00AD2580 | not a fold: the map<ul,CCR> tree's non-const find, respelt off the set<ul> const find (which is 0x00AD2790); self line inserted | acctB_b12ab8 SPLIT line | 1 |
| statbar2 | 0x00645CE9 | `#pragma optimize("y", off)` removed (plain form matches) | B12B note | 0 |
Expected tracker moves: runs/EXPECTED_MOVES_ALL.tsv (12; stacked = sum of the single-run trackers).
Binding table: quad 6 deletes + 3 adds (42,086 -> 42,083 lines on the worktree table); find2580 / statbar2 none. No HAND_TABLE_CHANGES.
T3_PULL: quad pulls nf291 0x00ad64c0 (entry 73) and flatten2 0x00AD3900 (exact lines in runs/quad/T3_PULL.tsv).
land_check: pre stops only at the NFB10 claim for all three; lcrest PASS for quad (REL=nf291,flatten2) and find2580; statbar2's lcrest stops at
the open NFB10 claim line (it names 0x00645CE9), so its later stages were checked by hand (statbar2/README.md).
FOLD_LIST_ADDS.tsv: header only (0x00AD2580 is not a fold; retail has no ICF).

## Header opt-ins: none added. Existing macros used (per row in quad/README.md): B's FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION family and
FABLE_RETAIL_QUADRIC_COPTIMISEDFACE / CVERTEXPAIRCONTRACTION / CUNIQUEVERTEX / COPTIMISEDVERTEX_GROUPS; STLport FABLE_RETAIL_STLP_TREE_CONSTFIND,
_TREE_ERASE(_BODY), _TREE_INSERT_UNIQUE_HINT_BODY, _MAP_ORIGINAL_INSERT_BODY, _RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, _RB_GLOBAL_DECREMENT_SIZE_BODY.

## Landing order
quad, find2580, statbar2 -- all three independent (no shared file, header or table line); any order works. RULINGS_NEEDED R-NFB10-1 does
not block quad (it decides what happens to B's two strong copies after quad lands).

## Root files
B_ANSWERS.md (the answer per B line), RULINGS_NEEDED.tsv (R-NFB10-1, R3 Option S unit), NAME_FIXES.tsv (0x00AD6140 is the tree
operator=, not map::operator=; 0x00AD64A0 is the map forwarder), DEBT.tsv, FLAGS.tsv, R522_7.tsv; HEADER_REQUESTS / DESCRIPTIVE_NAMES /
HELD / FOLD_LIST_ADDS header only.

## Not done
Scope item 4 (PRIORITY nfb9b, the four CSymbolMap QAE binders 0x006F9BE0 / 0x006FD330 / 0x006FD400 / 0x00AF2160): not attempted. Each row
carries its own local CSymbolMap / CArray / CBankFile models, so each is a full row port onto engine/CSymbolMap.h; left for a fresh agent
(NFB9's NAME_FIXES line still stands).

## Learned
- A const / non-const pair of STL members compiles to byte-identical bodies at separate addresses; the caller's constness (QBE v QAE of the
  calling member, or a const wrapper) names each. A caller address must be checked against the function's real end before citing it.
- A row that compiles map::operator[] in its TU emits the iterator ++ / -- out of line, so it needs the size-optimised _Rb_global owner
  bodies too, or pk_all finds NEQ copies even though the row's own grade passes.
- 0x00AD64A0-style 18-byte forwarders (`push esi; push arg; mov esi,ecx; call X; mov eax,esi; pop esi; ret 4`) are STLport
  map::operator= over the tree's operator=.
