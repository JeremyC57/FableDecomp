# wfh2 landing (2026-12-01): header-port workflow, F571-2 / -3 / -5 / -6 and F568-4

Hand-back: `pending/2026-12-01_wfh2_handback/` (all six items; F568-1 held). Run dirs: this one and `2026-12-01_landing_wfh2_{ud,ub,ue,uf}`.
agree_pdb 32,730 -> 32,738 (9 expected moves, exactly).

## Units
- **F571-2 (wh2a_f571_2):** engine/CDriveManager.h `FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY`. 0x00407040 moves onto the header class;
  0x009E4B70's self -> the PDB `?DeleteDirectory@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z` (agree_unverified -> agree_pdb).
  0x009E4BC0 stays split: the landed 0x004A2D70 still emits the QAEJ DeleteFile stand-in (HAND rewitness; follow-up F-WH2A-1).
- **F571-3 (wh2d_f571_3):** stlport/fable_deque.h `FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY`; 0x0040BB30 binds `queue<ETutorialCategory>::pop`
  (0x00410ED0 closes; FableWin.pdb spelling, one PDB set).
- **F571-5 (wh2b_f571_5):** engine/CInventoryDef.h `FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL`; 0x004554AA binds `??1CInventoryDef@@UAE@XZ`
  (0x004554C6 closes). 0x004554AA's own stand-in self is unchanged (debt on both sides).
- **F571-6 (wh2e_f571_6):** engine/CCreatureGenerationFamilyDef.h `FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL`; 0x0045C614 binds the
  PDB operator= (0x0045C64D closes).
- **F568-4 (wh2f_f568_4):** 0x00B33010 moves its params model onto engine/CEngineComponentRenderParams.h (Layer typed EEngineRenderLayer, no
  cast; RWH1D-2 discharged), plus CEngineShadowRenderer.h / CEngineSubPrimitiveRenderer.h / CEngineScene.h opt-ins. 0x00B38890, 0x00B842B0,
  0x00B94060, 0x01436E60 close; 0x00B847B0 narrows (split_unknown -> split_fixable). 0x00B32AD0 stays (F-WH1D-1, RWH2F-1).

## Coordinator checks
- Each unit passed an adversarial verifier that re-graded HEAD v new and sampled includers the porter had not (all object-equal).
- Every EXPECTED `from` status re-checked against the current base (lwh1); `.drectve` equal HEAD v new in all five units.
- Applied by hand before land_all: UA's datum_witnesses `row_sha1` replacement (sha1 of the unit row checked), the retirement of
  HOLDS 00b33010 (RWH1D-2), and attribution fixes (PeekSceneData and queue::pop are FableWin-only, one PDB set).
- land_all: pre x5, lander 2+1+1+1+1 landed / 0 held, multi-target 21 -> 21, hand rewitness 1 + 2 (misses 0), tracker exactly 9 moves,
  pk clean (gained pick-any copies all `leafref n / reach n`, R524-1), witness clean, no derived adds.
- T3: 6 lines closed (`naming/T3_CLOSED_WFH2.tsv`), 11 pulled and restored.
- Rulings RWH2F-1 / -2 and RWH2C-1 / -2 / -3: BRIEF_NF_BATCH, wfh2 section.
