// Leaf: ??0CEngineInternalPrimitiveBase@@QAE@JK@Z
// CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long renderLayerMask) -- base primitive constructor: ref count 1, type, all-layer occlusion mask, empty grid position, opaque alpha, enabled, unlinked, AlphaRef from the engine definition
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the four zeroed/-1 words in the initialiser list (OcclusionLayerBitMask's -1 lands before the vtable store) and the bit-field writes spread: Enable=1 first (the byte load), the three clears after InterpolationSet (the merged read-modify-write store lands after the +0x2c store)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8FF00, length 102 bytes (`ret 8`). Globals: GPEngineDef @ 0x01436E20 (DefaultPrimitiveAlphaRef +0x64, its low byte).
// Shape: +4 RefCount = 1 and +8 Type belong to the polymorphic persistent base (inline constructor, vtable store dead); the derived
// vtable 0x012A3D7C (rtti-vtables.tsv: CEngineInternalPrimitiveBase). GridPos (CEngineSceneGridPos) has an inline constructor setting
// Level = -1 only; FadeDistance is left uninitialised; the flag byte +0x34 is `and 0F1h ; or 1` = Enable 1, NonPersistent /
// OverrideFadeDistance / PostRenderEnable 0. The class is that of engine/CEngineInternalPrimitiveBase.h.
// Tried: (a) everything in the initialiser list, (c) everything as body assignments, (d) OcclusionLayerBitMask initialiser + body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CENGINESCENEGRIDPOS_INLINE
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#include "engine/CEngineInternalPrimitiveBase.h"
#define FABLE_RETAIL_CENGINEDEF_CLASS
#include "engine/CEngineDef.h"

namespace NEngineInternal { extern const CEngineDef* GPEngineDef; }   // 0x01436E20

// Fable.exe expands it here; it has no copy of its own (FableWin.pdb ??0CEnginePersistentPrimitiveBase@@QAE@J@Z).
inline CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long type)
    : Type(type)
{
}

CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long renderLayerMask)
    : CEnginePersistentPrimitiveBase(type), EnginePrimitiveFlags(0), AlphaMipBias(0.0f), OcclusionLayerBitMask(0xffffffff), GridCell(0)
{
    RenderLayerMask = renderLayerMask;
    Enable = 1;
    Alpha = 0xff;
    PreloadStat = 0;
    InterpolationSet = (EEngineInterpolationSet)0;
    NonPersistent = 0;
    OverrideFadeDistance = 0;
    PostRenderEnable = 0;
    LastFrameRendered = 0;
    NextPrimitive = 0;
    RefPrimitive = 0;
    NextLayerMask = 0;
    RefLayerMask = 0;
    AlphaRef = static_cast<unsigned char>(NEngineInternal::GPEngineDef->DefaultPrimitiveAlphaRef);
}
