// 00a6cc10 CPhysicsMesh::GetMeshDataFromFileData -- behaviour test (wfm2 P2, 2026-12-01).
// The row's source is pasted verbatim below and runs on the real engine headers' CPhysicsMesh / C3DMeshFile objects. Its fourteen
// unresolved callees (the chunk finders and accessors, vector::reserve, CArray::DeallocateUnusedMemory, the dead-arm assert target)
// are instrumented stubs keyed on `this`. (The pass 30 fixture ran a retyped copy on local Fixture* structs; its 2304 cases and
// expected values are kept.) Access is opened for the test only: the leaf is a private member.
#define private public
#define protected public
// 00a6cc10 CPhysicsMesh::GetMeshDataFromFileData
// Leaf: ?GetMeshDataFromFileData@CPhysicsMesh@@AAEXABVC3DMeshFile@@@Z
// Flags: /Gr /GS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERSCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERSCHUNK_FINDERS
#define FABLE_RETAIL_C3DMESHFILEROOTCHUNK_HELPERS
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK_GETTERS
#define FABLE_RETAIL_C3DMESHFILEDUMMYOBJECTCHUNK
#define FABLE_RETAIL_C3DMESHFILEDUMMYOBJECTCHUNK_GETTERS
#define FABLE_RETAIL_C3DMESHFILECONVEXVOLUMECHUNK_GETTERS
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_PHYSICS_FILE_COPY_CTORS_PASS29
#define FABLE_RETAIL_C3DMESHVOLUME_CHUNKCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHUNKEDFILE_GETCHUNKEDFILEROOT
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK_ACCESSORS
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_ACCESSORS
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_PHYSICS_MESH_READER_ROOT_PASS30
#include "fable_assert.h"
#include "engine/CPhysicsMesh.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFileHelpersChunk.h"
#include "engine/C3DMeshFileHelperPointChunk.h"
#include "engine/C3DMeshFileDummyObjectChunk.h"
#include "engine/C3DMeshFileConvexVolumeChunk.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"
#include "engine/C3DVertex2.h"
void CPhysicsMesh::GetMeshDataFromFileData(const C3DMeshFile& file_data)
{
    CCountedPointer<const C3DMeshFileRootChunk> root = file_data.GetRoot();
    CCountedPointer<const C3DMeshFileSubMeshChunk> submesh_data = file_data.GetRoot()->FindFirstSubMesh();
    while (submesh_data.Get()) {
        CCountedPointer<const C3DMeshFilePrimitiveChunk> prim_data = submesh_data->FindFirstPrimitive();
        while (prim_data.Get()) {
            const C3DMeshFileVerticesChunk* vertex_data = prim_data->PeekVertices().Get();
            const C3DVertex2* vertex_list = vertex_data->GetList();
            long index_offset = TotalPoints.size();
            TotalPoints.reserve(index_offset + vertex_data->GetCount());
            FABLE_RETAIL_ASSERT(vertex_data->GetCount() != 0);
            for (unsigned long i = 0; i < vertex_data->GetCount(); ++i) {
                TotalPoints.push_back(vertex_list[i].Position);
            }
            const C3DMeshFileTrianglesChunk* triangle_data = prim_data->PeekTriangles().Get();
            const C3DTriangle2* triangle_list = triangle_data->GetList();
            TotalFaceIndices.reserve(TotalFaceIndices.size() + triangle_data->GetCount());
            FABLE_RETAIL_ASSERT(triangle_data->GetCount() < 65535);
            for (unsigned long i = 0; i < triangle_data->GetCount(); ++i) {
                C3DTriangle2 face = triangle_list[i];
                face.SetA(face.GetA() + index_offset);
                face.SetB(face.GetB() + index_offset);
                face.SetC(face.GetC() + index_offset);
                TotalFaceIndices.push_back(face);
            }
            prim_data = submesh_data->FindNextPrimitive(prim_data);
        }
        submesh_data = root->FindNextSubMesh(submesh_data);
    }
    TotalPoints.DeallocateUnusedMemory();
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace MeshTest {
static void check(bool ok, int line) { if (!ok) { printf("00a6cc10 check failed at line %d\n", line); exit(1); } }
#define CHECK(x) MeshTest::check((x), __LINE__)

// Chunk objects are never constructed: the stubs only compare addresses, so each is zeroed storage of the real size.
template<class T> struct Raw { unsigned char bytes[sizeof(T)]; T* get() { return reinterpret_cast<T*>(bytes); } };
struct PrimitiveData {
    Raw<C3DMeshFilePrimitiveChunk> chunk; Raw<C3DMeshFileVerticesChunk> vchunk; Raw<C3DMeshFileTrianglesChunk> tchunk;
    C3DVertex2 vertices[4]; unsigned int nv; C3DTriangle2 triangles[4]; unsigned int nt;
};
struct SubmeshData { Raw<C3DMeshFileSubMeshChunk> chunk; PrimitiveData prims[3]; unsigned int n; };
static Raw<C3DMeshFileRootChunk> g_root; static SubmeshData g_sub[2]; static unsigned int g_nsub;
static Raw<C3DMeshFile> g_file; static Raw<CPhysicsMesh> g_mesh;
static unsigned int releases, acquisitions, root_releases, asserts;
static unsigned int point_reserves, face_reserves, point_last, face_last, point_trims, face_trims;

void FABLE_FASTCALL release_fixture(void* value) { CHECK(value != 0); ++releases; }
void FABLE_FASTCALL release_root(void* value) { CHECK(value != 0); ++root_releases; }
template<class T> CCountedPointer<const T> borrowed(const T* x)
{
    CCountedPointer<const T> out;
    out.Data = x;
    if (x) { out.Info = new CCPPointerInfo(1, release_fixture, const_cast<T*>(x)); ++acquisitions; }
    return out;
}
static SubmeshData* submesh_of(const C3DMeshFileSubMeshChunk* p)
{
    for (unsigned int s = 0; s < 2; ++s) if (g_sub[s].chunk.get() == p) return &g_sub[s];
    CHECK(false); return 0;
}
static PrimitiveData* primitive_of(const void* p, int which, SubmeshData** owner = 0)
{
    for (unsigned int s = 0; s < 2; ++s) for (unsigned int j = 0; j < 3; ++j) {
        PrimitiveData& d = g_sub[s].prims[j];
        const void* q = which == 0 ? (const void*)d.chunk.get() : which == 1 ? (const void*)d.vchunk.get() : (const void*)d.tchunk.get();
        if (q == p) { if (owner) *owner = &g_sub[s]; return &d; }
    }
    CHECK(false); return 0;
}
}
using namespace MeshTest;

CCountedPointer<const C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindFirstSubMesh() const
{
    CHECK(this == g_root.get());
    return borrowed<C3DMeshFileSubMeshChunk>(g_nsub ? g_sub[0].chunk.get() : 0);
}
CCountedPointer<const C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindNextSubMesh(const CCountedPointer<const C3DMeshFileSubMeshChunk>& current) const
{
    CHECK(this == g_root.get());
    SubmeshData* next = submesh_of(current.Get()) + 1;
    return borrowed<C3DMeshFileSubMeshChunk>(next == g_sub + g_nsub ? 0 : next->chunk.get());
}
CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindFirstPrimitive() const
{
    SubmeshData* s = submesh_of(this);
    return borrowed<C3DMeshFilePrimitiveChunk>(s->n ? s->prims[0].chunk.get() : 0);
}
CCountedPointer<const C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindNextPrimitive(const CCountedPointer<const C3DMeshFilePrimitiveChunk>& current) const
{
    SubmeshData* s = submesh_of(this); SubmeshData* owner = 0;
    PrimitiveData* next = primitive_of(current.Get(), 0, &owner) + 1;
    CHECK(owner == s);
    return borrowed<C3DMeshFilePrimitiveChunk>(next == s->prims + s->n ? 0 : next->chunk.get());
}
CCountedPointer<const C3DMeshFileVerticesChunk> C3DMeshFilePrimitiveChunk::PeekVertices() const
{
    return borrowed<C3DMeshFileVerticesChunk>(primitive_of(this, 0)->vchunk.get());
}
CCountedPointer<const C3DMeshFileTrianglesChunk> C3DMeshFilePrimitiveChunk::PeekTriangles() const
{
    return borrowed<C3DMeshFileTrianglesChunk>(primitive_of(this, 0)->tchunk.get());
}
unsigned long C3DMeshFileVerticesChunk::GetCount() const { return primitive_of(this, 1)->nv; }
const C3DVertex2* C3DMeshFileVerticesChunk::GetList() const { return primitive_of(this, 1)->vertices; }
unsigned long C3DMeshFileTrianglesChunk::GetCount() const { return primitive_of(this, 2)->nt; }
const C3DTriangle2* C3DMeshFileTrianglesChunk::GetList() const { return primitive_of(this, 2)->triangles; }
bool FABLE_FASTCALL GFAssertFailed(const char*, const char*, const char*, unsigned long) { ++asserts; return false; }

// A working reserve (grow only, elements kept) that records which of the mesh's two arrays asked and for how much.
template<class T, class A> void std::vector<T, A>::reserve(unsigned int n)
{
    CPhysicsMesh* mesh = g_mesh.get();
    if ((void*)this == (void*)&mesh->TotalPoints) { ++point_reserves; point_last = n; }
    else if ((void*)this == (void*)&mesh->TotalFaceIndices) { ++face_reserves; face_last = n; }
    else CHECK(false);
    const unsigned int count = (unsigned int)(this->_M_finish - this->_M_start);
    CHECK(n >= count);
    if ((unsigned int)(this->_M_end_of_storage._M_data - this->_M_start) >= n) return;
    T* fresh = (T*)malloc(n * sizeof(T));
    CHECK(fresh != 0);
    for (unsigned int i = 0; i < count; ++i) fresh[i] = this->_M_start[i];
    free(this->_M_start);
    this->_M_start = fresh; this->_M_finish = fresh + count; this->_M_end_of_storage._M_data = fresh + n;
}
template<class T> void CArray<T>::DeallocateUnusedMemory()
{
    CPhysicsMesh* mesh = g_mesh.get();
    if ((void*)this == (void*)&mesh->TotalPoints) ++point_trims;
    else if ((void*)this == (void*)&mesh->TotalFaceIndices) ++face_trims;
    else CHECK(false);
}

static void run(unsigned int submeshes, unsigned int shapes, unsigned int sizes, unsigned int prefix)
{
    memset(&g_root, 0, sizeof(g_root)); memset(&g_file, 0, sizeof(g_file)); memset(&g_mesh, 0x00, sizeof(g_mesh));
    for (unsigned int z = 0; z < 2; ++z) {
        memset(&g_sub[z].chunk, 0, sizeof(g_sub[z].chunk)); g_sub[z].n = 0;
        for (unsigned int y = 0; y < 3; ++y) {
            PrimitiveData& d = g_sub[z].prims[y];
            memset(&d.chunk, 0, sizeof(d.chunk)); memset(&d.vchunk, 0, sizeof(d.vchunk)); memset(&d.tchunk, 0, sizeof(d.tchunk));
            d.nv = d.nt = 0;
        }
    }
    g_nsub = submeshes;
    C3DMeshFile* file = g_file.get();
    CPhysicsMesh* mesh = g_mesh.get();          // zeroed storage: both arrays start empty, no constructor runs
    // The file owns one reference to its root chunk for the whole case.
    CChunkedFileSuperChunk* root_base = g_root.get();
    CCPPointerInfo* root_info = new CCPPointerInfo(1, release_root, root_base);
    file->RootChunk.Data = root_base; file->RootChunk.Info = root_info;

    const C3DVector sentinel(-2, 3, 7);
    unsigned int i;
    for (i = 0; i < prefix; ++i) mesh->TotalPoints.push_back(sentinel);
    C3DTriangle2 seed;
    seed.SetA(9); seed.SetB(7); seed.SetC(5);
    mesh->TotalFaceIndices.push_back(seed);
    unsigned int points = prefix, triangles = 1, primitives = 0;
    static C3DVector expected_points[96];
    static C3DTriangle2 expected_triangles[96];
    for (i = 0; i < prefix; ++i) expected_points[i] = sentinel;
    expected_triangles[0] = seed;
    for (unsigned int s = 0; s < submeshes; ++s) {
        SubmeshData& sub = g_sub[s];
        sub.n = (shapes / (s == 0 ? 1 : 4)) % 4;
        for (unsigned int j = 0; j < sub.n; ++j) {
            ++primitives;
            PrimitiveData& prim = sub.prims[j];
            prim.nv = (sizes + s + j) % 4;
            prim.nt = (sizes / 4 + 2 * s + j) % 4;
            const unsigned int base = points;
            for (i = 0; i < prim.nv; ++i) {
                float u = float(1 + 16 * s + 4 * j + i);
                prim.vertices[i].Position = C3DVector(u, -2 * u, 4 * u);
                prim.vertices[i].Normal = sentinel;
                prim.vertices[i].U = 31.0f; prim.vertices[i].V = -31.0f;
                expected_points[points++] = C3DVector(u, -2 * u, 4 * u);
            }
            for (i = 0; i < prim.nt; ++i) {
                prim.triangles[i].SetA(65535 - i); prim.triangles[i].SetB(2 * i + 1); prim.triangles[i].SetC(32768 + i);
                expected_triangles[triangles].SetA((65535 - i + base) & 65535);
                expected_triangles[triangles].SetB(2 * i + 1 + base);
                expected_triangles[triangles++].SetC(32768 + i + base);
            }
        }
    }
    releases = acquisitions = root_releases = asserts = 0;
    point_reserves = face_reserves = point_last = face_last = point_trims = face_trims = 0;
    static unsigned char file_before[sizeof(C3DMeshFile)], mesh_before[sizeof(CPhysicsMesh)];
    memcpy(file_before, file, sizeof(C3DMeshFile)); memcpy(mesh_before, mesh, sizeof(CPhysicsMesh));

    mesh->GetMeshDataFromFileData(*file);

    CHECK(releases == acquisitions && asserts == 0);
    // Both GetRoot temporaries are gone: the file's own reference is the only one left and the root was never deleted.
    CHECK(root_releases == 0 && file->RootChunk.Info == root_info && root_info->RefCount == 1);
    CHECK(memcmp(file_before, file, sizeof(C3DMeshFile)) == 0);
    CHECK(mesh->TotalPoints.size() == points && mesh->TotalFaceIndices.size() == triangles);
    CHECK(point_reserves == primitives && face_reserves == primitives);
    CHECK(point_trims == 1 && face_trims == 0);
    if (primitives) CHECK(point_last == points && face_last == triangles);
    for (i = 0; i < points; ++i) {
        const C3DVector& a = mesh->TotalPoints[i];
        const C3DVector& b = expected_points[i];
        CHECK(a.X == b.X && a.Y == b.Y && a.Z == b.Z);
    }
    for (i = 0; i < triangles; ++i)
        for (unsigned int j = 0; j < 3; ++j)
            CHECK(mesh->TotalFaceIndices[i].GetVertexIndex(j) == expected_triangles[i].GetVertexIndex(j));
    // Nothing of the mesh outside its two arrays changed.
    const unsigned char* m = (const unsigned char*)mesh;
    const unsigned char* p0 = (const unsigned char*)&mesh->TotalPoints; const unsigned char* p1 = p0 + sizeof(mesh->TotalPoints);
    const unsigned char* f0 = (const unsigned char*)&mesh->TotalFaceIndices; const unsigned char* f1 = f0 + sizeof(mesh->TotalFaceIndices);
    for (unsigned int b = 0; b < sizeof(CPhysicsMesh); ++b) {
        if ((m + b >= p0 && m + b < p1) || (m + b >= f0 && m + b < f1)) continue;
        CHECK(m[b] == mesh_before[b]);
    }
    free(mesh->TotalPoints._M_start); free(mesh->TotalFaceIndices._M_start);
    delete root_info;
}

int main()
{
    unsigned int cases = 0;
    for (unsigned int n = 0; n <= 2; ++n)
        for (unsigned int shape = 0; shape < 16; ++shape)
            for (unsigned int size = 0; size < 16; ++size)
                for (unsigned int prefix = 0; prefix < 3; ++prefix) { run(n, shape, size, prefix); ++cases; }
    CHECK(cases == 2304);
    puts("00a6cc10_TEST PASS");
    return 0;
}
