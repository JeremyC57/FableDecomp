#ifndef FABLE_ENGINE_CSHADERGENERICLIGHT_H
#define FABLE_ENGINE_CSHADERGENERICLIGHT_H
#include "engine/C4DVector.h"
// Original Ego_r TPI0x40b52 and enum0x40b4d; native stride0x38 including owner flags.
class CShaderGenericLight {
public:
    enum EParameterType { PARAMTYPE_COLOUR,PARAMTYPE_DIRECTION,PARAMTYPE_POSITION,PARAMTYPE_ATTENUATION };
    enum { MAXIMUM_SIZE=2 };
    C4DVector Parameters[MAXIMUM_SIZE];
    EParameterType Types[MAXIMUM_SIZE];
    float Attenuation2,AttenuationBase;
    unsigned long Size;
#ifdef FABLE_RETAIL_CSHADERGENERICLIGHT_CTOR
    // B3 opt-in (row 0x0098B420): FableWin.pdb ??0CShaderGenericLight@@QAE@XZ (inline in retail: `Size = 0`, the only store of the
    // default CLightInfo's light part in 0x0098CCC0).
    CShaderGenericLight() : Size(0) { }
#endif
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CShaderGenericLight)==0x34);
#endif
