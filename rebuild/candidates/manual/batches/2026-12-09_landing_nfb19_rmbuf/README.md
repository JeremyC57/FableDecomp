# Landing nfb19_rmbuf (2026-12-09): 0x00C44270 takes the GameCODA SDK name CCodaBufferQueue::RemoveBuffer; Advance re-ported

Agent NFB19 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB19.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C44270: `?DequeueItem@CircularQueue@@QAE_NK@Z` (libpk style name) -> `?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z`,
  best-evidence per R-NFB19-1 (basis `one-source:gamecoda-sdk (native fork; ref-count release through 0x00C3C5F0)`).
  Its descriptive line is replaced (style -> one-source). 0x00C3C5F0 keeps its self.
- 0x00C44320 Advance (self unchanged) re-ported to call RemoveBuffer directly; same bytes.
- Header: engine/CCodaBufferQueue.h add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER (ppid: 13 files, differ_raw 0).
- Table: delete `?DequeueItem@CircularQueue@@QAE_NK@Z 00c44270`, add the RemoveBuffer line (witness 0x00C44320).
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK.
- Re-witness control FAILED on one pre-existing stale line, `?Release@CItem@@QAEXXZ 00c3c5f0 00c44270` (F-NFB19-1):
  vendor naming V2 had already respelt that call to `?Release@CReferenceLease@@QAEXXZ`, whose pair is in the table
  (witness 0x00C43EC0), and no source still emits the CItem spelling. The coordinator deleted the stale line; the witness
  stage was then re-run on its own and passed (control 1 of 1; logs/REPORT_post_witness_rerun.md).
