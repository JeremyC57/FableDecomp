// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CSHADERPOINTLIGHT
#ifndef FABLE_ENGINE_CSHADERPOINTLIGHT_H
#define FABLE_ENGINE_CSHADERPOINTLIGHT_H
#include "rebuild_abi.h"
class CShaderGenericLight;
#include "engine/CShaderLight.h"
class CShaderPointLight : public CShaderLight {
public:
    virtual void ConvertToGenericLight(CShaderGenericLight&) const;                                                          // slot 1 0x00F39D90
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: PDB layout (debug sizes; check container members against retail)
    unsigned char            Direction[0xc];        // +0x04 C3DVector
    unsigned char            Position[0xc];        // +0x10 C3DVector
    unsigned char            Colour[0x10];        // +0x1c CRGBFloatColour
    float                    Intensity;        // +0x2c
    unsigned char            Attenuation[0x10];        // +0x30 CShaderLightAttenuation
};
#endif
#endif
