// CRenderStateManager::SetDefaultRenderStates() -- request the engine's default value of every render, texture-stage and sampler state (all eight stages reset, stage 0 modulating texture by diffuse), each through the bookmarked SetRenderState queue
// Leaf: ?SetDefaultRenderStates@CRenderStateManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A059E0, 7958 bytes, thiscall `ret`, frame 0x18, no calls (78 inline SetRenderState expansions).
// Setters the header only declares are defined here FABLE_FORCEINLINE, as the landed sibling 0x00BA1B00 DisplayMirroredTextures does for
//   SetTextureFactor (retail inlines them in every TU; this TU contributed the unreferenced COMDAT copies 0x00A08D10..0x00A09D10).
// FITTED (chosen by grading; code-identical alternatives, the c2 record-id tie of lessons wfB4 on the bookmark test / or operand order):
//   (1) the first texture-factor write calls the private SetRenderState directly instead of SetTextureFactor: the SetTextureFactor
//       inline parameter record pushes block 14's key out of the first free id run (retail 0x00A05F72 loads CurrentBookmarkMask first);
//   (2) SetPointSizeMin / SetPointSizeMax read the float's bits into a named local: two records at expansion time that move the
//       SetStencilFunc expansion (retail 0x00A0764A loads the state's mask first) past the second free id run. FableWin.pdb's debug
//       copies of these two (98i/358b) also carry a float ASSERT each (dead in release, no effect on the ids: measured).
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00A07900, whose file holds the body; this row adds no code. Both PDBs put the two in lib_render_state_manager.obj.
#include "../src/compiled/00/a0/CRenderStateManager_Init_00a07900.cpp"
