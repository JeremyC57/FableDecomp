// NParticleEngine::CPSCDecalRenderer::GetComponentCost(CParticleSystemCost& component_cost, const CParticleSystem& system, const float max_particle_count, const float max_decal_count) -- vtable slot 20: with a decal bank set, the larger of the two unpacked render sizes (scaled by the system) gives the pixel count; each decal costs two polygons
// Leaf: ?GetComponentCost@CPSCDecalRenderer@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1BC80, 280 bytes, `ret 10h`; vtable 0x012A09BC slot 20.
// Retail-asm: 0x00B1BCD7 + 0x00B1BCDB, 0x00B1BD35 + 0x00B1BD39 `fld` / `fistp dword ptr [esp]` -- GFFloatToLongNear inside the two
//   GFUnpackFloat expansions (shared engine/GFPackFloat.h, engine/GFFloatToLongNear.h); this row carries no asm of its own.
// Shape: FableWin.pdb /Od 0x02F55DA0 and Ego_d.pdb's locals (start_render_size, end_render_size, render_size, poly_count, poly_cost,
//   pixel_count): DecalBankIndex test, two GFUnpackFloat(size, 11, 0, 20, 2), std::max, ScaleParticleDimensions(float&) 0x00AF8F80.
//   poly_count = max_decal_count * 2.0 (FableWin 0x02F55E2E `fmul qword`), poly_cost = 1.0f, RenderCost += poly_count * poly_cost
//   + pixel_count (the `* 1.0f` folds; retail 0x00B1BD88 `fadd [eax+0Ch] ; fadd st(1)`); FableWin and retail add no PixelCount here.
//   The form without poly_cost (as the landed sibling 0x00B05C60) also grades RELOCATION_MATCH; this one is FableWin's text.
// Header opt-ins (existing): FABLE_RETAIL_CPSCDECALRENDERER_CTOR + _ALLOC (the GetComponentCost declaration),
//   FABLE_RETAIL_CPARTICLESYSTEM_SCALE + _SCALEPARTICLEDIMENSIONS_FLOAT_INLINE (VC7.1 still calls 0x00AF8F80; seeing the body gives
//   retail's 0x10-byte frame -- declaration only is DIFFER 285v280, render_size in its own frame word).
// Grade: RELOCATION_MATCH (b1208 run 19)
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPSCDECALRENDERER_CTOR
#define FABLE_RETAIL_CPSCDECALRENDERER_ALLOC
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPSCDecalRenderer.h"
#include "engine/CParticleSystem.h"
#include "engine/GFPackFloat.h"

namespace NParticleEngine {

class CParticleSystemCost { public:
    float PolyCount;                        // +0x00
    float PixelCount;                       // +0x04
    float LightCount;                       // +0x08
    float RenderCost;                       // +0x0c
    float SetupCost;                        // +0x10
    float LightCost;                        // +0x14
};

void CPSCDecalRenderer::GetComponentCost(CParticleSystemCost& component_cost, const CParticleSystem& system, const float max_particle_count, const float max_decal_count)
{
    if (DecalBankIndex == 0)
        return;
    float start_render_size = GFUnpackFloat(StartRenderSize, 11, 0.0f, 20.0f, 2);
    float end_render_size = GFUnpackFloat(EndRenderSize, 11, 0.0f, 20.0f, 2);
    float render_size = std::max(start_render_size, end_render_size);
    system.ScaleParticleDimensions(render_size);
    float poly_count = max_decal_count * 2.0;
    float poly_cost = 1.0f;
    float pixel_count = render_size * render_size * max_decal_count;
    component_cost.PolyCount += poly_count;
    component_cost.RenderCost += poly_count * poly_cost + pixel_count;
}

} // namespace NParticleEngine