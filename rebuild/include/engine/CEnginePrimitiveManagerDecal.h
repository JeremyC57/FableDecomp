#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERDECAL_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERDECAL_H
// CEnginePrimitiveManagerDecal : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0x124 bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A5B6C. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
class CEnginePrimitiveManagerDecal : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveManagerDecal(CArray<CEngineScene*>& scenes);   // 0x00BBA480
    virtual ~CEnginePrimitiveManagerDecal();
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BBA440
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BBAC20
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass);   // slot 5, 0x00BBBB00
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BBA340
protected:
    void RenderLandscapeDecal(class CEngineInternalPrimitiveDecal& decal);   // 0x00BBAC60
    void RenderMeshDecal(class CEngineInternalPrimitiveDecal& decal);
private:
    unsigned char Unmodeled_0xc[0x124 - 0xc];                          // Ego_r.pdb: MeshDecalVertexBuffer +0x0c ... LandscapeDecalIndexBuffer +0x110
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveManagerDecal) == 0x124);
#endif
