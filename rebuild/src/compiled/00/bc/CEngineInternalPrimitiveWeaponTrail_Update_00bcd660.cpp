// Leaf: ?Update@CEngineInternalPrimitiveWeaponTrail@@UAEXABVCEnginePrimitive@@K@Z
// CEngineInternalPrimitiveWeaponTrail::Update(const CEnginePrimitive&, unsigned long) -- copy the weapon-trail primitive state and rebuild the two vertex tracks and creation-time array
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCD660, slot 5 of the RTTI vtable 0x012A6B24.
// Callees: std::vector<CArray<C3DVector> >::resize 0x00BCDE70, std::vector<C3DVector>::resize 0x0075C040, std::vector<float>::resize 0x00442770,
//   CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults 0x00B8FD40.
// Shape: the /Gr object with STLport's bodies in sight. The temporaries of the resize calls have no destructor call left (0x00BCD6CF..0x00BCD707),
//   because the compiler sees that resize keeps no reference. The helpers it writes beside Update are the functions 0x00BCD850..0x00BCDE70, 0x0066E370,
//   0x0075BB00 and 0x00441020 byte for byte.
// Flags: /O2 /Oy /W3 /Gr
// Pick-any: ??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z (home 0x006F0810, here 19 bytes), a copy that nothing calls; the landed 0x00B122C0 emits the same one.
// Pick-any: ??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z (home 0x0075B8D0, here 19 bytes), a copy that nothing calls; the landed 0x00B122C0 emits the same one.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "engine/CEngineInternalPrimitiveWeaponTrail.h"

namespace std {
template<> void vector<float>::resize(size_type n, const float& x);   // 0x00442770
template<> void FABLE_FASTCALL fill(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>& x);   // 0x00BCD8F0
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
