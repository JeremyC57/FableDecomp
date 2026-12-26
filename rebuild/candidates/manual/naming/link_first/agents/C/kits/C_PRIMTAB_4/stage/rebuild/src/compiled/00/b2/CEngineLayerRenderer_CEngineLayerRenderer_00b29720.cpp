// CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer, ERenderRenderLayerFlags, unsigned long) -- the layer, its flags, the scene filter flags and an empty list of components
// Leaf: ??0CEngineLayerRenderer@@QAE@W4EEngineRenderLayer@@W4ERenderRenderLayerFlags@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B29720, 64 bytes, `ret 0Ch`. Class table 0x012A0F04. Name: FableWin.pdb and Ego_d.pdb. The body stands in the class
//   (engine/CEngineLayerRenderer.h): CEngine::Initialise 0x00B26360 has it expanded (first at 0x00B26A51), and FableWin.pdb has it in that function's Engine.obj,
//   while the written functions of the class are in Engine_Layer_Renderer.obj.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
#include "engine/CEngineLayerRenderer.h"

namespace {
// Fidelity: scaffolding, not retail. One use of the constructor, so that the compiler writes its pick-any copy as in the object of CEngine::Initialise.
CEngineLayerRenderer* MakeOne(EEngineRenderLayer layer, ERenderRenderLayerFlags flags) { return new CEngineLayerRenderer(layer, flags, 0); }   // Fidelity: scaffolding, not retail; makes the compiler write the copy
}
