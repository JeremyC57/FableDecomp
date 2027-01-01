// C3DPrimitive2::InitialiseFromMeshFileData(const C3DMeshFilePrimitiveChunk& chunk, bool b, unsigned long reps, unsigned long initFlags, CScopedMemoryHandle& memoryHandle) -- build the primitive from its mesh-file chunk: vertices (vertex-buffer data or normalised vertex list), triangle lists, static / animated block arrays in pooled memory with per-block material indices, groups, UV tangents, animated blocks, bounding sphere, texture stretch, cloth primitives and mirrored-texture highlights
// Retail: 0x00A91640, 4344 bytes (ret 0x14). Grade: RELOCATION_MATCH /d2inlT106
// Flags: /d2inlT106
// Inline-budget: /d2inlT106 (smallest N that matches; measured window /d2inlT106..110 on this source: T105 and below change the expand/call set (4170 bytes at T102..105, 5764 at T101), T111 4296 bytes, no flag 5700) -- inline-decision residue carried from the earlier lanes
// FITTED (grading only): `if (count)` guard round the vertex-list loop (device a, redundant-but-real guard; zero bytes: the loop's own count test absorbs it). It re-keys a c2 record-count tie: without it the material-loop store 0x00A91BF9 comes out [esi+ecx+1Ch] (SIB base/index swapped, the only differing instruction); any code-free extra IL before the loop flips it (measured: a dead self-assignment of TriangleCount anywhere before the loop does the same; dead asserts / unused locals do not). `unsigned long staticBytes` named + unnamed size sum written twice (guard / AllocateResource argument); `if (IsValidSize) {..material loop} else return false;` block end (EVIDENCED by the packer probe: group/cloth function scope); vector<C3DVector>::resize explicit specialization with the landed body as inline __declspec(noinline) (EVIDENCED: frame slot of the default-argument temporary)
// Leaf: ?InitialiseFromMeshFileData@C3DPrimitive2@@QAE_NABVC3DMeshFilePrimitiveChunk@@_NKKAAVCScopedMemoryHandle@@@Z
// Inline-budget: FABLE_RETAIL_C3DVECTOR_VECTOR_RESIZE_OUTOFLINE (engine/C3DVector.h) -- resize(n, x) is called at 0x0075C040, whose 87 bytes hold erase expanded and call __copy 0x0074CA20;
//   the plain vector under /d2inlT106..110 gives 4519 bytes here with resize 98 and erase 106, the header's own switches 4282, 4296 or 4476; none gives 4344 and 87.
// The next five switches are STLport's calls of the /Gr build: with them the copy of vector<C3DVector>::_M_fill_insert equals its home 0x0075BB00.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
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
#define FABLE_RETAIL_C3DVECTOR_VECTOR_RESIZE_OUTOFLINE   // resize(n, x) is a call; its copy equals the home 0x0075C040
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
namespace std {
// C3DVector has a trivial destructor: its range destroy is expanded to nothing in the grow function 0x0066E370.
template<> inline void FABLE_FASTCALL __destroy_aux(C3DVector* first, C3DVector* last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
// Inline-budget: noinline -- 0x0066E370 calls 0x0066DDF0 for the tail copy (0x0066E451); without it the copy is 303 bytes, retail 270
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
C3DVector* FABLE_FASTCALL __uninitialized_copy(C3DVector* first, C3DVector* last, C3DVector* result, const __false_type&)   // 0x0066DDF0
{
    C3DVector* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
}
#include "stlport/fable_vector_c3dvector_grow.h"   // the grow function 0x0066E370

class CScopedMemoryHandle {                                 // Pool +0, Handle +4 (landed 0x00A039F0 models it locally)
public:
    void Initialise(CHandleBasedMemoryPool* pool, long handle);   // 0x00A039F0
    void* GetPointer() const { return Pool->GetPointerFromHandle(Handle); }   // FableWin ?GetPointer@CScopedMemoryHandle@@QBEPAXXZ
    CHandleBasedMemoryPool* Pool;
    long Handle;
};

namespace std {
// C3DVertex2 has a trivial destructor: the range destroy is expanded to nothing in vector<C3DVertex2>::erase 0x00A96A90.
template<> inline void FABLE_FASTCALL __destroy_aux(C3DVertex2* first, C3DVertex2* last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
template<> CIVCountedPointer<N3DPrimitive::CTriangleList>* __fastcall
__copy(CIVCountedPointer<N3DPrimitive::CTriangleList>* first, CIVCountedPointer<N3DPrimitive::CTriangleList>* last,
       CIVCountedPointer<N3DPrimitive::CTriangleList>* result, const random_access_iterator_tag&, int*);   // 0x00A964C0
template<> void vector<C3DVertex2>::_M_fill_insert(C3DVertex2*, size_type, const C3DVertex2&);   // 0x00A97040
}

template<class T> void FABLE_FASTCALL GFExplicitNew(T* objects, unsigned long count);   // 0x00A94150 / 0x00A96270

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
