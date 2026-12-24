// C3DPrimitive2::InitialiseFromMeshFileData(const C3DMeshFilePrimitiveChunk& chunk, bool b, unsigned long reps, unsigned long initFlags, CScopedMemoryHandle& memoryHandle) -- build the primitive from its mesh-file chunk: vertices (vertex-buffer data or normalised vertex list), triangle lists, static / animated block arrays in pooled memory with per-block material indices, groups, UV tangents, animated blocks, bounding sphere, texture stretch, cloth primitives and mirrored-texture highlights
// Retail: 0x00A91640, 4344 bytes (ret 0x14). Grade: RELOCATION_MATCH /d2inlT106
// Flags: /d2inlT106
// Inline-budget: /d2inlT106 (smallest N that matches; measured window /d2inlT106..110 on this source: T105 and below change the expand/call set (4170 bytes at T102..105, 5764 at T101), T111 4296 bytes, no flag 5700) -- inline-decision residue carried from the earlier lanes
// FITTED (grading only): `if (count)` guard round the vertex-list loop (device a, redundant-but-real guard; zero bytes: the loop's own count test absorbs it). It re-keys a c2 record-count tie: without it the material-loop store 0x00A91BF9 comes out [esi+ecx+1Ch] (SIB base/index swapped, the only differing instruction); any code-free extra IL before the loop flips it (measured: a dead self-assignment of TriangleCount anywhere before the loop does the same; dead asserts / unused locals do not). `unsigned long staticBytes` named + unnamed size sum written twice (guard / AllocateResource argument); `if (IsValidSize) {..material loop} else return false;` block end (EVIDENCED by the packer probe: group/cloth function scope); vector<C3DVector>::resize explicit specialization with the landed body as inline __declspec(noinline) (EVIDENCED: frame slot of the default-argument temporary)
// Leaf: ?InitialiseFromMeshFileData@C3DPrimitive2@@QAE_NABVC3DMeshFilePrimitiveChunk@@_NKKAAVCScopedMemoryHandle@@@Z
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
// The next five, with the C3DVector members written out below, make this file's copies of vector members equal to their homes: _M_fill_insert
//   0x0075BB00 and what it calls (fill 0x0075B430, uninitialized_fill_n 0x0075B470, __copy_backward 0x0075B5B0).
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE      // _M_fill_insert is a protected member
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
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
template<> CIVCountedPointer<N3DPrimitive::CTriangleList>* __fastcall
__copy(CIVCountedPointer<N3DPrimitive::CTriangleList>* first, CIVCountedPointer<N3DPrimitive::CTriangleList>* last,
       CIVCountedPointer<N3DPrimitive::CTriangleList>* result, const random_access_iterator_tag&, int*);   // 0x00A964C0
}

template<class T> void FABLE_FASTCALL GFExplicitNew(T* objects, unsigned long count);   // 0x00A94150 / 0x00A96270

// Members of vector<C3DVertex2> that this file calls; the bodies are landed rows.
template<> C3DVertex2* std::vector<C3DVertex2>::erase(C3DVertex2* first, C3DVertex2* last);                                   // 0x00A96A90
template<> void std::vector<C3DVertex2>::_M_fill_insert(C3DVertex2* position, size_type n, const C3DVertex2& x);              // 0x00A97040

// Fidelity: scaffolding, not retail. InitialiseFromMeshFileData needs the bodies of vector<C3DVector>'s resize, _M_fill_insert and
//   _M_insert_overflow in view: with any of them only declared it has 4330 bytes against 4344. Under this file's /d2inlT106 the header's text gives
//   copies that differ from the homes, so these members are written out for C3DVector, with STLport's statements.
// Inline-budget: noinline on resize and __uninitialized_copy -- Fable.exe calls both, and at /d2inlT106 the compiler expands them.
namespace std {
template<> C3DVector* FABLE_FASTCALL __copy(C3DVector* first, C3DVector* last, C3DVector* result, const random_access_iterator_tag&, int*);   // 0x0074CA20

template<> inline __declspec(noinline) C3DVector* FABLE_FASTCALL __uninitialized_copy(C3DVector* first, C3DVector* last, C3DVector* result,
                                                                                      const __false_type&)                    // 0x0066DDF0
{
    C3DVector* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
}

namespace {
// The first copy loop and the fill loop of _M_insert_overflow, which Fable.exe has expanded; its last copy is the call of 0x0066DDF0.
inline C3DVector* CopyHead(C3DVector* first, C3DVector* last, C3DVector* result, const std::__false_type&)
{
    C3DVector* cur = result;
    for (; first != last; ++first, ++cur)
        std::_Construct(&*cur, *first);
    return cur;
}
inline C3DVector* FillNew(C3DVector* first, unsigned int n, const C3DVector& x, const std::__false_type&)
{
    C3DVector* cur = first;
    for (; n > 0; --n, ++cur)
        std::_Construct(&*cur, x);
    return cur;
}
}

template<> inline void std::vector<C3DVector>::_M_insert_overflow(C3DVector* position, const C3DVector& x, const std::__false_type&,
                                                                  size_type fillLength, bool atEnd)                           // 0x0066E370
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    C3DVector* newStart = this->_M_end_of_storage.allocate(len);
    C3DVector* newFinish = newStart;
    newFinish = CopyHead(this->_M_start, position, newStart, std::__false_type());
    if (fillLength == 1) {
        std::_Construct(newFinish, x);
        ++newFinish;
    } else
        newFinish = FillNew(newFinish, fillLength, x, std::__false_type());
    if (!atEnd)
        newFinish = std::__uninitialized_copy(position, this->_M_finish, newFinish, std::__false_type());
    this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    _M_set(newStart, newFinish, newStart + len);
}

template<> inline __declspec(noinline) void std::vector<C3DVector>::resize(size_type n, const C3DVector& x)                   // 0x0075C040
{
    if (n < size()) {
        C3DVector* first = _M_start + n;
        _M_finish = __copy(_M_finish, _M_finish, first, random_access_iterator_tag(), (int*)0);
    } else
        _M_fill_insert(_M_finish, n - size(), x);
}

extern CMovableResourceMemoryPool* g_MeshDataMemoryPool;      // 0x013D2D6C (descriptive)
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
        CMovableResourceMemoryPool* pool = g_MeshDataMemoryPool;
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