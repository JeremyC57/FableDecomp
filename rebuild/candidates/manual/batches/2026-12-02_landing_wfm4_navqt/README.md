# wfm4 landing (2026-12-02): unit NAVQT, new row 0x00A79B30 CNavQuadTreeNode::Initialise + 3 co-rows

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`. Hand-back: `pending/2026-12-01_wfm4_handback/NAVQT/`.

## Co-rows

- land_all run `2026-12-02_landing_wfm4_navqt_navqt`: 0x00A7A570 `??0CNavQuadTreeNode@@QAE@...`, 0x00A78E20 `CNavQuadTree::IsAreaClear` and 0x00A76640 `CNavQuadTreeNode::GoToHigherDetail`.
- All three are ported onto engine/CNavQuadTreeNode.h and engine/CANavQuadTreeNode.h. The header diff touches CANavQuadTreeNode.h.
- 13 CNavQuadTreeNode vtable slot lines were added (witness 0x00A7A570).
- The Initialise table line is respelled from `U?$vector` to the PDB `V?$vector`.

## New row

- 0x00A79B30 `?Initialise@CNavQuadTreeNode@@IAEXABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z`.
- It uses base flags and grades RELOCATION_MATCH strict on top of the co-rows. Its test passes.

## Moves and T3

- Moves: 0x00A7A570 and 0x00A79B30 agree_std -> agree_pdb; 0x00A76640 agree_unverified -> agree_pdb. agree_pdb is now 32,923.
- T3 nf285 0x0099A2F0 was pulled and restored unchanged.

## Ruling R-WFM4-6

- The new row and its test put `#pragma inline_depth(1)` / `inline_depth()`, with an `// Inline-budget:` line, around the `engine/CNavQuadTreeNode.h` include.
- This lands as debt D-NAVQT-7 because the header's own ??0CNavQuadTreeNode copy still reads EQ at 0x00A7A570.
- Follow-up F-NAVQT-8 moves it into a header opt-in.
- A size or `optimize` pragma around an include stays a blocker (OPIN).

## Debt

- D-NAVQT-8: 0x00A78E20 keeps its standalone HEAD test (R-WFB1-TEST).
- D-NAVQT-6: slots 20 and 22 (AddToIndexTable 0x00A789F0, ConvertIndexesToPointers 0x00A77CA0) are withheld untabled.
- D-NAVQT-1..5: pre-existing splits and pick-any pairs, unchanged or improved.

## Gates

- land_all OK (pk, witness: 17 of 17 control lines).
- Tracker: exactly 3 moves.
- Purity: genuine x4.
- Multi-target lines: 21 -> 21.
- Verifier: landable, may_land all four rows.
