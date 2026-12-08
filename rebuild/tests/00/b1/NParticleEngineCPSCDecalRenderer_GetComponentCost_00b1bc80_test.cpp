// Behaviour test for NParticleEngine::CPSCDecalRenderer::GetComponentCost (0x00B1BC80): a copy of the row's logic on stand-alone types.
// Sizes are unpacked through the shared GFUnpackFloat (packed / 2047 * 20, rounded to two decimals through GFFloatToLongNear: retail
// asm under VC7.1, the FABLE_PORTABLE twin elsewhere); the larger size is scaled by the system's largest Scale component when
// ScaleParticles is set; each decal costs two polygons (PolyCount) and RenderCost grows by size^2 * decals + 2 * decals.
#ifndef _MSC_VER
#define FABLE_PORTABLE
#define __fastcall
#endif
#include <stdio.h>
#include <math.h>
#include "engine/GFPackFloat.h"

struct Cost { float PolyCount, PixelCount, LightCount, RenderCost, SetupCost, LightCost; };
struct System {
    bool ScaleParticles; float SX, SY, SZ;
    void ScaleParticleDimensions(float& size) const
    { if (ScaleParticles) size *= ((SX > SY ? SX : SY) > SZ ? (SX > SY ? SX : SY) : SZ); }
};
template<class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
struct Decal {
    long DecalBankIndex; unsigned long StartRenderSize, EndRenderSize;
    void GetComponentCost(Cost& component_cost, const System& system, const float max_particle_count, const float max_decal_count)
    {
        if (DecalBankIndex == 0)
            return;
        float start_render_size = GFUnpackFloat(StartRenderSize, 11, 0.0f, 20.0f, 2);
        float end_render_size = GFUnpackFloat(EndRenderSize, 11, 0.0f, 20.0f, 2);
        float render_size = Max(start_render_size, end_render_size);
        system.ScaleParticleDimensions(render_size);
        float poly_count = max_decal_count * 2.0;
        float poly_cost = 1.0f;
        float pixel_count = render_size * render_size * max_decal_count;
        component_cost.PolyCount += poly_count;
        component_cost.RenderCost += poly_count * poly_cost + pixel_count;
    }
};

static int Near(float a, float b) { return fabs(a - b) < 1e-3f; }

int main()
{
    int fails = 0;
    System sys = { true, 1.0f, 3.0f, 2.0f };
    // packed 1023 -> 9.9951 -> 10.00; packed 205 -> 2.00; max 10, scaled x3 -> 30; 4 decals: 8 polys, 900*4 = 3600 pixels
    Decal d = { 7, 1023, 205 };
    Cost c = { 1.0f, 2.0f, 0.0f, 3.0f, 0.0f, 0.0f };
    d.GetComponentCost(c, sys, 99.0f, 4.0f);
    if (!Near(c.PolyCount, 1.0f + 8.0f) || c.PixelCount != 2.0f || !Near(c.RenderCost, 3.0f + 3608.0f)) ++fails;
    // end larger (205 v 1023), no scaling: size 10, 1 decal: 2 polys, 100 pixels
    System flat = { false, 5.0f, 5.0f, 5.0f };
    Decal e = { 1, 205, 1023 };
    Cost f = { 0, 0, 0, 0, 0, 0 };
    e.GetComponentCost(f, flat, 0.0f, 1.0f);
    if (!Near(f.PolyCount, 2.0f) || !Near(f.RenderCost, 102.0f)) ++fails;
    // no decal bank: nothing added
    Decal g = { 0, 1023, 1023 };
    Cost h = { 0, 0, 0, 0, 0, 0 };
    g.GetComponentCost(h, sys, 1.0f, 5.0f);
    if (h.PolyCount != 0.0f || h.RenderCost != 0.0f) ++fails;
    printf(fails ? "00b1bc80_TEST FAIL\n" : "00b1bc80_TEST PASS\n");
    return fails ? 1 : 0;
}