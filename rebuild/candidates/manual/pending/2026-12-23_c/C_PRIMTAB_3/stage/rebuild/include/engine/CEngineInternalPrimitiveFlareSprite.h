#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEFLARESPRITE_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEFLARESPRITE_H
// CEngineInternalPrimitiveFlareSprite: names and members of Ego_r.pdb and FableWin.pdb, base classes from the RTTI of Fable.exe; class table 0x012A6BA4, the slots without a number are the base's.
// Needs the switches of engine/CEngineInternalPrimitiveBase.h that make it the class with its virtual functions (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED).
#include "engine/CEngineInternalPrimitiveSprite.h"

class CEngineInternalPrimitiveFlareSprite : public CEngineInternalPrimitiveSprite {
public:
    CEngineInternalPrimitiveFlareSprite() : CEngineInternalPrimitiveSprite(ENGINE_PRIMITIVE_FLARE_SPRITE, 0xc00000) { FlareVisibilityTestHandle = 0xffffffff; FadeIn = 0.0f; }   // expanded in 0x00BCDF50
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BCDFB0
private:
    float                     LightSourceRadius;           // +0x88
    float                     MinLightScale;               // +0x8c
    float                     FadeIn;                      // +0x90
    unsigned long             FlareVisibilityTestHandle;   // +0x94
    unsigned long             FlareVisibilityTestFrame;    // +0x98
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveFlareSprite) == 0x9c);
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVEFLARESPRITE_H
