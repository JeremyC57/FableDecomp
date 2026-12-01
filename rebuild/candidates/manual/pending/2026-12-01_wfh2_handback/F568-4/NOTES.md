# WH2F notes (wfh2, item F568-4; 2026-12-01)

HEAD at start cce341f68e. No landing marker was seen at any base / orig copy / lock / compile. orig/ and the four header bases were
cmp-equal to the repo at the start and at hand-back (UNITS/wh2f_f568_4/evidence/stale_cmp.txt).

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh2f_f568_4 | F568-4 | 0x00B33010 (closes 0x00B842B0 / 0x00B38890 / 0x00B94060 and datum 0x01436E60; narrows 0x00B849F0, 0x00B847B0) | ready to land (one ruling question RWH2F-1 on T3 nf297 412's wording, one confirm RWH2F-2) | CEngineComponentRenderParams.h _RENDERLAYER (new), CEngineShadowRenderer.h _PEEKSCENEDATA_DECL, CEngineSubPrimitiveRenderer.h _GETCOUNT_CLEARTYPE, CEngineScene.h _RENDERSCENE (all add-only, new opt-ins) |

- Step one (RWH1D-2) passed on the first probe: the row-local CEngineComponentRenderParams / CCamera view is on the engine header, RenderLayer
  is EEngineRenderLayer under the new opt-in, and no cast on a params member is left. Then the held wh1d_f568_4 hunks were re-applied onto
  the current headers (patch clean; bases unchanged since 53ae959c97). The CEngineScene.h hunk is included as well: the row needs it.
- Every gate was regenerated at cce341f68e; nothing was copied from the held unit's evidence. The callee differential, the table re-derive
  and the tracker moves are identical to the held unit's; name_gate improves FAIL(8) -> FAIL(6).
- 0x00B32AD0 stays open (kept PreRenderLayer(long) in the kept self model; F-WH1D-1; RWH2F-1).
- Tools (tools/): WH1D's copies repointed to this folder, plus job_p1w.sh (probe payload + vland), job_u1w.sh (grade_src, includer objeq,
  definer link, name_gate), job_trkw.sh + trkdry.sh (patched: the sandbox naming_status.py copy's git() never runs git), trkcmp_w.py.
  The copied job_p* / job_final / job_fix5010 / job_trk31* / mkroot.sh scripts that read .git were never run. land_check.py was run only
  for its screen stage (it stopped at holds, before its stale stage, which calls git).
- Not hand-back: work/ and rv/ (scratch: objects, payloads with oracle).
