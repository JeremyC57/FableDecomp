// C3DPrimitive2::InitialiseFromMeshFileData(const C3DMeshFilePrimitiveChunk& chunk, bool b, unsigned long reps, unsigned long initFlags, CScopedMemoryHandle& memoryHandle) -- build the primitive from its mesh-file chunk: vertices (vertex-buffer data or normalised vertex list), triangle lists, static / animated block arrays in pooled memory with per-block material indices, groups, UV tangents, animated blocks, bounding sphere, texture stretch, cloth primitives and mirrored-texture highlights
// Retail: 0x00A91640, 4344 bytes (ret 0x14). Grade: RELOCATION_MATCH /d2inlT106
// Flags: /d2inlT106
// Inline-budget: /d2inlT106 (smallest N that matches; measured window /d2inlT106..110 on this source: T105 and below change the expand/call set (4170 bytes at T102..105, 5764 at T101), T111 4296 bytes, no flag 5700) -- inline-decision residue carried from the earlier lanes
// FITTED (grading only): `if (count)` guard round the vertex-list loop (device a, redundant-but-real guard; zero bytes: the loop's own count test absorbs it). It re-keys a c2 record-count tie: without it the material-loop store 0x00A91BF9 comes out [esi+ecx+1Ch] (SIB base/index swapped, the only differing instruction); any code-free extra IL before the loop flips it (measured: a dead self-assignment of TriangleCount anywhere before the loop does the same; dead asserts / unused locals do not). `unsigned long staticBytes` named + unnamed size sum written twice (guard / AllocateResource argument); `if (IsValidSize) {..material loop} else return false;` block end (EVIDENCED by the packer probe: group/cloth function scope); vector<C3DVector>::resize explicit specialization with the landed body as inline __declspec(noinline) (EVIDENCED: frame slot of the default-argument temporary)
// Leaf: ?InitialiseFromMeshFileData@C3DPrimitive2@@QAE_NABVC3DMeshFilePrimitiveChunk@@_NKKAAVCScopedMemoryHandle@@@Z
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (C3DClothPrimitive 0x00A93A60, C3DGroup2 0x00A982D0): only declared here
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_CDEVICEINDEPENDENT_ADDTRIANGLELIST_PRIVATE   // NF314: N3DPrimitive::CDeviceIndependent::AddTriangleList is private in Ego_r / FableWin (friend C3DPrimitive2)
#define FABLE_RETAIL_C3DPRIMITIVE2_STREAMFLAGS_MEMBER
#define FABLE_RETAIL_C3DPRIMITIVE2_HIERARCHY
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILEXUVTANGENTCHUNK
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGSPHERECHUNK
#define FABLE_RETAIL_C3DMESHFILEXMAPPINGINFOCHUNK
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK
#define FABLE_RETAIL_CMIRROREDTEXTUREHIGHLIGHTSCHUNK
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_ZXY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR
#include "engine/C3DPrimitive2.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileXVertexDataChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"
#include "engine/C3DMeshFileXAnimatedPrimitiveChunk.h"
#include "engine/C3DMeshFileXAnimatedPrimitiveBlockChunk.h"
#include "engine/C3DMeshFileGroupChunk.h"
#include "engine/C3DMeshFileXUVTangentChunk.h"
#include "engine/C3DMeshFileXBoundingSphereChunk.h"
#include "engine/C3DMeshFileXMappingInfoChunk.h"
#include "engine/C3DMeshFileClothChunk.h"
#include "engine/CMirroredTextureHighlightsChunk.h"
#include "engine/C3DGroup2.h"
#include "engine/C3DClothPrimitive.h"           // shared header; the ctor / dtor are its FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR opt-in (landing gn)
#include <string.h>

class CScopedMemoryHandle {                                 // Pool +0, Handle +4 (landed 0x00A039F0 models it locally)
public:
    void Initialise(CHandleBasedMemoryPool* pool, long handle);   // 0x00A039F0
    void* GetPointer() const { return Pool->GetPointerFromHandle(Handle); }   // FableWin ?GetPointer@CScopedMemoryHandle@@QBEPAXXZ
    CHandleBasedMemoryPool* Pool;
    long Handle;
};

namespace std {
template<> C3DVector* __fastcall __copy(C3DVector* first, C3DVector* last, C3DVector* result, const random_access_iterator_tag&, int*);
template<> CIVCountedPointer<N3DPrimitive::CTriangleList>* __fastcall
__copy(CIVCountedPointer<N3DPrimitive::CTriangleList>* first, CIVCountedPointer<N3DPrimitive::CTriangleList>* last,
       CIVCountedPointer<N3DPrimitive::CTriangleList>* result, const random_access_iterator_tag&, int*);   // 0x00A964C0
}

template<class T> void FABLE_FASTCALL GFExplicitNew(T* objects, unsigned long count);   // 0x00A94150 / 0x00A96270

template<> FABLE_FORCEINLINE C3DVector* std::vector<C3DVector>::erase(C3DVector* first, C3DVector* last)
{
    this->_M_finish = __copy(last, this->_M_finish, first, random_access_iterator_tag(), (int*)0);
    return first;
}
template<> inline __declspec(noinline) void std::vector<C3DVector>::resize(std::vector<C3DVector>::size_type n, const C3DVector& x)
{if(n<size())erase(begin()+n,end());else _M_fill_insert(end(),n-size(),x);}   // 0x0075C040 (landed text; out of line)

namespace N3DMeshAllocators { extern CMovableResourceMemoryPool* DataMemoryPool; }   // 0x013D2D6C: Ego_r.pdb / FableWin.pdb / Ego_d ?DataMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A
extern bool GLoadMirroredTextureHighlights;                  // 0x013D2D74 (descriptive)

static inline bool IsValidSize(__int64 size) { return size >= 0 && size <= 0x7fffffff; }

bool C3DPrimitive2::InitialiseFromMeshFileData(const C3DMeshFilePrimitiveChunk& chunk, bool b, unsigned long reps,
                                               unsigned long initFlags, CScopedMemoryHandle& memoryHandle)
{
    FreeData();
    Data.reset(new N3DPrimitive::CDeviceIndependent);
    InitFlags = initFlags;
    RepeatingMeshReps = reps;
    MaterialIndex = chunk.GetMaterialIndex(0);
    bool hasVertexBuffer = false;
    CCountedPointer<const C3DMeshFileXVertexDataChunk> vbd;
    vbd.SetStaticCast(chunk.FindFirstSubChunkOfType(C3DMeshFileXVertexDataChunk::GetStaticChunkType()));
    if (vbd.Get()) {
        VertexCount = vbd->GetVertexCount();
        unsigned long vertexSize = vbd->GetVertexSize();
        InitFlags = vbd->GetInitFlags();
        unsigned long bufferVertexSize = CalculateVertexSize(InitFlags, b, false);
        if (!SetupVertexBuffer((EVertexType)0, bufferVertexSize, VertexCount, InitFlags))
            return false;
        VertexBuffer->CompressionParams = vbd->GetVBCompressionParams();
        const void* src = vbd->PeekVertexData();
        void* dst = VertexBuffer->Lock(0, 0, 0);
        memcpy(dst, src, VertexCount * vertexSize);
        VertexBuffer->Unlock();
        SetVertexBufferStatus(1);
        hasVertexBuffer = true;
    } else {
        CCountedPointer<const C3DMeshFileVerticesChunk> verts = chunk.PeekVertices();
        const C3DVertex2* list = verts->GetList();
        unsigned long count = verts->GetCount();
        Data->Vertices.resize(count);
        if (count)
        for (unsigned long i = 0; i < count; ++i) {
            C3DVertex2 v = list[i];
            if (v.Normal.IsNonZero())
                v.Normal.Normalise();
            Data->SetVertex(i, v);
        }
        VertexCount = count;
    }
    CCountedPointer<const C3DMeshFileTrianglesChunk> tris = chunk.FindFirstTriangles();
    TriangleCount = 0;
    while (tris.Get()) {
        Data->AddTriangleList(*tris);
        tris = chunk.FindNextTriangles(tris);
    }
    AnimatedBlockCount = 0;
    CCountedPointer<const C3DMeshFileXAnimatedPrimitiveChunk> xapr;
    xapr.SetStaticCast(chunk.FindFirstSubChunkOfType(C3DMeshFileXAnimatedPrimitiveChunk::GetStaticChunkType()));
    if (xapr.Get())
        AnimatedBlockCount = xapr->CountSubChunksOfType(C3DMeshFileXAnimatedPrimitiveBlockChunk::GetStaticChunkType());
    StaticBlockCount = Data->GetTriangleListCount();
    unsigned long staticBytes = StaticBlockCount * sizeof(N3DPrimitive::CStaticBlock);
    long handle;
    if (IsValidSize((__int64)(AnimatedBlockCount * sizeof(N3DPrimitive::CAnimatedBlock) + staticBytes))) {
        CMovableResourceMemoryPool* pool = N3DMeshAllocators::DataMemoryPool;
        if (!pool->AllocateResource(&handle, this, (AnimatedBlockCount * sizeof(N3DPrimitive::CAnimatedBlock) + staticBytes), 0))
            return false;
        memoryHandle.Initialise(pool, handle);
        N3DPrimitive::CStaticBlock* blocks = (N3DPrimitive::CStaticBlock*)memoryHandle.GetPointer();
        StaticBlocks = blocks;
        GFExplicitNew(blocks, StaticBlockCount);
        if (AnimatedBlockCount) {
            AnimatedBlocks = (N3DPrimitive::CAnimatedBlock*)(blocks + StaticBlockCount);
            GFExplicitNew(AnimatedBlocks, AnimatedBlockCount);
        }
        for (unsigned long i = 0; i < StaticBlockCount; ++i)
            GetStaticBlock(i)->MaterialIndex = chunk.GetMaterialIndex(i);
    } else
        return false;
    CCountedPointer<const C3DMeshFileGroupChunk> group = chunk.FindFirstGroup();
    while (group.Get()) {
        CCountedPointer<C3DGroup2> newGroup(new C3DGroup2(*group));
        Data->Groups.push_back(newGroup);
        group = chunk.FindNextGroup(group);
    }
    CCountedPointer<const C3DMeshFileXUVTangentChunk> xuvt;
    xuvt.SetStaticCast(chunk.FindFirstSubChunkOfType(C3DMeshFileXUVTangentChunk::GetStaticChunkType()));
    if (xuvt.Get()) {
        unsigned long count = xuvt->GetCount();
        Data->UTangents.resize(count);
        Data->VTangents.resize(count);
        for (unsigned long i = 0; i < count; ++i) {
            C3DVector u = xuvt->GetUTangent(i);
            C3DVector v = xuvt->GetVTangent(i);
            Data->UTangents[i] = u;
            Data->VTangents[i] = v;
        }
    }
    if (xapr.Get()) {
        Data->ClearTriangleLists();
        CCountedPointer<const C3DMeshFileXAnimatedPrimitiveBlockChunk> xapb;
        xapb.SetStaticCast(xapr->FindFirstSubChunkOfType(C3DMeshFileXAnimatedPrimitiveBlockChunk::GetStaticChunkType()));
        unsigned long i = 0;
        while (xapb.Get()) {
            GetAnimatedBlock(i)->InitialiseFromMeshFileData(*xapb, hasVertexBuffer);
            CCountedPointer<const C3DMeshFileTrianglesChunk> blockTris;
            blockTris.SetStaticCast(xapb->FindFirstSubChunkOfType(C3DMeshFileTrianglesChunk::GetStaticChunkType()));
            Data->AddTriangleList(*blockTris);
            xapb.SetStaticCast(xapr->FindNextSubChunkOfType(xapb));
            ++i;
        }
    }
    CCountedPointer<const C3DMeshFileXBoundingSphereChunk> xbds;
    xbds.SetStaticCast(chunk.FindFirstSubChunkOfType(C3DMeshFileXBoundingSphereChunk::GetStaticChunkType()));
    if (xbds.Get()) {
        BoundingSphere.Center = xbds->GetCenter();
        BoundingSphere.Radius = xbds->GetRadius();
    }
    AverageTextureStretch = 0.0f;
    CCountedPointer<const C3DMeshFileXMappingInfoChunk> xmif;
    xmif.SetStaticCast(chunk.FindFirstSubChunkOfType(C3DMeshFileXMappingInfoChunk::GetStaticChunkType()));
    if (xmif.Get())
        AverageTextureStretch = xmif->GetAverageTextureStretch();
    N3DPrimitive::CDeviceIndependent& data = *Data;
    TriangleCount = data.GetTotalTriangleCount();
    IndexCount = data.GetTotalIndexCount();
    ClothPrimitives.reserve(chunk.CountSubChunksOfType(C3DMeshFileClothChunk::GetStaticChunkType()));
    CCountedPointer<const C3DMeshFileClothChunk> cloth = chunk.FindFirstCloth();
    while (cloth.Get()) {
        CCountedPointer<C3DClothPrimitive> newCloth(new C3DClothPrimitive(*cloth.Get()));
        ClothPrimitives.push_back(newCloth);
        cloth = chunk.FindNextCloth(cloth);
    }
    if (GLoadMirroredTextureHighlights) {
        CCountedPointer<CChunkedFileChunk> mteh = chunk.FindFirstSubChunkOfType(CMirroredTextureHighlightsChunk::GetStaticChunkType());
        while (mteh.Get()) {
            CMirroredTextureHighlightsChunk* highlights = static_cast<CMirroredTextureHighlightsChunk*>(mteh.Get());
            unsigned long* list = highlights->GetList();
            AddMirroredTextureVertexIndex(list, highlights->GetCount());
            mteh = chunk.FindNextSubChunkOfType(mteh);
        }
    }
    SetupVertexStreamFlags(InitFlags, b);
    return true;
}