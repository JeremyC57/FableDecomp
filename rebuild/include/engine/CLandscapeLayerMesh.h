#ifndef FABLE_ENGINE_CLANDSCAPELAYERMESH_H
#define FABLE_ENGINE_CLANDSCAPELAYERMESH_H
#ifdef FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#include "rebuild_abi.h"
class CIndexBuffer;
class CVertexBufferWin32;
class CGraphicInfoFrame;
enum LANDSCAPE_TEXTURE_MAPPING_DIRECTION { };
class CLandscapeLayerMesh {                                    // Ego_r.pdb layout, retail 0x54
public:
    float PeekSelfIllumination() { return SelfIllumination; }
    const CGraphicInfoFrame* PeekBumpMap() const { return BumpMap; }
    const CGraphicInfoFrame* PeekForegroundTexture() const { return ForegroundTexture; }
    long PeekBumpMapIndex() const { return BumpMapTextureIndex; }
    long PeekForegroundTextureIndex() const { return ForegroundTextureIndex; }
    LANDSCAPE_TEXTURE_MAPPING_DIRECTION PeekMappingDirection() const { return MappingDirection; }
    CVertexBufferWin32* GetForegroundVertexBuffer() const { return ForegroundVertexBuffer; }
    CIndexBuffer* GetIndexBuffer() const { return IndexBuffer; }
    long PeekVertexCount() const { return VertexCount; }
    long PeekPolyCountIncDegenerates() const { return PolyCountIncDegenerates; }
    CLandscapeLayerMesh* GetNext() { return Next; }
    void*                __vftable;                            // +0x00
    long                 ForegroundTextureIndex;               // +0x04
    long                 BackgroundTextureIndex;               // +0x08
    long                 BumpMapTextureIndex;                  // +0x0c
    float                SelfIllumination;                     // +0x10
    CGraphicInfoFrame*   ForegroundTexture;                    // +0x14
    CGraphicInfoFrame*   BackgroundTexture;                    // +0x18
    CGraphicInfoFrame*   BumpMap;                              // +0x1c
    long                 MinTextureMipMap;                     // +0x20
    long                 MinBumpMapMipMap;                     // +0x24
    LANDSCAPE_TEXTURE_MAPPING_DIRECTION MappingDirection;      // +0x28
    long                 ForegroundTextureMipmapLevel;         // +0x2c
    long                 ForegroundBumpmapTextureMipmapLevel;  // +0x30
    CIndexBuffer*        IndexBuffer;                          // +0x34
    CVertexBufferWin32*  ForegroundVertexBuffer;               // +0x38
    CLandscapeLayerMesh* Next;                                 // +0x3c
    class CEngineLandscapeMap* Map;                            // +0x40
    unsigned short       VertexCount;                          // +0x44
    unsigned short       PolyCountIncDegenerates;              // +0x46
    bool                 UsesSharedIndexBuffer;
    CVertexBufferWin32*  ProceduralTextureVertexBuffer;
    struct CVertex*      Vertices;
};
FABLE_STATIC_ASSERT(sizeof(CLandscapeLayerMesh) == 0x54);
#endif
#ifdef FABLE_RETAIL_CLANDSCAPELAYERMESH_MOVABLERESOURCE_ONE
// Opt-in (row 0x00BFDDD0, the constructor): the class as the destructor row 0x00BFDE20 writes it. Ego_r.pdb: base CMovableResource, the same
// members; the table 0x012A835C is stored after the base's. Needs FABLE_RETAIL_CMOVABLERESOURCE
// and the memory manager's and the renderer's switches of that row.
#include "engine/CMovableResource.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMeshBuilder.h"
class CIndexBuffer;
class CVertexBufferWin32;
class CGraphicInfoFrame;
class CEngineLandscapeMap;
class CVertex;
class CLandscapeLayerMesh : public CMovableResource {
public:
    CLandscapeLayerMesh(const CEngineLandscapeMap* map);                                       // 0x00BFDDD0 ??0CLandscapeLayerMesh@@QAE@PBVCEngineLandscapeMap@@@Z
    virtual ~CLandscapeLayerMesh();                                                            // 0x00BFDE20
private:
    virtual void RelocateData(long handle, void* oldData, void* newData, long size);
    virtual bool CanRelocateData(long handle) const;
public:
    static void FABLE_FASTCALL operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
    long ForegroundTextureIndex;                                                               // +0x04
    long BackgroundTextureIndex;                                                               // +0x08
    long BumpMapTextureIndex;                                                                  // +0x0C
    float SelfIllumination;                                                                    // +0x10
    CGraphicInfoFrame* ForegroundTexture;                                                      // +0x14
    CGraphicInfoFrame* BackgroundTexture;                                                      // +0x18
    CGraphicInfoFrame* BumpMap;                                                                // +0x1C
    long MinTextureMipMap;                                                                     // +0x20
    long MinBumpMapMipMap;                                                                     // +0x24
    LANDSCAPE_TEXTURE_MAPPING_DIRECTION MappingDirection;                                      // +0x28
    long ForegroundTextureMipmapLevel;                                                         // +0x2C
    long ForegroundBumpmapTextureMipmapLevel;                                                  // +0x30
    CIndexBuffer* IndexBuffer;                                                                 // +0x34
    CVertexBufferWin32* ForegroundVertexBuffer;                                                // +0x38
    CLandscapeLayerMesh* Next;                                                                 // +0x3C
    const CEngineLandscapeMap* Map;                                                            // +0x40
    unsigned short VertexCount;                                                                // +0x44
    unsigned short PolyCountIncDegenerates;                                                    // +0x46
    bool UsesSharedIndexBuffer;                                                                // +0x48
    CVertexBufferWin32* ProceduralTextureVertexBuffer;                                         // +0x4C
    CVertex* Vertices;                                                                         // +0x50
};
FABLE_STATIC_ASSERT(sizeof(CLandscapeLayerMesh) == 0x54);
#endif
#endif
