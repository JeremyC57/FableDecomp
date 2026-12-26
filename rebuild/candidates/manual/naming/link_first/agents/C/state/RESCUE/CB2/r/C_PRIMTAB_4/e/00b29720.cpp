// CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer, ERenderRenderLayerFlags, unsigned long) -- the layer, its flags, the scene filter flags and an empty list of components
// Leaf: ??0CEngineLayerRenderer@@QAE@W4EEngineRenderLayer@@W4ERenderRenderLayerFlags@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B29720, 64 bytes, `ret 0Ch`. Class table 0x012A0F04. Name: FableWin.pdb 0x02C99F80 (one PDB). CEngine::Initialise 0x00B26360 has it expanded (0x00B26A51).
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
#define FABLE_RETAIL_CENGINELAYERRENDERER_CTOR_DECL
#include "engine/CEngineLayerRenderer.h"

CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer layer, ERenderRenderLayerFlags flags, unsigned long scene_filter_flags)
    : Layer(layer), Flags(flags), SceneFilterFlags(scene_filter_flags)
{
}
