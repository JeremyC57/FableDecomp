# r3_tree_loadheader (agent FIX3)

Row: 0x00BF7400 `CLandscapeBackgroundTreeNode::LoadHeader(CDataInputStream&)` (Ego_r 00a3edd0, FableWin 02de0670; 1929 bytes).
HEAD DIFFER(1444v1929) / strict LEAF_MISMATCH: a reconstruction on the `candidates/background_tree_node_compiled.h` model with a
hand-written read helper. New: RELOCATION_MATCH non-strict and strict, test PASS, on the shared headers.

## What changed
- `rows/00bf7400.cpp`: re-authored from the FableWin debug copy (statement order, locals bb0x..bb1z / n) on
  `engine/CLandscapeBackgroundTreeNode.h` (PASS22 + UPDATEBACKGROUNDLOD opt-ins, which already declare LoadHeader) and
  `engine/CDataInputStream.h` (inline ReadUWORD / ReadUBYTE / ReadSLONG / ReadFloat), `C3DBoundingBox::SetMinMax` (existing opt-in).
  First form matched; no inline device, no per-row flag.
- `tests/00bf7400_test.cpp`: new test (includes the row; the stream is a zeroed CDataInputStream with its source fields set;
  ReadWithSrcChunkOverflow is a recorder).
- No header, table, catalog, descriptive-name or T3 change. EXPECTED_MOVES is header-only.

## Notes
- reloc_bindings also maps the pointer spelling ?LoadHeader@CLandscapeBackgroundTreeNode@@QAEXPAVCDataInputStream@@@Z to 00bf7400
  (witness 00bf7b90, a misnamed row: retail 0x00BF7B90 is ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z,
  Ego_r 00a3f490 / FableWin 02de6c20). It is fixed in the follow-up respell run r4 (with 0x00BF6530 / 0x00BF65B0 / 0x00BF8030), not here.
- Debt: `candidates/background_tree_node_compiled.h` loses this row as an includer; it stays in use by 0x00BF6720 UpdateTesselation (row + test).

## Landing order
Independent of r1 and r2 (no shared file). Land before r4.
