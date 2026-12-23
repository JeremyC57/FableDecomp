// CEngineWaterRenderer::SetupSeaBackgroundShaderConstantsAndFog() -- set up the sea background shader state: user constant 0 = the sea bump-map span; high-end: pixel constant 7 = sea colour with the theme reflection alpha, user constant 3 from the bump factor and a camera-centred world transform; low end: the static light/colour constants (5 / 6); then PrepareForRender
// Leaf: ?SetupSeaBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT128
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00B70230, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B7C510, length 864 bytes (+ int3 padding), plain `ret`, no direct caller (an out-of-line
//   copy of the private inline helper that RenderSeaBackground 0x00B70230 expands).
// Identity (agentNF57 name fix, settles NF46's debt Background vs Midground): FableWin.pdb 0x02D51100
//   ?SetupSeaBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ. This body uses the function statics 0x01437864 (colour),
//   0x01437874 (light_dot) and their guard 0x01437884, and the same call sequence (SetUserVertexShaderConstant, SetWorldTransform,
//   the PrepareForRender updates), as the copy inlined in the landed RenderSeaBackground 0x00B70230, which binds those statics as
//   SetupSeaBackgroundShaderConstantsAndFog's; RenderSeaMidground 0x00B6FA40 inlines the Midground helper with its own statics
//   0x01437840 / 0x01437850 / 0x01437860. The old row spelled it SetupSeaMidgroundShaderConstantsAndFog (public, local model).
//   FABLE_RETAIL_CENGINEWATERRENDERER_SEABACKGROUND_BODIES declares the private member), compiled out of line. The world matrix is
//   built by CMatrix3x4(MATRIX34_INIT_IDENTITY) + SetTranslateOnly; 0x01436E8C is NEngineInternal::GPEngineWorldMap.
#include "../src/compiled/00/b7/CEngineWaterRenderer_RenderSeaBackground_00b70230.cpp"
