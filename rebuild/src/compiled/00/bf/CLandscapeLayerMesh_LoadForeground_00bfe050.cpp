// Row 0x00BFE050 CLandscapeLayerMesh::LoadForeground (retail leaf ?LoadForeground@CLandscapeLayerMesh@@QAE_NAAVCDataInputStream@@AAVCEngineTexturePalette@@@Z;
// Ego_r.pdb 0x00A49EA0 and FableWin.pdb 0x02DDD820).
// Leaf: ?LoadForeground@CLandscapeLayerMesh@@QAE_NAAVCDataInputStream@@AAVCEngineTexturePalette@@@Z
// Inline-budget: shared-header FABLE_FORCEINLINE opt-in only (CEngineResourceManager::GetTerrainProceduralSourceTexture /
// PeekTerrainProceduralSource, as the landed GetTerrainTexture / PeekTerrainBank) -- as plain inline c2 calls them (DIFFER(2135v2218)) where retail
// expands them (0x00BFE72E..0x00BFE79B). No flag, pragma or row-local inline control.
// Body in FableWin statement order (its asserts are compiled out of retail): the layer header (counts, mapping direction, the three
// texture indices through CEngineTexturePalette::GetTextureIndex, the shared-index flag, mip limits, self illumination), the foreground
// vertex buffer from the landscape memory manager (kept in a local, FableWin 0x02DDD8FD; retail spills it at 0x00BFE3F6 and reuses it for
// the index buffer), the vertex loop (SetTargetVertexNormal 0x00BFDEC0 out of line), the three terrain textures, then the index buffer:
// the renderer's shared 16x16 buffer, or a 16-bit strip buffer of PolyCountIncDegenerates + 2 indices read straight from the stream.
// Every CDataInputStream reader is the landed inline (shared header); retail expands them all (0x00BFE058..0x00BFE8E6).
// The vertex loop stands under the for-scope idiom `if (0) ; else for (...)`: FableWin 0x02DDDA0B has `xor edx,edx ; je ; jmp` in front of
// it (the VC6-era `#define for if (0) ; else for` left in the debug build; see row 0x00BF3B60). Here it does not change the bytes.
// Inline accessors from FableWin.pdb (one PDB each; default-off header opt-ins, no layout change):
// CEngineResourceManager::GetTerrainProceduralSourceTexture (FableWin 0x02CDE390, the background texture; bank 0 like GetTerrainTexture),
// CEngineLandscapeRenderer::GetMeshBuilder (0x02CE0210) and CEngineLandscapeMeshBuilder::GetSharedIndexBuffer (0x02CB1FB0; FableWin
// passes 16, 16). CEngineTexturePalette::GetTextureIndex (FableWin 0x02DDDD20: RetailVersion ? index : Palette[index].Index after an
// assert) is inline in retail (0x00BFE1B3) and modelled with the class below.
// CLandscapeLayerMesh has no shared header outside _quarantine/: under ruling RN-FIX1-1 option (a) it is modelled here with the Ego_r
// member names and the retail size 0x4c (as sibling row 0x00BF3B60 models it). CEngineTexturePalette (retail 0x18: the Ego_r 16-byte
// CArray is a 12-byte STLport vector; RetailVersion +0x14, as the landed rows 0x00BF9150 / 0x00BF9290 model it) and
// CTVertexLandscapeForeground (Ego_r CTVertexLandscapeForegroundBase, 0x18; as the landed row 0x00BFDEC0) have no shared header.
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAIN_ACCESSORS_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_MAPPINGBLEND
#define FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_GETSHAREDINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETMESHBUILDER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAINPROCEDURALSOURCE
#include "engine/CDataInputStream.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineResourceManager.h"
#include "engine/NEngineInternal.h"
#include "engine/EVertexType.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EPrimitiveType.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"

class CTVertexLandscapeForeground {
public:
    unsigned short X;
    unsigned short Y;
    float          Z;
    float          NormalX;
    float          NormalY;
    float          NormalZ;
    unsigned char  CliffLookupV;
    unsigned char  CliffLookupU;
    unsigned char  Blend;
    unsigned char  BlendPad;
};

template <class T> struct CTexturePaletteVector {
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T& operator[](unsigned long n) { return _M_start[n]; }
};
class CGraphicDataBank;
class CEngineTexturePalette {
public:
    struct CPaletteEntry {
        unsigned long Index;
        CCharString Name;
    };
    unsigned long GetTextureIndex(long index)
    {
        if (RetailVersion)
            return index;
        return Palette[index].Index;
    }
    CGraphicDataBank* Bank;
    CTexturePaletteVector<CPaletteEntry> Palette;
    unsigned long DefaultIndex;
    bool RetailVersion;
};

class CEngineLandscapeMap;
class CLandscapeLayerMesh : public CMovableResource {
public:
    bool LoadForeground(CDataInputStream& data, CEngineTexturePalette& texture_palette);
private:
    void SetTargetVertexNormal(CTVertexLandscapeForeground& vertex, unsigned long packed_normal);
public:
    long ForegroundTextureIndex;
    long BackgroundTextureIndex;
    long BumpMapTextureIndex;
    float SelfIllumination;
    const CGraphicInfoFrame* ForegroundTexture;
    const CGraphicInfoFrame* BackgroundTexture;
    const CGraphicInfoFrame* BumpMap;
    long MinTextureMipMap;
    long MinBumpMapMipMap;
    LANDSCAPE_TEXTURE_MAPPING_DIRECTION MappingDirection;
    long ForegroundTextureMipmapLevel;
    long ForegroundBumpmapTextureMipmapLevel;
    CIndexBuffer* IndexBuffer;
    CVertexBufferWin32* ForegroundVertexBuffer;
    CLandscapeLayerMesh* Next;
    CEngineLandscapeMap* Map;
    unsigned short VertexCount;
    unsigned short PolyCountIncDegenerates;
    bool UsesSharedIndexBuffer;
};
FABLE_STATIC_ASSERT(sizeof(CLandscapeLayerMesh) == 0x4c);

bool CLandscapeLayerMesh::LoadForeground(CDataInputStream& data, CEngineTexturePalette& texture_palette)
{
    VertexCount = data.ReadUWORD();
    PolyCountIncDegenerates = data.ReadUWORD();
    MappingDirection = (LANDSCAPE_TEXTURE_MAPPING_DIRECTION)data.ReadUBYTE();
    ForegroundTextureIndex = texture_palette.GetTextureIndex(data.ReadULONG());
    BackgroundTextureIndex = texture_palette.GetTextureIndex(data.ReadULONG());
    BumpMapTextureIndex = texture_palette.GetTextureIndex(data.ReadULONG());
    UsesSharedIndexBuffer = data.ReadUBYTE() != 0;
    MinTextureMipMap = data.ReadSLONG();
    MinBumpMapMipMap = data.ReadSLONG();
    SelfIllumination = data.ReadFloat();
    CEngineLandscapeMemoryManager* memory_manager = NEngineInternal::GPLandscapeRenderer->GetMemoryManager();
    ForegroundVertexBuffer = memory_manager->AllocateVertexBuffer(this, VERTEX_NULL, VertexCount, sizeof(CTVertexLandscapeForeground),
                                                                  NEngineInternal::GPResourceManager->GetVertexBufferUsage());
    if (!ForegroundVertexBuffer)
        return false;
    CTVertexLandscapeForeground* vertices = (CTVertexLandscapeForeground*)ForegroundVertexBuffer->Lock(0, 0, 0);
    if (0) ; else for (long n = 0; n < VertexCount; n++) {
        vertices[n].X = data.ReadUWORD();
        vertices[n].Y = data.ReadUWORD();
        vertices[n].Z = data.ReadFloat();
        SetTargetVertexNormal(vertices[n], data.ReadULONG());
        vertices[n].Blend = data.ReadUBYTE();
        vertices[n].CliffLookupU = data.ReadUBYTE();
        vertices[n].CliffLookupV = data.ReadUBYTE();
    }
    ForegroundVertexBuffer->Unlock();
    ForegroundTexture = ForegroundTextureIndex ? NEngineInternal::GPResourceManager->GetTerrainTexture(ForegroundTextureIndex) : 0;
    BackgroundTexture = BackgroundTextureIndex ? NEngineInternal::GPResourceManager->GetTerrainProceduralSourceTexture(BackgroundTextureIndex) : 0;
    BumpMap = BumpMapTextureIndex ? NEngineInternal::GPResourceManager->GetTerrainTexture(BumpMapTextureIndex) : 0;
    if (UsesSharedIndexBuffer) {
        IndexBuffer = NEngineInternal::GPLandscapeRenderer->GetMeshBuilder().GetSharedIndexBuffer(16, 16);
    } else {
        long no_indices = PolyCountIncDegenerates + 2;
        IndexBuffer = memory_manager->AllocateIndexBuffer(this, no_indices * 2, NEngineInternal::GPResourceManager->GetIndexBufferUsage(),
                                                          IB_FORMAT_16, PT_TRIANGLE_STRIP);
        if (!IndexBuffer)
            return false;
        unsigned char* indices = IndexBuffer->Lock(0, 0, 0);
        data.Read(indices, no_indices * 2);
        IndexBuffer->Unlock();
    }
    return true;
}
