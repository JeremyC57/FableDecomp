#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEDECAL_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEDECAL_H
// CEngineInternalPrimitiveDecal: names and members of Ego_r.pdb and FableWin.pdb, base classes from the RTTI of Fable.exe; class table 0x012A5AE4, the slots without a number are the base's.
// Needs the switches of engine/CEngineInternalPrimitiveBase.h that make it the class with its virtual functions (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED).
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CRightHandedSet.h"
#include "engine/CEngineRenderEnums.h"

class CEngineInternalPrimitiveDecal : public CEngineInternalPrimitiveBase {
public:
    CEngineInternalPrimitiveDecal() : CEngineInternalPrimitiveBase(0x28, 0x4000) { }            // expanded in 0x00BBA440
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BBA290
    virtual bool GetWorldPosition(C3DVector&);   // slot 15 0x00BBBB40
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);   // slot 18 0x00BBA3E0
    virtual unsigned long GetRenderLayerMask() const;   // slot 28 0x00BBA330
private:
    bool                      LandscapeOnlyDecal;          // +0x48
    long                      DecalIndex;                  // +0x4c
    long                      DecalFrame;                  // +0x50
    C3DVector                 WorldPos;                    // +0x54
    C2DVector                 Size;                        // +0x60
    CRGBColour                Colour;                      // +0x68
    CRightHandedSet           RHSet;                       // +0x6c
    EEnginePrimitiveBlendMode BlendMode;                   // +0x84
    EEnginePrimitiveBlendOp   BlendOp;                     // +0x88
    bool                      Lit;                         // +0x8c
    float                     StencilCubeHeight;           // +0x90
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveDecal) == 0x94);
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVEDECAL_H
