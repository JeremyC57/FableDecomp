# wfr3 landing (2026-12-02): closure pool C10, 4 rows, 7 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C10/` (15 units: 2 ported (4 rows), 4 header_lane, 9 held; VERDICTS one reason each).

## Rows

- 0x00A85360 `_Construct<CNavQuadTree::CNavigationLayer>` and 0x00A85E40 push_back are ported onto engine/CNavQuadTree.h, CArray.h, CVectorMap.h and stlport/fable_containers.h. They now call the PDB / STLport vector copy constructors.
- 0x00A85010 `??0CNavigationLayer@CNavQuadTree@@QAE@ABV01@@Z` (the implicit copy ctor owner) is ported off its row-local model, which had a made-up user copy constructor. It is now emitted as retail's pick-any COMDAT, which removes HEAD's NoDuplicates-vs-Any pair and its two leaf-referenced NEQ copies.
- 0x00AD75D0 (COptimisedSubMesh `_Construct`): relabel to std `_Construct`.

## Moves

- 0x00AD26D0, 0x00AD2730, 0x00A80B80, 0x00A83170, 0x00A83A30: split_fixable -> agree_pdb.
- 0x00AD75D0: agree_unverified -> agree_std.
- 0x00A85360: standin -> agree_std.
- agree_pdb is now 32,941.

## Ruling and debt

- **Ruling C10-R1 (yes):** `new (where) X(other);` in a never-called anonymous-namespace function is the RN-WN3A-3 emission harness for an implicit copy-constructor owner (DEBT C10-D2). Recorded in BRIEF_NF_BATCH.
- **Debt:**
  - C10-D1: mock HEAD tests.
  - C10-D3: gained pick-any copies (leafref n / reach n).
  - C10-D4 (added from the verifier's note): a placement-new `??2` pick-any pair beside 0x00ABCC20, which pre-exists at HEAD.

## Landing fixes

- head/payload.json for 0x00AD75D0 carried the pre-applied relabel; reset to HEAD's catalog fields (source and test equal).
- EXPECTED_MOVES addresses were normalised from `0x`-prefixed uppercase; the tracker, pk and witness stages were then run by land_check post.
- Both recorded in GOTCHAS.

## Gates

- lander 4/4.
- tracker exactly 7 moves.
- pk: 0 NEQ.
- witness: 0 of 4 rows missing a pair; control 4/4.
- purity genuine.
- T3: 5 lines closed.
- multi-target lines 21 -> 21.
