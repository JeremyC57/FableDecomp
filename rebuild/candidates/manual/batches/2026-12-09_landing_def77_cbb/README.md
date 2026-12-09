# Landing def77_cbb (2026-12-09, account A, agent DEF77): 0x00B86A10 re-identified

One row. 0x00B86A10 carried a propagated label (`CAIStateGroup_BuyFromSeller::BoughtSomething`) on an engine address. It is
`CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer` (private; Ego_r.pdb 0x00A2D560 + FableWin.pdb 0x02DBA910, evidence/IDENTITY.txt:
the PDB public at the matching body in both images, caller-order pairing of the seven CopyBackBufferToTexture callers, +0xC =
BackBufferCopyTexture). Ruling RN76-1 done as one run: identity and both binders.
- Self, catalog label and class respelled (relabel.tsv, SELF_SYMBOLS). The source file keeps its old file name.
- Binders: `g_buyHost_b86a10` -> `NEngineInternal::GPDisplayManager` (0x01436E1C); `FableBuyHelper_b86a10` ->
  `CDisplayManager::CopyBackBufferToTexture` (0x009BF5E0). Two made-up table lines deleted.
- Header: engine/CEngineScreenEffectDisplacementRenderer.h, one add-only default-off opt-in (private declaration, no layout change); PPID.txt.
- Test re-ported; its pass pattern text stays BOUGHT_OK (the run form has no PassPattern column).
- Tracker: 00b86a10 standin -> agree_pdb; 01436e1c split_fixable -> agree_pdb. Queue line 8889 closes.
- Bytes unchanged: RELOCATION_MATCH + PASS at head, new and after; copy-compare shows two symbol substitutions only.
