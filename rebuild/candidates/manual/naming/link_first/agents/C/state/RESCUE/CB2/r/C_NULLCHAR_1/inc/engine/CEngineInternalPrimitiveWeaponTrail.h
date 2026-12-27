#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEAPONTRAIL_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEAPONTRAIL_H
// Ego_r.pdb and FableWin.pdb class record of CEngineInternalPrimitiveWeaponTrail, all members public in both. The offsets are retail's: the two arrays
// take 12 bytes each there (16 in Ego_r.pdb). Class table 0x012A6B24. The destructor is compiler-generated in both records, so it is not declared
// (0x00BCDE40, deleting form 0x00BCDE20). FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED and what it needs come from the row.
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
class CEngineInternalPrimitiveWeaponTrail : public CEngineInternalPrimitiveBase {
public:
    CEngineInternalPrimitiveWeaponTrail();
    virtual void Update(const CEnginePrimitive& primitive, unsigned long flags);    // 0x00BCD660
    CEnginePrimitiveWeaponTrail::EWeaponTrailType TrailType;    // +0x48
    unsigned long GraphicIndex;                                 // +0x4C
    unsigned long GraphicFrame;                                 // +0x50
    unsigned char Alpha;                                        // +0x54
    float SkipPoints;                                           // +0x58
    CArray<CArray<C3DVector> > Trail;                           // +0x5C
    CArray<float> TrailElementCreationTime;                     // +0x68
    float CurrentTime;                                          // +0x74
    float FallOffTime;                                          // +0x78
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveWeaponTrail) == 0x7C);
#endif
