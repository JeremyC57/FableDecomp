// NParticleEngine::CPSCRenderSprite::CPSCRenderSprite() -- default sprite renderer component: no sprite/trail bank, white colours, the database defaults packed into the bit-field parameters (render size 1, flicker speed 15, trail width 0.5, ...), two empty primitive handles, and the emitter manager's default alignment / blend mode / blend op
// Leaf: ??0CPSCRenderSprite@NParticleEngine@@QAE@XZ
// Flags: /O2 /Oy /W3
// Retail-asm: 0x00AFB841 `fld dword ptr [esp+0Ch]` + 0x00AFB845 `fistp dword ptr [esp+10h]` -- the engine's inline-assembly float-to-long helper (landed FloatToLong, CPSCEmitterGeneric::GetRandomRadius 0x00B102C0), 16 sites (round to two decimals, then pack); VC7.1 `(long)x` calls __ftol2.
// Helper: engine/GFFloatToLongNear.h; no asm in this row. The two static packing functions are the row's own: the shared GFPackFloat would leave a second copy of 0x00AF8D50.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFB7C0, 1038 bytes, plain `ret` (no catalog length: extent from the retail bytes, BOUNDS_FIX.tsv).
// Name: Ego_r.pdb + FableWin.pdb ??0CPSCRenderSprite@NParticleEngine@@QAE@XZ + the manifest row; vtable 0x0129F67C.
// Callees: CPSCBase::CPSCBase() 0x00AF2620 (FableWin.pdb ??0CPSCBase@NParticleEngine@@QAE@XZ), CBaseClass() 0x0099A2D0 (the two
//   CEnginePrimitiveHandle members, vtable 0x0122F598), NParticleEngine::GetParticleEmitterManager() 0x00AEAAF0 (Ego_r.pdb
//   ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ; retail `mov eax,[0x013D2E1C]`, between
//   GetParticleEmitterDatabase 0x00AEAAE0 and GetPSCManager 0x00AEAB00 as in the Ego_r TU order; manifest "GFGetPreMainMemoryUsed"
//   is propagated) -- called five times for its inline const GetDefaultAlignmentMode / GetDefaultBlendMode / GetDefaultBlendOp
//   (FableWin.pdb, return type `const long`), whose results fold to constants.
// Layout: the shared engine/CPSCRenderSprite.h (Ego_r.pdb members, 0x54 bytes; every override of the vftable, which this unit emits).
// Shape: every member, the bit fields included, is in the mem-initialiser list (the handles are built after the packed fields); the blend defaults are
//   assigned in the body. Each packed float is the text of the engine's GFPackFloat(value, bits, min, max, 2) (FableWin.pdb ?GFPackFloat@@YIKMKMMK@Z).
// Constants: 10.0f 0x01237F0C, 1.0f 0x0122DED8, 0.0f 0x0122DEDC, -1.0f 0x0122DEE0, 0.1f 0x0122EE58, 0.5f 0x0122F59C, 255.0f 0x01230014,
//   15.0f 0x0124E640, 0.05f 0x0125A15C, 127.0f 0x0125A160, 1/30 0x012856DC, 2047.0f 0x01288BE4, 1023.0f 0x0129EF90, 4095.0f 0x0129F668,
//   16383.0f 0x0129F66C, 1/99.9 0x0129F670 (read from the binary).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCRENDERSPRITE_ALLOC                    // these three: every override of the vftable 0x0129F67C, which this unit emits
#define FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24
#define FABLE_RETAIL_CPSCRENDERSPRITE_OVERRIDES
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTALIGNMENT
#include "engine/CPSCRenderSprite.h"
#include "engine/CParticleEmitterManager.h"
#include "fable_compiler.h"
#include "engine/GFFloatToLongNear.h"
static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f;
    long i = decimals;
    do
        scale *= 10.0f;
    while (--i);
    float scaled = value * scale;
    return GFFloatToLongNear(scaled) / scale;
}
// the database parameter packing: round to two decimals, map [min, max] onto [0, steps]
static FABLE_FORCEINLINE unsigned long PackParam(float value, float min, float max, float steps)
{
    float normalised = (RoundToDecimals(value, 2) - min) * (1.0f / (max - min));
    return GFFloatToLongNear(normalised * steps);
}

namespace NParticleEngine {

CPSCRenderSprite::CPSCRenderSprite()
    : SpriteBankIndex(0), TrailBankIndex(0),
      StartColour(255, 255, 255, 255), MidColour(255, 255, 255, 255), EndColour(255, 255, 255, 255),
      FadeInEndInteger(0),
      FadeOutBeginInteger(1000), TrailLengthInteger(1000), FlickerMinAlphaInteger(0),
      FlickerMinSizeInteger(0), NoCrossedSprites(2), StartRenderSize(PackParam(1.0f, 0.0f, 20.0f, 2047.0f)),
      AlphaFadeMinimum(PackParam(0.0f, 0.0f, 1.0f, 127.0f)), EndRenderSize(PackParam(1.0f, 0.0f, 20.0f, 2047.0f)),
      FlickerBias(PackParam(0.0f, -1.0f, 1.0f, 255.0f)),
      AnimationTimeSecs(PackParam(1.0f, 0.1f, 100.0f, 16383.0f)), SizeFadeMinimum(PackParam(0.0f, 0.0f, 1.0f, 127.0f)),
      TrailWidth(PackParam(0.5f, 0.0f, 10.0f, 1023.0f)),
      FlickerSpeed(PackParam(15.0f, 0.0f, 30.0f, 4095.0f)), UseStartColour(1), UseMidColour(0), UseEndColour(0),
      AlphaFadeEnable(1), SizeFadeEnable(1), FlickerEnable(0), ForceAnimationTime(0),
      ChildPrimIndex(-1), ChildTrailPrimIndex(-1)
{
    Flags = GetParticleEmitterManager().GetDefaultAlignmentMode();
    BlendMode = GetParticleEmitterManager().GetDefaultBlendMode();
    BlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
    TrailBlendMode = GetParticleEmitterManager().GetDefaultBlendMode();
    TrailBlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
}

} // namespace NParticleEngine
