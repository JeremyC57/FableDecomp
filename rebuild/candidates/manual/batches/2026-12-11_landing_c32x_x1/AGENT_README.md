# C32X run x1: owner fix for 0x0041A7E0 C2DBoxF::C2DBoxF(const C2DVector&, const C2DExtentsF&) (unit OWN:0041a7e0, R-LNK2005-HEADER form)

One landed row, re-authored in place (`rows/0041a7e0.cpp` replaces `00/41/C2DBoxF_C2DBoxF_0041a7e0.cpp`; path unchanged).
Leaf unchanged: `??0C2DBoxF@@QAE@ABVC2DVector@@ABVC2DExtentsF@@@Z`.

## Why
- The HEAD row defined the constructor strongly (selection 1) over local C2DVector / C2DExtentsF / C2DBoxF models.
- Every object that includes the shared engine/C2DBoxF.h extents constructor (FABLE_RETAIL_C2DBOXF + _EXTENTS) and keeps it out of line
  emits a pick-any copy (selection 2). This includes Codex pass 32 row 0x0054E6F0 CViewport::Draw (x1n), so it gets LNK2005 (own_dups=1 at HEAD).
- **The change:** the row now emits the header's inline body through a scaffolding placement-new helper under `#pragma inline_depth(0)`,
  the form of the landed corners constructor 0x004371A0 (GOTCHAS nf86 / nf88). No local models remain.

## Gates
| | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x0041A7E0 | MATCH / MATCH | HEADER_POLICY / MATCH | PASS (landed test, unchanged) |

- pk: 1 EQ / 1 NOADDR, no NEQ.
  - NOADDR is the scaffolding helper.
  - EQ is placement `operator new` `??2@YAPAXIPAX@Z` from `<new>`, a pick-any copy that `inline_depth(0)` keeps out of line. It is EQ at
    0x00405C10, where the table already binds that symbol (witness 0x009F7AD0). The 0x004371A0 / 0x0042D910 forms emit the same copy, and
    805 landed sources include `<new>`. The landed 0x00405C10 row (self `?CFourierAnalysis_00405c10@@YAPAXPAX0@Z`) links beside x1's new
    object with 0 duplicates (checked). It is an added pick-any copy from a shared header with an exact name, EQ at a retail address
    (GOTCHAS nf387). Purity genuine. No banned text. objcheck9 on the new object: 0 bad.
- **PDB sets:** fablewin only (FableWin 0x018B13C0). The old comment said Ego_r.pdb, but egor_pdb_names.tsv has no line, so the comment now
  says FableWin. One PDB set: used as proven, no descriptive line.
- **evidence/LINK_x1_x1n.txt:**
  - Every copy of the constructor has the same bytes (relocation fields zeroed). That covers the new owner, x1n, three landed includers
    compiled at HEAD with their own flags (0x0064822A, 0x00648820, 0x0064CCB3), and the HEAD owner.
  - The new owner, x1n and the three includers link with 0 duplicates.
  - At HEAD, the strong owner already clashed with those includers (1 duplicate). So x1 also clears that existing clash. 34 landed sources
    define FABLE_RETAIL_C2DBOXF_EXTENTS; I compiled three of them.
- inplace: no self or label change (no SELF_SYMBOLS.tsv; relabel.tsv header only).

## Landing files
TABLE_CHANGES, CATALOG_CHANGES, DESCRIPTIVE_CHANGES, DEBT: header only. EXPECTED_MOVES: none.

## Tracker
evidence/TRACKER_SIM.tsv: no move (0x0041A7E0 stays agree_pdb). Base: trk/rec.json at a851b52337. The address is untouched by the runs
landed since then.

## Base / T3
- orig/ matches a851b52337. None of my landed runs since then touches 0x0041A7E0. Not re-checked against 6ce66c46a2.
- T3_PORT_QUEUE: no line for 0x0041A7E0 / 0x0054E6F0 (my UNITS line OWN:0041a7e0).
- 0x00651273, also listed under this unit, stays held by OWN:00643970 / OWN:00643be2 / SX:00651273.

## Landing order
x1 first, then x1n.
