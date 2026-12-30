// Leaf: ??0CEnginePrimitiveWeaponTrail@@QAE@_KABV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@KKW4EWeaponTrailType@0@EMMMMW4EEngineInterpolationSet@@@Z
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_STLP_LIST
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
CEnginePrimitiveWeaponTrail::CEnginePrimitiveWeaponTrail(unsigned __int64 handle, const std::list<CWeaponTrailEntry>& trail,
          unsigned long graphicIndex, unsigned long graphicFrame, EWeaponTrailType trailType, unsigned char alpha,
          float skipPoints, float currentTime, float fallOffTime, float fadeStart, EEngineInterpolationSet interpolationSet)
    : CEnginePrimitive(ENGINE_PRIMITIVE_WEAPON_TRAIL, handle, interpolationSet), Trail(trail), GraphicIndex(graphicIndex),
      GraphicFrame(graphicFrame), TrailType(trailType), SkipPoints(skipPoints), FadeStart(fadeStart),
      Alpha(alpha), CurrentTime(currentTime), FallOffTime(fallOffTime) { }
