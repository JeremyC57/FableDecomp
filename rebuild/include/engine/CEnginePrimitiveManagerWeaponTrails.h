#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERWEAPONTRAILS_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERWEAPONTRAILS_H
// CEnginePrimitiveManagerWeaponTrails : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0x30 bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A6AEC. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CVertexShader.h"
#include "engine/CEngineVertexBufferPool.h"
class CEnginePrimitiveManagerWeaponTrails : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveManagerWeaponTrails(CArray<CEngineScene*>& scenes);   // 0x00BCC5F0
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERWEAPONTRAILS_IMPLICIT_DTOR   // retail opt-in: both PDBs flag it as compiler-generated; 0x00BCD7C0 stores no class table of its own
    virtual ~CEnginePrimitiveManagerWeaponTrails();
#endif
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BCD600
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BCC7C0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass);   // slot 5, 0x00BCD490
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BCC700
private:
    void RenderWeaponTrail(const class CEngineInternalPrimitiveWeaponTrail& trail);   // 0x00BCC800
    CVertexShader VertexShader;                                        // +0x0c
    CEngineVertexBufferPool VertexBufferPool;                          // +0x14
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveManagerWeaponTrails) == 0x30);
#endif
