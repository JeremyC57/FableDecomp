// Flags: /O2 /Oy /W3
// Leaf: ??0CEnginePrimitiveWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix3x4@@MKW4EEngineInterpolationSet@@@Z
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#define FABLE_RETAIL_WORLD_PREPARE_PRIMITIVES_PASS32
#include "engine/CEnginePrimitiveWeatherMask.h"


#include <new>
namespace {
// Fidelity: scaffolding, not retail. The original world.obj marks the constructor
// inline. Instantiate its placement construction for the standalone owner.
#pragma inline_depth(0)
template<class Primitive>
void ConstructWeatherMask(void* storage, const C3DBoundingSphere& sphere,
                          const C3DBoundingBox& box, const CMatrix3x4& inverse,
                          float scale, unsigned long flags, EEngineInterpolationSet set)
{
    ::new (storage) Primitive(sphere, box, inverse, scale, flags, set);
}
template void ConstructWeatherMask<CEnginePrimitiveWeatherMask>(
    void*, const C3DBoundingSphere&, const C3DBoundingBox&, const CMatrix3x4&,
    float, unsigned long, EEngineInterpolationSet);
#pragma inline_depth()
}
