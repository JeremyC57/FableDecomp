#ifndef FABLE_ENGINE_CENGINEPRIMITIVECHANGERMANAGER_H
#define FABLE_ENGINE_CENGINEPRIMITIVECHANGERMANAGER_H
// CEnginePrimitiveChangerManager : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0xc bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A65D4. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
class CEnginePrimitiveChangerManager : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveChangerManager(CArray<CEngineScene*>& scenes);   // 0x00BC5570
#ifndef FABLE_RETAIL_CENGINEPRIMITIVECHANGERMANAGER_IMPLICIT_DTOR   // opt-in (row 0x00BC5570): both PDBs flag the destructor as compiler-generated
    virtual ~CEnginePrimitiveChangerManager();
#endif
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BC5B70
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BC5BC0
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BC5970
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase& primitive);   // slot 8, 0x00BC5A20
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase& primitive, const C3DVector& position, unsigned long flags);   // slot 9, 0x00BC5820
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CEnginePrimitiveChangerManager) == 0xc);
#endif
