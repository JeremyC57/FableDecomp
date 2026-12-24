#ifndef FABLE_ENGINE_CSHADERLIGHT_H
#define FABLE_ENGINE_CSHADERLIGHT_H
#include "engine/CBaseClassNonCopyable.h"
// Both original PDB class records: four bytes, public CBaseClassNonCopyable base.
class CShaderGenericLight;
class CShaderLight:public CBaseClassNonCopyable {
public:
    virtual void ConvertToGenericLight(CShaderGenericLight& light) const=0;
#ifdef FABLE_RETAIL_CSHADERLIGHT_CTOR
    // Retail opt-in (row 0x00B492C0): FableWin.pdb ??0CShaderLight@@QAE@XZ. Declaration only.
    CShaderLight();
#endif
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CShaderLight)==4);
#endif
