// CEngineInternalPrimitiveWeaponTrail::Update(const CEnginePrimitive&, unsigned long) -- copy the weapon-trail primitive state and rebuild the two vertex tracks and creation-time array
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCD660, slot 5 of the RTTI vtable 0x012A6B24.
// Callees: std::vector<CArray<C3DVector> >::resize 0x00BCDE70, std::vector<C3DVector>::resize 0x0075C040, std::vector<float>::resize 0x00442770,
//   CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults 0x00B8FD40.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CEngineInternalPrimitiveWeaponTrail.h"
namespace std {
template<> void vector<C3DVector, allocator<C3DVector> >::resize(size_type, const C3DVector&);      // 0x0075C040
template<> void vector<float, allocator<float> >::resize(size_type, const float&);                  // 0x00442770
}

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
    TrailElementCreationTime.resize(count);

    unsigned long index = 0;
    for (std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::const_iterator it = source.Trail.begin(); it != source.Trail.end(); ++it, ++index) {
        Trail[0][index] = it->Top;
        Trail[1][index] = it->Bottom;
        TrailElementCreationTime[index] = it->CreationTime;
    }

    SetFadeDistanceWithGamePrimitiveDefaults(source.FadeStart);
}
