// CEngineWaterRenderer::SetupForegroundShaderConstantsAndFog() -- set up the water foreground shader state: user constant 0 = swell (when enabled), 1 = soft-edge span, the four foreground bone matrices, pixel constant 5 = the clamped fresnel factor; then the inlined CShaderRenderManager::PrepareForRender(0x604)
// Leaf: ?SetupForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B7EEC0, the out-of-line copy of this member; same retail object as 0x00B761D0 (Ego_r object list).
// TU (Option S, owner 0x00B761D0; NF506 item 3, R505-4 / R496-1): the owner row's translation unit already defines this member's PDB
//   spelling (?SetupForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ) as a pick-any out-of-line copy whose bytes equal retail here (pk EQ, NF505 F2); a second strong
//   definition under the same name in this row's own TU would be a link duplicate (LNK4006), so this row is a thin member that
//   includes the owner below with no code of its own. Was the stand-in local model spelling ?SetupForegroundShaderConstantsAndFog@CEngineWaterRenderer@@QAEXXZ.
#include "../src/compiled/00/b7/CEngineWaterRenderer_RenderForeground_00b761d0.cpp"
