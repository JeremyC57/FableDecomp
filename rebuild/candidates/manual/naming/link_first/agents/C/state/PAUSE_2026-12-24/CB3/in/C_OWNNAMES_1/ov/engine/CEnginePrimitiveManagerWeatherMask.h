#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERWEATHERMASK_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERWEATHERMASK_H
// CEnginePrimitiveManagerWeatherMask : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0xc bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A5780. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
class CEnginePrimitiveManagerWeatherMask : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveManagerWeatherMask(CArray<CEngineScene*>& scenes);   // 0x00BB6A30
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERWEATHERMASK_IMPLICIT_DTOR   // opt-in (row 0x00BB6A30): retail's slot 0, 0x00BB6CC0, calls ~CBaseClassNonCopyable 0x0099A300 itself: no class
    virtual ~CEnginePrimitiveManagerWeatherMask();                      // between them has a written destructor (with FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS)
#endif
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BB6A50
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BB6BE0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass);   // slot 5, 0x00BB6B50
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BB6AB0
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CEnginePrimitiveManagerWeatherMask) == 0xc);
#endif
