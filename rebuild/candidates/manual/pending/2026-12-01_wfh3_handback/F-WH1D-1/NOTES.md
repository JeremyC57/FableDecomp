# WH3A notes (wfh3, item F-WH1D-1; 2026-12-01)

HEAD at start 3cbf82b96b. No landing marker was seen at any base, orig/ copy, lock or compile. orig/, the HEAD test and the header base
were cmp-equal to the repo (UNITS/wh3a_fwh1d_1/evidence/stale_cmp.txt).

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh3a_fwh1d_1 | F-WH1D-1 | 0x00B33010 (closes 0x00B32AD0 and T3 nf297 412) | ready to land (RWH3A-1 asks for confirmation only) | engine/CEnginePrimitiveRenderer.h: new add-only `_RENDER` (Render override, RenderNonsortedPrimitives, PostRenderLayer; declarations only) |

**The port.** R520-2's header port, as RWH2F-1 ruled. The row-local CEnginePrimitiveRenderer and CEngineRendererBase are deleted. The
row uses engine/CEnginePrimitiveRenderer.h with these opt-ins:
- `FABLE_RETAIL_CENGINEPRIMITIVERENDERER`;
- `_MEMBERS`;
- `_PRERENDERLAYER` (NF68);
- the new `_RENDER`;
- CEnginePrimitiveRendererSharedData `_RENDERSETTINGS`.

**Probes.** One probe, and it passed. The new object differs from HEAD's only in the UND
`?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXJ@Z` -> `...QAEXW4EEngineRenderLayer@@@Z`. Strict vland goes from HEADER_POLICY to PASS.

**Tools** (tools/):
- WH2F's copies, repointed to this folder.
- job_p1x.sh (probe payload + vland).
- job_u1x.sh (grade_src, includer objeq, definer link, name_gate).
- job_lay.sh (laymove).
- job_trkw.sh + trkdry.sh: the sandbox naming_status copy's git() never runs git.

The first grade_src pass inside job_u1x.sh returned NOLOCK, because the copied job_gsrc.sh still had W501_OWNER=WH2F. It was fixed to
WH3A and re-run. The copied job_p* / job_final / job_fix5010 / job_trk31* / mkroot.sh scripts were never run. land_check.py was not run.

**Not hand-back:** work/ and rv/ (scratch: objects, payloads with oracle).
