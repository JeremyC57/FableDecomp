# WH1D notes (wfh1, item F568-4; 2026-12-01)

HEAD at start 53ae959c97. No landing marker was seen during the run. orig/ and the three header bases were cmp-equal to the repo before the
tracker run.

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh1d_f568_4 | F568-4 | 0x00B33010 (closes 0x00B842B0 / 0x00B38890 / 0x00B94060 and datum 0x01436E60; narrows 0x00B849F0, 0x00B847B0) | ready to land | CEngineShadowRenderer.h _PEEKSCENEDATA_DECL, CEngineSubPrimitiveRenderer.h _GETCOUNT_CLEARTYPE, CEngineScene.h _RENDERSCENE (all add-only, new opt-ins) |

- The item text was partly stale. CEngineScene.h and the ESubPrimitiveType enum (CEngineRenderEnums.h) already exist, so no new header is
  needed and the RHP37-3 census does not apply.
- Found during the port: CEngineShadowRenderer.h `_MEMBERS` pulls in CRenderStateManager.h through CRenderStateCaptureBlock.h, which collides
  with HEAD's row-local `CRenderStateManager`. Resolved by moving the row's capture open / restore onto the header's
  CRenderStateScopedCaptureBlock (the landed 0x00BA6240 form). This is a move onto an existing header, not a new model. It respells
  0x013CB508 to the PDB `CRenderStateCaptureBlock::StateManager`. Bytes are unchanged: first probe RELOCATION_MATCH, leaf raw-equal.
- 0x00B32AD0 is not closed: the self port onto engine/CEnginePrimitiveRenderer.h was not attempted (FOLLOWUPS F-WH1D-1).
- tools/: WH1C's (F568-10) copies with paths moved here, plus job_g2.sh (final vland + grade_src), job_eq.sh (equiv), job_u1.sh (sample /
  link / name_gate, EXPECT first) and job_trk.sh. The job_p* / job_trk3* scripts that read .git were never run.
- Not hand-back: work/ and rv/ (scratch: objects, payloads with oracle, tracker sandboxes).
