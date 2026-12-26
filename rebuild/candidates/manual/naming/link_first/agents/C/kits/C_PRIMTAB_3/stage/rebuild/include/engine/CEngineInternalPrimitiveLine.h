#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVELINE_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVELINE_H
// CEngineInternalPrimitiveLine: names and members of Ego_r.pdb and FableWin.pdb, base classes from the RTTI of Fable.exe; class table 0x012A68F4, the slots without a number are the base's.
// Needs the switches of engine/CEngineInternalPrimitiveBase.h that make it the class with its virtual functions (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED).
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CEngineRenderEnums.h"

class CEngineInternalPrimitiveLine : public CEngineInternalPrimitiveBase {
public:
    CEngineInternalPrimitiveLine() : CEngineInternalPrimitiveBase(6, 0x2000000) { }            // expanded in 0x00BC7E50
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BC7F70
    virtual bool GetWorldPosition(C3DVector&);   // slot 15 0x00BC7D40
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);   // slot 18 0x00BC7DB0
private:
    C3DVector                 Start;                       // +0x48
    C3DVector                 End;                         // +0x54
    CRGBColour                Colour;                      // +0x60
    float                     Width;                       // +0x64
    unsigned long             BankIndex;                   // +0x68
    unsigned long             Frame;                       // +0x6c
    EEnginePrimitiveBlendMode BlendMode;                   // +0x70
    EEnginePrimitiveBlendOp   BlendOp;                     // +0x74
    bool                      UseZBuffer;                  // +0x78
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveLine) == 0x7c);
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVELINE_H
