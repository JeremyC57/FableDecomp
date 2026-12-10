# r1_patch_loadtextures (agent FIX4)

One row: 0x00BF4130 CEngineLandscapePatch::LoadTextures, leaf `?LoadTextures@CEngineLandscapePatch@@AAE_NM@Z`.
- The member is private in both PDB name sets: Ego_r 0x00A384B0 and FableWin 0x02DF95A0.
- HEAD emitted the public `QAE` spelling.

## Grades
- HEAD: DIFFER(180v234) non-strict, LEAF_MISMATCH strict. The source was a hand-written word walk on `candidates/landscape_patch_compiled.h`.
- New: RELOCATION_MATCH non-strict and strict. The test passes, both under tl.sh and in vland (`LOADTEXTURES_TEST PASS`, the catalogued pattern).
- The grade was first-try under the define set FIX3 left in its draft. That set was then minimised with mindef.sh. C3DVECTOR, C3DBOUNDINGBOX, CMOVABLERESOURCE and the CCountedPointer.h include were kept for the class model.

## Source
- CEngineLandscapePatch has no header outside `_quarantine/`. Under ruling RN-FIX1-1 option (a), it is modelled locally with the Ego_r layout (sizeof 72, static asserts), as landed sibling 0x00BF3A90 (FIX3 r5) does.
- The body follows FableWin statement order:
  - If `!TexturesLoaded`, set it, then clear it for every fast-access id whose `GPResourceManager->GetTerrainTexture(id)` frame is not `IsLoaded()`.
  - Then call `GPLandscapeRenderer->AddFrameForegroundTexturesUsed(ids, count, distance)`.
  - Return TexturesLoaded.
- FableWin's local names are distance_from_camera_squared, n and frame.
- GetTerrainTexture, PeekGraphicInfoFrame and IsLoaded are all inline in retail (0x00BF4160..0x00BF41D6).

## Header changes
HEADERS/ holds two headers; both changes are add-only and default-off:
- `engine/CGraphicInfoFrame.h`: built on FIX2 r3_preload's version, which is not yet in the worktree. Land it after r3_preload.
  - The existing `IsLoaded() const { return IsFrameDataLoaded(); }` was gated on FABLE_RETAIL_CENGINESKYRENDERER_MOON_PASS30. It is now also exposed under the new `FABLE_RETAIL_CGRAPHICINFOFRAME_ISLOADED`.
  - Spelling: FableWin.pdb `?IsLoaded@CGraphicInfoFrame@@QBE_NXZ` 0x02D477A0. This is one PDB name set, used as proven. The name already stood in the header.
- `engine/CEngineLandscapeRenderer.h`: worktree version plus a new opt-in `FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED`.
  - It declares `void AddFrameForegroundTexturesUsed(const unsigned short*, long, float)`, which mangles `QAEXPBGJM@Z`. Ego_r 009a8f30 and FableWin 02c88640 have this spelling, and the landed definer 0x00B67EC0 emits it (self_symbols).
  - Declaration only; no layout change.
- ppid (evidence/PPID.txt): 398 landed sources and tests include either header; all 398 are the same. The positive control, this row, is DIFF. No landed file defines the new macros.

## Tables
- TABLE_CHANGES has one add: `?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z 00b67ec0`, witness 00bf4130. The symbol is not yet in reloc_bindings.
- The grade ran with it applied to a copy of the table.
- There are no catalog, T3, descriptive-name or relabel changes.

## Debt
- `candidates/landscape_patch_compiled.h` has no includer left once FIX3 r5 and this run land. Its only includers were the 00bf3a90 and 00bf4130 rows and tests, so it can be deleted.
- `?DAT_01436ea8@@3PAEA` is no longer emitted by this row (FIX3 DEBT line).

## Landing order
After FIX2 r3_preload, because of the CGraphicInfoFrame.h base. Independent of FIX3 r1..r5.
