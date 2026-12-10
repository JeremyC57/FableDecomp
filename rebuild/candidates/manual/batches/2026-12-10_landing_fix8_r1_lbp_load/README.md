# Landing fix8_r1 (2026-12-10, account A, agent FIX8): 0x00BE7D70 CLandscapeBackgroundPatch::Load, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(1437v2983); full scan 2026-12-09). Full rewrite on the landed
engine/CLandscapeBackgroundPatch.h (fix3_r1): RELOCATION_MATCH PASS non-strict and strict; test PASS; pk_all 4 EQ, 0 NEQ.
- Self: the PDB `?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z` (bound since fix3_r1).
- Headers (add-only, default-off): engine/CEngineLandscapeMemoryManager.h ALLOCATETEXTURE, engine/CEngineWaterBackgroundSubPatch.h NEW.
- Table: 6 adds (witness 00be7d70): CEngineLandscapeMemoryManager::AllocateTexture 00bda470 (Ego_r + FableWin spelling), CTexture::
  LoadFromDataStreamToPreallocatedSurface 009fb750, CEngineWaterBackgroundSubPatch operator new 00bfd160 / ctor 00bfd420 / Load 00bfd7c0,
  CPatchTesselationEdgeStrip::Load 00bfc600. The row grades PASS with and without them.
- Relabel 0x00BFD160 (manifest: std::_Cons_val) to CEngineWaterBackgroundSubPatch operator new.
- Name-fix debt: respell the landed 0x00BDA470 AllocateTexture (CMovableResource* first parameter, Ego_r + FableWin).
