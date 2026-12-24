#ifndef FABLE_ENGINE_CSHADERPOINTLIGHT_H
#define FABLE_ENGINE_CSHADERPOINTLIGHT_H
#include <stddef.h>
#include "engine/CShaderLight.h"
#include "engine/C3DVector.h"
#include "engine/CRGBFloatColour.h"
// Ego_r.pdb and FableWin.pdb records: bases, members, access and signatures. Class table 0x012A2114: slot 0 the deleting destructor, slot 1 below.
class CShaderLightAttenuation {   // 16 bytes
public:
    float Attenuation0;                         // +0x00
    float Attenuation1;                         // +0x04
    float Attenuation2;                         // +0x08
    float AttenuationBase;                      // +0x0C
};
class CShaderPointLight : public CShaderLight {   // 64 bytes; the destructor is implicit in both PDBs
public:
    CShaderPointLight(const C3DVector& position, const CRGBFloatColour& colour, float intensity, const CShaderLightAttenuation& attenuation);   // 0x00B49320
    virtual void ConvertToGenericLight(CShaderGenericLight& light) const;                                                                       // 0x00F39D90
    C3DVector Direction;                        // +0x04
    C3DVector Position;                         // +0x10
    CRGBFloatColour Colour;                     // +0x1C
    float Intensity;                            // +0x2C
    CShaderLightAttenuation Attenuation;        // +0x30
};
FABLE_STATIC_ASSERT(sizeof(CShaderPointLight)==0x40);
FABLE_STATIC_ASSERT(offsetof(CShaderPointLight,Colour)==0x1C);
FABLE_STATIC_ASSERT(offsetof(CShaderPointLight,Attenuation)==0x30);
#endif
