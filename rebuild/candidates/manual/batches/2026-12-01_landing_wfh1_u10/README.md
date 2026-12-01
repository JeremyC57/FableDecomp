# wfh1 landing (2026-12-01): header-port workflow, F568-10 and F568-6

Hand-back: `pending/2026-12-01_wfh1_handback/` (all four items; F568-1 and F568-4 held). Run dirs: this one and `2026-12-01_landing_wfh1_u6`.
agree_pdb 32,723 -> 32,730 (9 expected moves, exactly).

## Units
- **F568-10 (wh1c_f568_10):** engine/CPatchTesselationEdgeStrip.h `FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD` (Load + the LoadVerts member
  template); 0x00BFC600's self -> the PDB Load, and its four LoadVerts calls bind the PDB template spellings (0x00BFC880 / A20 / BC0 / D60 close;
  nf312's four lines closed). Its four `/alternatename` lines are respelled (NF531-1; the right-hand side is in no PDB set).
- **F568-6 (wh1b_f568_6):** CEngineStaticMapFileBlockManager.h DeleteUnusedBlocks, CLandscapeBackgroundTreeNode.h UpdateBackgroundLOD ctor,
  candidates/landscape_background_lod_compiled.h engine-classes opt-in; 0x00BDC180 rebinds five callees (0x00BE04F0, 0x00BF6E20 close;
  0x00BE06B0 narrows; 0x00BF6F80 / 0x00BF7400 split_unknown -> split_fixable). 0x00BDC000 / 0x00BF62E0 held (RF568-6-1 / -2).

## Coordinator checks
- Each unit passed an adversarial verifier that graded includers the porter had not sampled (all equal HEAD v overlay).
- Every EXPECTED `from` status re-checked against the current base (l570) before `pre`; F568-10's alias right-hand side grepped in all three
  PDB sets (none).
- land_all: pre x2, lander 1 + 1 landed / 0 held, multi-target 21 -> 21, tracker exactly 9 moves, pk clean, witness clean, no derived adds.
- T3: 5 lines closed (`naming/T3_CLOSED_WFH1.tsv`), 4 pulled and restored.
- The hand-back copy leaves out the verifiers' scratch (table copies, object dumps, one retail byte file).
