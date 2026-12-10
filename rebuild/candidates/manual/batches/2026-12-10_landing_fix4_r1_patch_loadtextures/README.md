# Landing fix4_r1 (2026-12-10, account A, agent FIX4): 0x00BF4130 CEngineLandscapePatch::LoadTextures, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(180v234); full scan 2026-12-09). Ruling RN-FIX1-1 option (a): a local Ego_r
model of the quarantined class in fix3_r5's shape (FableWin 0x02DF95A0 shape, started by FIX3). RELOCATION_MATCH non-strict and strict; new test
(5 cases); purity genuine; pk_all 14 inline NOADDR, no NEQ.
- Self respelled from the public `?LoadTextures@CEngineLandscapePatch@@QAE_NM@Z` (no binding) to the private PDB `...@@AAE_NM@Z` (Ego_r 00a384b0,
  FableWin 02df95a0).
- Headers (add-only, default-off; ppid over a full copy of the include tree, PPID.txt): engine/CGraphicInfoFrame.h (on fix2_r3's version) exposes the
  existing IsLoaded() under FABLE_RETAIL_CGRAPHICINFOFRAME_ISLOADED; engine/CEngineLandscapeRenderer.h FABLE_RETAIL_CENGINELANDSCAPERENDERER_
  ADDFRAMEFOREGROUNDTEXTURESUSED declares AddFrameForegroundTexturesUsed(const unsigned short*, long, float).
- Table: add `?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z` -> 00b67ec0 (witness 00bf4130; the landed 0x00B67EC0 emits it).
- Tracker: 00bf4130 and 00b67ec0 unmeasured -> agree_pdb.
- Debt: candidates/landscape_patch_compiled.h has no includer left after fix3_r5 and this run.
- Coordinator: the CGraphicInfoFrame.h change widens the existing `#ifdef FABLE_RETAIL_CENGINESKYRENDERER_MOON_PASS30` guard of IsLoaded() to
  `#if defined(..MOON_PASS30) || defined(FABLE_RETAIL_CGRAPHICINFOFRAME_ISLOADED)`: that is the one removed line; with neither define set the header
  preprocesses the same (ppid over the full include tree).
