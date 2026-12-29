#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERTEXT_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERTEXT_H
// Original complete class, both PDBs:44bytes, shaders at0c/14/1c/24.
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
class CEnginePrimitiveManagerText:public CEnginePrimitiveManager {
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_CTOR
    // Opt-in (row 0x00B33B50): the constructor and the two overrides that make the class complete (names of all three PDBs).
    // Needs FABLE_RETAIL_PROJECT_TEXT_PASS27 for the override of slot 7. Declarations only: no layout change.
    CEnginePrimitiveManagerText(CArray<class CEngineScene*>& scenes);        // 0x00BC6B50
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);    // slot 1
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;                       // slot 2
#endif
#ifdef FABLE_RETAIL_PROJECT_TEXT_PASS27
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&,EEngineRenderLayer,CEngineSubPrimitiveChain&);
#endif
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&,ERenderPassType);
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_RENDER2D_PASS32
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType);
#endif
private:
    CVertexShader VShader,VShaderMask;
    CPixelShader PShader,PShaderMask;
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CEnginePrimitiveManagerText)==44);
#endif
