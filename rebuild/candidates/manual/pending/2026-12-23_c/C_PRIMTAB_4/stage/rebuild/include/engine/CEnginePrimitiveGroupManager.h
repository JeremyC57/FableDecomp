#ifndef FABLE_ENGINE_CENGINEPRIMITIVEGROUPMANAGER_H
#define FABLE_ENGINE_CENGINEPRIMITIVEGROUPMANAGER_H
// CEnginePrimitiveGroupManager : CEnginePrimitiveManagerOcclusionBase (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0x20 bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A66AC. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
// Needs FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS (the retail branch of the base header).
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
class CEnginePrimitiveGroupManager : public CEnginePrimitiveManagerOcclusionBase {
public:
    CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes);   // 0x00BC61F0
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEGROUPMANAGER_IMPLICIT_DTOR   // opt-in (row 0x00BC61F0): both PDBs flag the destructor as compiler-generated
    virtual ~CEnginePrimitiveGroupManager();
#endif
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BC64F0
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BC6540
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BC6340
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase& primitive);   // slot 8, 0x00BC6210
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase& primitive, const C3DVector& position, unsigned long flags);   // slot 9, 0x00BC6270
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CEnginePrimitiveGroupManager) == 0x20);
#endif
