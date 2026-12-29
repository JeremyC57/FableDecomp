#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEATHERMASK_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEATHERMASK_H
// CEngineInternalPrimitiveWeatherMask: names and members of Ego_r.pdb and FableWin.pdb, base classes from the RTTI of Fable.exe; class table 0x012A570C, the slots without a number are the base's.
// Needs the switches of engine/CEngineInternalPrimitiveBase.h that make it the class with its virtual functions (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED).
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"

class CEngineInternalPrimitiveWeatherMask : public CEngineInternalPrimitiveBase {
public:
    CEngineInternalPrimitiveWeatherMask() : CEngineInternalPrimitiveBase(0x1f, 0x200000) { }          // expanded in 0x00BB6A50
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BB6980
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEWEATHERMASK_FRIEND
    // Opt-in (row 0x00BB6B50): the manager's RenderSubPrimitive reads the members in place; no PDB has a reader for them. No layout change.
    friend class CEnginePrimitiveManagerWeatherMask;
#endif
private:
    C3DBoundingSphere         BSphere;                     // +0x48
    C3DBoundingBox            BBox;                        // +0x58
    CMatrix3x4                InvTransform;                // +0x70
    float                     Scale;                       // +0xa0
    unsigned long             Flags;                       // +0xa4
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CEngineInternalPrimitiveWeatherMask) == 0xa8);
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEATHERMASK_H
