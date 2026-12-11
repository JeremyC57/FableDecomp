# C32X run y1: owner fix for 0x004FAB10 C2DBoxI::ContainsPoint (unit OWN:004fab10, R-LNK2005-HEADER form)

One landed row, re-authored in place, with a new test:
- `rows/004fab10.cpp` replaces `00/4f/C2DBoxI_ContainsPoint_004fab10.cpp`.
- `tests/004fab10_test.cpp` replaces `00/4f/C2DBoxI_ContainsPoint_004fab10_test.cpp`.
- Paths unchanged. Leaf unchanged: `?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z` (Ego_r + FableWin).

## Why
- The HEAD row defined ContainsPoint strongly (selection 1), declared by FABLE_RETAIL_UPDATE_NEAREST_INTERESTING.
- Objects that include the in-class body under FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31 (FableWin 0x01C82100) emit it as a
  pick-any copy. That includes Codex pass 32 row 0x0053E9A0 CScrollingViewport::ProcessEvent (y1n), so it gets LNK2005 (own_dups=1 at HEAD).
- **The change:** the row now takes that in-class body and emits it through an address-taking anonymous-namespace helper (GOTCHAS nf86 /
  nf88). The body text is the same as before.

## Test
- The landed test called a local stand-in model (old C2DPointI names) through inline assembly. gates.py grades that as asm, which is
  banned in a row test. `orig/004fab10_test.cpp` is that HEAD test, so a scan of orig/ will find the asm block there; that is expected.
- The new test declares the member out of line, links the row object (the pick-any copy), and checks 1,575 grid points round seven boxes
  (empty and inverted boxes, extreme long values) against the rule: lower bounds included, upper bounds excluded.
- It keeps the catalog pass pattern `OK_0x004fab10`, so no catalog change is needed.

## Gates
| | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x004FAB10 | MATCH / MATCH | MATCH / MATCH | PASS (new test, links-row) |

- pk: 1 NOADDR (the scaffolding helper), no NEQ. Purity genuine / genuine (the HEAD test grades asm). No banned text. objcheck9 new: 0 bad.
- **evidence/LINK_y1_y1n.txt:**
  - Every copy of ContainsPoint has the same bytes. That covers the new owner, y1n, the two landed PASS31 includers compiled at HEAD
    (0x0082E420, 0x0082E3D0), and the HEAD owner.
  - The new owner, y1n and the includers link with 0 duplicates.
  - At HEAD, the strong owner already clashed with the two includers (1 duplicate), so y1 also clears that existing clash.
- inplace: no self or label change (no SELF_SYMBOLS.tsv; relabel.tsv header only).

## Landing files
TABLE_CHANGES, CATALOG_CHANGES, DESCRIPTIVE_CHANGES, DEBT: header only. EXPECTED_MOVES: none.

## Tracker
evidence/TRACKER_SIM.tsv: no move (0x004FAB10 stays agree_pdb). Base: trk/rec.json at a851b52337; the address is untouched since then.

## Base / T3
- orig/ matches a851b52337. None of my landed runs since then touches 0x004FAB10. Not re-checked against 6ce66c46a2.
- T3_PORT_QUEUE: no line for 0x004FAB10 / 0x0053E9A0 (my UNITS line OWN:004fab10).
- 0x00509A20, also listed under this unit, stays held by many other units.

## Landing order
y1 first, then y1n. x1 / x1n are independent of y1 / y1n.
