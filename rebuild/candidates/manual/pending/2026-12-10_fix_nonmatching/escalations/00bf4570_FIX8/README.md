# ESCALATE_00bf4570: CEngineLandscapePatch::RenderForeground (not landable)
This is a full rewrite of 0x00BF4570 in FableWin statement order. It is the closest form, **not a match**: DIFFER(4896v4880) vs head
DIFFER(316v4431). See ESCALATE.md for the remaining hunks. The run carries what a later landing needs:
- `rows/00bf4570.cpp`: the closest form. It uses the RN-FIX8-1 guarded `__assume(0)` default (coordinator ruling, 2026-12-10;
  retail 0x00BF4F15 has no range check). Two FABLE_FORCEINLINE row-local expansions follow the landed precedents:
  CalcShortestDistanceToPointSquared (0x00BF4220 / 0x00B9A4A0; retail_asm through the shared GF_SSE_BOX_DISTANCE_SQUARED) and
  CRenderManagerCore::FlushRender (0x00BA5260).
- `orig/00bf4570.cpp`: the landed head source.
- `HEADERS/engine/`: three headers with new default-off opt-ins:
  - CEngineLandscapeRenderer.h `FABLE_RETAIL_CENGINELANDSCAPERENDERER_FOREGROUND_SHADERS`: the FableWin inline shader and blend-table
    accessors, plus the 5 out-of-line Get*VertexShader declarations.
  - CEngineLightingManager.h `_PEEKPRIMITIVECOLOURS` and `_SETUPSHADERSPOTLIGHT_NOARGS`.
  - CShaderRenderManager.h `FABLE_RETAIL_CSHADERRENDERMANAGER_GETMAXIMUMLIGHTS` (inline `return 6`; FableWin one-PDB).
- `TABLE_CHANGES.tsv`: 11 binding adds and 2 checks (00bf44a0 / 00b46c80 bindings carry other names).
- `REBOUNDS.tsv`: 4431 -> 4880.
- `evidence/`: GRADES.log (g1..g7) and HUNKS_best_g6.txt (mnemonics only, no bytes).

Not attempted: a behaviour test. The row is not landable, so there is no test, no EXPECTED_MOVES, and no vland/strict gate.
Names: every callee, accessor and static uses the FableWin.pdb / Ego_r.pdb spelling. The FableWin-only inline accessors are one-PDB
names. The local class CEngineLandscapePatch is modelled from the Ego_r layout (RN-FIX1-1: its header is only under _quarantine).
