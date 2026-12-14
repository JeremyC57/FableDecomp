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
