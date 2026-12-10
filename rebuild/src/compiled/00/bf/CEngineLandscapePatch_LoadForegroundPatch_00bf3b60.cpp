// Row 0x00BF3B60 CEngineLandscapePatch::LoadForegroundPatch (retail leaf
// ?LoadForegroundPatch@CEngineLandscapePatch@@AAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z, private; Ego_r.pdb
// 0x00A38580 and FableWin.pdb 0x02DFBCF0).
// Leaf: ?LoadForegroundPatch@CEngineLandscapePatch@@AAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z
// Inline-budget: shared-header FABLE_FORCEINLINE opt-ins only (CMemoryDataInputStream::ReadConstData, CEngineWaterRenderer::LoadPatch) -- c2
// rejects both as plain inline at their sites here (ReadConstData c 63, f .25, score 90; LoadPatch c 223) where retail expands them
// (0x00BF3D00..0x00BF3D45, 0x00BF3FBA..0x00BF40A7). No flag, pragma or row-local inline control.
// Body in FableWin statement order (its asserts are compiled out of retail): the async read of the patch block, the LZO block into a
// CTemporaryBuffer, the layer-mesh list, the fast-access texture ids, then the water patch through the two inline CEngineWaterRenderer
// members FableWin calls there (LoadPatch, DeleteForegroundPatch; header opt-in FABLE_RETAIL_CENGINEWATERRENDERER_FOREGROUNDPATCH_INLINE).
// Retail keeps two FAILED cleanup tails: the by-value async_entry's inline ~CCountedPointer is expanded at the new-null and
// AllocVirtual-null returns (0x00BF3F01) and called out of line (0x009C9FC0) at the LoadForeground-fail and water-null returns
// (0x00BF3F49 / 0x00BF3F51). That is c2's per-site inline score (docs/pipeline/INLINE_DEPTH_REVISIT.md) on two facts of the source:
//  - the layer loop stands under the for-scope idiom `if (0) ; else for (...)` (FableWin 0x02DFC57E `xor eax,eax ; je ; jmp` in front of
//    this loop; FableWin.exe carries that prefix about 4,500 times, e.g. 0x02DF96AB in sibling LoadTextures: the VC6-era
//    `#define for if (0) ; else for` form), which halves the loop's site frequency;
//  - the id loop is a `while` (FableWin 0x02DFC907: no such prefix), which does not carry the loop frequency to the code after it.
// No pragma, flag or inline control in this row. Forced inlines live in the shared headers: the CDataInputStream readers (landed),
// CMemoryDataInputStream::ReadConstData (opt-in FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_READCONSTDATA_FORCEINLINE; retail expands it at
// 0x00BF3D00..0x00BF3D45) and CEngineWaterRenderer::LoadPatch.
// CEngineLandscapePatch, CLandscapeLayerMesh and CEngineLandscapeMap have no shared header outside _quarantine/: under ruling RN-FIX1-1
// option (a) they are modelled here with the Ego_r layouts (ghidra_out/struct_layouts_egor.tsv; sizeof 72 / 0x4c), as siblings
// 0x00BF3A90 / 0x00BF4130 / 0x00BF4220 do (FIX3 r5, FIX4 r1 / r2). CTemporaryBuffer has no shared header (Ego_r.pdb, 0x18 bytes; landed 0x00A98860 / 0x00A98910).
// LS_LOADING_STATUS: Ego_r.pdb / FableWin.pdb LF_ENUM (SUCCESS 1, LOADING 2, FAILED 3).
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_READCONSTDATA_FORCEINLINE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CWATERPATCHMESH
#define FABLE_RETAIL_CWATERPATCHMESH_CREATEFROMSTREAM
#define FABLE_RETAIL_CENGINEWATERRENDERER_FOREGROUNDPATCH_INLINE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "engine/C3DBoundingBox.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/NEngineInternal.h"
#include "engine/CCountedPointer.h"
#include "engine/CWaterPatchMesh.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CBankFileAsyncEntry.h"

extern "C" int lzo1x_decompress_asm_fast(const unsigned char* src, unsigned long src_len,
                                         unsigned char* dst, unsigned long* dst_len, void* wrkmem);   // 0x00C069D0
class CScratchBuffer;
extern CScratchBuffer GScratchBuffer;                // 0x013CB498
extern long StaticMapLoadingPriority;                // 0x0139A728 (Ego_r.pdb / FableWin.pdb ?StaticMapLoadingPriority@@3JA)
class CTemporaryBuffer {                             // 0x18 bytes (Ego_r.pdb)
public:
    CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch);   // 0x00A98860
    virtual ~CTemporaryBuffer();                     // 0x00A98910
    void* GetBuffer() { return Data; }
    void*                   Data;
    CHandleBasedMemoryPool* MemoryPool;
    long                    MemoryHandle;
    CScratchBuffer*         ScratchBuffer;
    long                    AllocateType;
};

enum LS_LOADING_STATUS { LS_LOADING_STATUS_SUCCESS = 1, LS_LOADING_STATUS_LOADING = 2, LS_LOADING_STATUS_FAILED = 3 };

class CEngineTexturePalette;
class CEngineLandscapeMap {
public:
    unsigned char _pad00[0x40];
    unsigned char TexturePalette[0x18];              // +0x40 CEngineTexturePalette
    CEngineTexturePalette& GetTexturePalette() { return *(CEngineTexturePalette*)TexturePalette; }
};
class CLandscapeLayerMesh : public CMovableResource {
public:
    static void* FABLE_FASTCALL operator new(unsigned int size, CMovableResource* owner);   // 0x00BFDCC0
    CLandscapeLayerMesh(const CEngineLandscapeMap* map);                                   // 0x00BFDDD0
    virtual ~CLandscapeLayerMesh();
    virtual void RelocateData(long, void*, void*, long);
    bool LoadForeground(CDataInputStream& stream, CEngineTexturePalette& palette);        // 0x00BFE050
    long PeekForegroundTextureIndex() const { return ForegroundTextureIndex; }
    long PeekBumpMapIndex() const { return BumpMapTextureIndex; }
    CLandscapeLayerMesh* GetNext() { return Next; }
    void SetNext(CLandscapeLayerMesh* next) { Next = next; }
    long ForegroundTextureIndex;
    long BackgroundTextureIndex;
    long BumpMapTextureIndex;
    float SelfIllumination;
    void* ForegroundTexture;
    void* BackgroundTexture;
    void* BumpMap;
    long MinTextureMipMap;
    long MinBumpMapMipMap;
    long MappingDirection;
    long ForegroundTextureMipmapLevel;
    long ForegroundBumpmapTextureMipmapLevel;
    void* IndexBuffer;
    void* ForegroundVertexBuffer;
    CLandscapeLayerMesh* Next;
    CEngineLandscapeMap* Map;
    unsigned short VertexCount;
    unsigned short PolyCountIncDegenerates;
    bool UsesSharedIndexBuffer;
};
FABLE_STATIC_ASSERT(sizeof(CLandscapeLayerMesh) == 0x4c);

namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // Ego_r.pdb / FableWin.pdb ?GPWaterRenderer@NEngineInternal@@3PAVCEngineWaterRenderer@@A

class CEngineLandscapePatch : public CMovableResource {
private:
    LS_LOADING_STATUS LoadForegroundPatch(CCountedPointer<CBankFileAsyncEntry> async_entry);  // 0x00BF3B60
public:
    CEngineLandscapeMap* Map;
    CLandscapeLayerMesh* LayerMeshList;
    unsigned short* FastAccessTextureIDs;
    unsigned short FastAccessTextureIDCount;
    CWaterPatchMesh* WaterPatch;
    long FilePos;
    long FileDataSize;
    C3DBoundingBox BoundingBox;
    unsigned short MapX;
    unsigned short MapY;
    bool TexturesLoaded : 1;
    bool HasForegroundVB : 1;
    bool ForegroundCanDraw : 1;
    bool InForegroundRange : 1;
    bool ForegroundNeeded : 1;
    CCountedPointer<CBankFileAsyncData> LoadingPatch;
};
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch) == 72);

LS_LOADING_STATUS CEngineLandscapePatch::LoadForegroundPatch(CCountedPointer<CBankFileAsyncEntry> async_entry)
{
    if (LayerMeshList)
        return LS_LOADING_STATUS_SUCCESS;
    if (LoadingPatch.IsNull())
        LoadingPatch = async_entry->BeginReadDataAutoAlloc(FilePos, FileDataSize, (EThreadedFilePriority)StaticMapLoadingPriority);
    if (!LoadingPatch->IsFinished())
        return LS_LOADING_STATUS_LOADING;
    CMemoryDataInputStream stream(LoadingPatch->GetData(), FileDataSize);
    long uncompressed_size = stream.ReadSLONG();
    long compressed_size = stream.ReadSLONG();
    CTemporaryBuffer temp_buffer(uncompressed_size + 3,
                                 NEngineInternal::GPLandscapeRenderer->GetMemoryManager()->VirtualMemPool, &GScratchBuffer);
    unsigned long output_size = uncompressed_size + 3;
    lzo1x_decompress_asm_fast(stream.ReadConstData(compressed_size), compressed_size,
                              (unsigned char*)temp_buffer.GetBuffer(), &output_size, 0);
    CMemoryDataInputStream patch_stream(temp_buffer.GetBuffer(), uncompressed_size);
    long no_layers = patch_stream.ReadUWORD();
    FastAccessTextureIDCount = 0;
    CLandscapeLayerMesh* last_layer = 0;
    if (0) ; else for (long n = 0; n < no_layers; n++) {   // for-scope idiom (see the header note)
        CLandscapeLayerMesh* layer = new (this) CLandscapeLayerMesh(Map);
        if (!layer)
            return LS_LOADING_STATUS_FAILED;
        if (!layer->LoadForeground(patch_stream, Map->GetTexturePalette())) {
            delete layer;
            return LS_LOADING_STATUS_FAILED;
        }
        if (layer->PeekForegroundTextureIndex() > 0)
            FastAccessTextureIDCount++;
        if (layer->PeekBumpMapIndex() > 0)
            FastAccessTextureIDCount++;
        if (last_layer)
            last_layer->SetNext(layer);
        else
            LayerMeshList = layer;
        last_layer = layer;
    }
    FastAccessTextureIDs = (unsigned short*)NEngineInternal::GPLandscapeRenderer->GetMemoryManager()->AllocVirtual(
        FastAccessTextureIDCount * sizeof(long), this);
    if (!FastAccessTextureIDs)
        return LS_LOADING_STATUS_FAILED;
    CLandscapeLayerMesh* layer = LayerMeshList;
    long id = 0;
    while (layer) {
        if (layer->PeekForegroundTextureIndex() > 0) {
            FastAccessTextureIDs[id] = (unsigned short)layer->PeekForegroundTextureIndex();
            id++;
        }
        if (layer->PeekBumpMapIndex() > 0) {
            FastAccessTextureIDs[id] = (unsigned short)layer->PeekBumpMapIndex();
            id++;
        }
        layer = layer->GetNext();
    }
    if (patch_stream.ReadEBOOL()) {
        if (WaterPatch)
            NEngineInternal::GPWaterRenderer->DeleteForegroundPatch(&WaterPatch);
        WaterPatch = NEngineInternal::GPWaterRenderer->LoadPatch(this, Map, patch_stream);
        if (!WaterPatch)
            return LS_LOADING_STATUS_FAILED;
    }
    LoadingPatch.Reset(0);
    HasForegroundVB = true;
    return LS_LOADING_STATUS_SUCCESS;
}
