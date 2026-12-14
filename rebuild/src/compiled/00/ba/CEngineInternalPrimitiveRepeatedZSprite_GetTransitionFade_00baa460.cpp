// CEngineInternalPrimitiveRepeatedZSprite::GetTransitionFade() const -- the z-sprite's fade-in range with its end clamped to the renderer's z-sprite-as-mesh distance window and its start moved by the same amount
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BAA460, 112 bytes, thiscall, `ret 4` (CEngineFadeDistance returned through the
//   hidden pointer).
// Identity: Ego_r.pdb ?GetTransitionFade@CEngineInternalPrimitiveRepeatedZSprite@@QBE?AVCEngineFadeDistance@@XZ; callers
//   are the landed IsInsideFrustum 0x00BAA4E0 (call 0x00BAA53E, which reads the result's start) and 0x00BAB13B. Catalog
//   "engine_get_clamped_z_coordinate" is descriptive.
// Layout: engine/CEngineInternalPrimitiveRepeatedZSprite.h FadeInStart +0x54, FadeInEnd +0x58; the global 0x01436E80 is
//   the renderer's shared data (Ego_r.pdb CEnginePrimitiveRendererSharedData: ZSpriteDrawDistanceFactor +0x8C -- the
//   landed 0x00BAA4E0's scale --, MinimumZSpriteAsMeshDistance +0x90, MaximumZSpriteAsMeshDistance +0x94).
//   CEngineFadeDistance (Ego_r.pdb) {FadeBeginDistance, MaxDrawDistance} needs a user constructor so it is returned
//   through the hidden pointer.
// Shape: a local CEngineFadeDistance built from the two members (begin kept on the x87 stack, end in the frame), the end
//   clamped by an inline by-value Clamp (`value < lo ? lo : (value > hi ? hi : value)`; the high bound copied to the
//   frame), the begin moved by (old end - clamped end), the local copied out (no NRVO).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The members read here are modelled by the local CEnginePrimitiveRendererSharedData view of that object (name debt: the shared
//   engine/CEnginePrimitiveRenderer.h retail branch).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00baa460 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetTransitionFade@CEngineInternalPrimitiveRepeatedZSprite@@QBE?AVCEngineFadeDistance@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REPEATED_SPRITE_TRANSITION_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_ZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"

// Fidelity: scaffolding, not retail
namespace {
typedef CEngineFadeDistance (CEngineInternalPrimitiveRepeatedZSprite::*FadeAccessor)() const;
FadeAccessor FadeAddress = &CEngineInternalPrimitiveRepeatedZSprite::GetTransitionFade;
}
