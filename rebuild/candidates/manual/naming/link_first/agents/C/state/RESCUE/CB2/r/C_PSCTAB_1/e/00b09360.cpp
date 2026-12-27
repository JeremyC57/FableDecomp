// NParticleEngine::CPSCSingleSprite::CPSCSingleSprite() -- construct the single-sprite render component: white start/mid/end colours, unit sizes and animation time, default blend modes, fade/trail settings and empty primitive state
// Leaf: ??0CPSCSingleSprite@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B09360, length 321 bytes (padded to 336); vtable 0x0129FB84.
// Callees: NParticleEngine::CPSCSplineBase::CPSCSplineBase() @ 0x00B21530 (base), CEnginePrimitiveSpriteTrail ctor @ 0x00B09F90
//          of the trail, NParticleEngine::GetParticleEmitterManager() @ 0x00AEAAF0 (returns the instance @ 0x013D2E1C)
//          four times with the result unused.
// Layout: PDB (Ego_r) CPSCSingleSprite (0x148) members sit 4 bytes lower in retail (retail CPSCSplineBase is 0x34, its spline
//   4 bytes smaller): SpriteBankIndex +0x34, Start/Mid/EndColour +0x38/+0x3c/+0x40, AnimationTimeSecs +0x44 ... StayWithEmitter
//   bit +0x94, UsePosition +0x95, LastUpdateFrame +0x98, Lifetimer +0x9c, Offset +0xa0, TrailUpdatePrimitive +0xac (0x80 in
//   retail), PrimIDList +0x12c (12-byte CArray).
// Shape: the init list builds the colours (CRGBColour ctor storing R, G, B, A), the three Use*Colour bools, the zeroed Offset,
//   the trail primitive and the empty CArray; the body then assigns defaults. The blend-mode/alignment defaults are read as
//   header inline const getters through the emitter manager (`GetParticleEmitterManager().GetDefaultX()`), which keeps each Get() call even
//   though the value is a constant; the calls split the body into the store groups retail shows.
// Class (account C, 2026-12-27): engine/CPSCSingleSprite.h and engine/CParticleEmitterManager.h (the four default getters are inline there,
//   as in the sibling constructors 0x00B012E0 and 0x00B1DFD0); the object writes the whole class table 0x0129FB84 (32 slots).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSINGLESPRITE_MEMBERS
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTALIGNMENT
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPSCSingleSprite.h"
#include "engine/CParticleEmitterManager.h"

namespace NParticleEngine {

CPSCSingleSprite::CPSCSingleSprite()
    : StartColour(255, 255, 255, 255),
      MidColour(255, 255, 255, 255),
      EndColour(255, 255, 255, 255),
      UseStartColour(true),
      UseMidColour(false),
      UseEndColour(false),
      Offset(0.0f, 0.0f, 0.0f)
{
    SpriteBankIndex = 0;
    AnimationTimeSecs = 1.0f;
    StartRenderSize = 1.0f;
    EndRenderSize = 1.0f;
    SelfIlluminating = false;
    FaceMe2D = true;
    FaceMe3D = false;
    CrossedSprites = false;
    ForceAnimationTime = false;
    SpriteAlignment = GetParticleEmitterManager().GetDefaultAlignmentMode();
    RotateAroundCentre = false;
    NoCrossedSprites = 2;
    InitialAngle = 0.0f;
    BlendMode = GetParticleEmitterManager().GetDefaultBlendMode();
    BlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
    TrailBlendMode = 4;
    TrailBlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
    TrailWidth = 1.0f;
    FadeInEndInteger = 0;
    AlphaFadeMinimum = 0.0f;
    SizeFadeMinimum = 0.0f;
    TrailBankIndex = 0;
    UseSplinePoints = false;
    EnteringTimelineEnd = false;
    Lifetimer = 0;
    FadeOutBeginInteger = 1000;
    AlphaFadeEnable = true;
    SizeFadeEnable = true;
    MaxTrailLength = 10;
    UsePosition = true;
    StayWithEmitter = false;
}

} // namespace NParticleEngine