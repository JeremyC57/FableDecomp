#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERDECAL_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERDECAL_H
// CEnginePrimitiveManagerDecal : CEnginePrimitiveManager (Fable.exe RTTI, ghidra_out/rtti_bases.tsv), 0x124 bytes (the size CEnginePrimitiveRenderer's constructor 0x00B33B50 allocates), vftable
// 0x012A5B6C. Method names: Ego_r.pdb and FableWin.pdb (the destructor: FableWin.pdb only); addresses: rebuild/manifest/rtti-vtables.tsv. Declarations only.
#include "engine/CEnginePrimitiveManager.h"
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#endif
class CEnginePrimitiveManagerDecal : public CEnginePrimitiveManager {
public:
    CEnginePrimitiveManagerDecal(CArray<CEngineScene*>& scenes);   // 0x00BBA480
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS   // implicit in retail: 0x00BBBBC0 stores no class table of its own
    virtual ~CEnginePrimitiveManagerDecal();
#endif
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);   // slot 1, 0x00BBA440
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;   // slot 2, 0x00BBAC20
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass);   // slot 5, 0x00BBBB00
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7, 0x00BBA340
protected:
    void RenderLandscapeDecal(class CEngineInternalPrimitiveDecal& decal);   // 0x00BBAC60
    void RenderMeshDecal(class CEngineInternalPrimitiveDecal& decal);
private:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS
    // Opt-in (rows 0x00BBA480 and 0x00BBBBC0): the members with their types, names and offsets of Ego_r.pdb.
    CVertexBufferWin32 MeshDecalVertexBuffer;                   // +0x0c
    CIndexBuffer       MeshDecalIndexBuffer;                    // +0x40
    unsigned long      PointLightShaderIndex[6];                // +0x54
    CVertexShader      LandscapeDecalVertexShader[3];           // +0x6c
    CVertexShader      MeshDecalVertexShader[3];                // +0x84
    CVertexShader      MeshDecalTwoPassStencilVertexShader;     // +0x9c
    CVertexShader      MeshDecalOnePassStencilVertexShader;     // +0xa4
    CVertexShader      MeshDecalStencilClearVertexShader;       // +0xac
    CPixelShader       LandscapeDecalPixelShader;               // +0xb4
    CPixelShader       MeshDecalPixelShader;                    // +0xbc
    CPixelShader       MeshDecalTwoPassStencilPixelShader;      // +0xc4
    CPixelShader       MeshDecalOnePassStencilPixelShader;      // +0xcc
    CPixelShader       MeshDecalStencilClearPixelShader;        // +0xd4
    CVertexBufferWin32 LandscapeDecalVertexBuffer;              // +0xdc
    CIndexBuffer       LandscapeDecalIndexBuffer;               // +0x110
#else
    unsigned char Unmodeled_0xc[0x124 - 0xc];                          // Ego_r.pdb: MeshDecalVertexBuffer +0x0c ... LandscapeDecalIndexBuffer +0x110
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CEnginePrimitiveManagerDecal) == 0x124);
#endif
