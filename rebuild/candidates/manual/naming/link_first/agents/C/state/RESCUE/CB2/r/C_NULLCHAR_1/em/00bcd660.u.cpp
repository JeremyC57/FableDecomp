#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CEngineInternalPrimitiveWeaponTrail.h"

void CEngineInternalPrimitiveWeaponTrail::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveWeaponTrail& source = (const CEnginePrimitiveWeaponTrail&)primitive;
    EnginePrimitiveFlags = flags;
    TrailType = source.TrailType;
    GraphicIndex = source.GraphicIndex;
    GraphicFrame = source.GraphicFrame;
    Alpha = source.Alpha;
    SkipPoints = source.SkipPoints;
    CurrentTime = source.CurrentTime;
    FallOffTime = source.FallOffTime;

    unsigned long count = source.Trail.size();
    Trail.resize(2);
    Trail[0].resize(count);
    Trail[1].resize(count);
    if (TrailElementCreationTime.size() < count) TrailElementCreationTime.resize(count);

    unsigned long index = 0;
    for (std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::const_iterator it = source.Trail.begin(); it != source.Trail.end(); ++it, ++index) {
        Trail[0][index] = it->Top;
        Trail[1][index] = it->Bottom;
        TrailElementCreationTime[index] = it->CreationTime;
    }

    SetFadeDistanceWithGamePrimitiveDefaults(source.FadeStart);
}
