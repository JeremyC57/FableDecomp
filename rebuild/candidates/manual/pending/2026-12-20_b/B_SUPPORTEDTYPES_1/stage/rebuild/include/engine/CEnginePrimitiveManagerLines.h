#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERLINES_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERLINES_H
// CEnginePrimitiveManagerLines : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0x14 bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A6990. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CVertexShader.h"
class CEnginePrimitiveManagerLines : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveManagerLines(CArray<CEngineScene*>& scenes);   // 0x00BC7E90
    virtual ~CEnginePrimitiveManagerLines();
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BC7E50
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BC97C0
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BC9800
    void RenderLine(const class CEngineInternalPrimitiveLine& line);    // 0x00BC8A60
private:
    CVertexShader VertexShader;                                        // +0x0c
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveManagerLines) == 0x14);
#endif
