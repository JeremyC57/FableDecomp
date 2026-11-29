// CEngineWaterRenderer::SetupIceForegroundShaderConstantsAndFog() -- set up the ice foreground shader state: user constants 0 (zero), 1 (soft-edge span) and 3 (half the bump-matrix factor when bump mapping is on), the four foreground bone matrices, pixel constant 5 = the clamped fresnel factor; then the inlined CShaderRenderManager::PrepareForRender(0x614)
// Leaf: ?SetupIceForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B7F3B0, the out-of-line copy of this member; same retail object as 0x00B751F0 (Ego_r object list).
// TU (Option S, owner 0x00B751F0; NF506 item 3, R505-4 / R496-1): the owner row's translation unit already defines this member's PDB
//   spelling (?SetupIceForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ) as a pick-any out-of-line copy whose bytes equal retail here (pk EQ, NF505 F2); a second strong
//   definition under the same name in this row's own TU would be a link duplicate (LNK4006), so this row is a thin member that
//   includes the owner below with no code of its own. Was the stand-in local model spelling ?SetupIceForegroundShaderConstantsAndFog@CEngineWaterRenderer@@QAEXXZ.
//   NF509 (R506-1b): lands with / after batch O1, whose owner edit makes the owner's vector<CPreTransposedBoneMatrix>::resize copy
//   (0x00B7EDF0, referenced by this leaf) pk EQ.
#include "../src/compiled/00/b7/CEngineWaterRenderer_RenderIceForeground_00b751f0.cpp"
