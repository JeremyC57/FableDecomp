// Shared vertex, triangle, vector and reference-count types. File traversal and
// storage are deterministic fixtures around the production method body below.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/C3DVertex2.h"
#include "engine/C3DTriangle2.h"
#include "engine/CCountedPointer.h"
#include <stdio.h>
#include <stdlib.h>

namespace MeshTest {
void check(bool ok) { if (!ok) abort(); }
static int roots, vertex_asserts, triangle_asserts;
static int assertion_index;
void observe(bool good)
{
    if ((assertion_index++ & 1) == 0) vertex_asserts += !good;
    else triangle_asserts += !good;
}
template<class T> class FixtureArray {
public:
    T data[96];
    unsigned int count, last_reserve, reserves, trims;
    FixtureArray() : count(0), last_reserve(0), reserves(0), trims(0) {}
    unsigned int size() const { return count; }
    void reserve(unsigned int n) { check(n >= count); ++reserves; last_reserve = n; }
    void push_back(const T& v) { check(count < 96); data[count++] = v; }
    void DeallocateUnusedMemory() { ++trims; }
};
struct FixtureVertices {
    C3DVertex2 list[4]; unsigned int n;
    const C3DVertex2* GetList() const { return list; }
    unsigned long GetCount() const { return n; }
};
struct FixtureTriangles {
    C3DTriangle2 list[4]; unsigned int n;
    const C3DTriangle2* GetList() const { return list; }
    unsigned long GetCount() const { return n; }
};
static unsigned int releases, acquisitions;
void FABLE_FASTCALL release_fixture(void* value) { check(value != 0); ++releases; }
template<class T> CCountedPointer<const T> borrowed(const T* x)
{
    CCountedPointer<const T> out;
    out.Data=x;
    if (x) { out.Info=new CCPPointerInfo(1,release_fixture,const_cast<T*>(x)); ++acquisitions; }
    return out;
}
struct FixturePrimitive {
    FixtureVertices vertices; FixtureTriangles triangles;
    CCountedPointer<const FixtureVertices> PeekVertices() const { return borrowed(&vertices); }
    CCountedPointer<const FixtureTriangles> PeekTriangles() const { return borrowed(&triangles); }
};
struct FixtureSubmesh {
    FixturePrimitive list[3]; unsigned int n;
    CCountedPointer<const FixturePrimitive> FindFirstPrimitive() const { return borrowed(n?list:0); }
    CCountedPointer<const FixturePrimitive> FindNextPrimitive(const CCountedPointer<const FixturePrimitive>& current) const
    { const FixturePrimitive* next=current.Get()+1; return borrowed(next==list+n?0:next); }
};
struct FixtureRoot {
    FixtureSubmesh list[2]; unsigned int n;
    CCountedPointer<const FixtureSubmesh> FindFirstSubMesh() const { return borrowed(n?list:0); }
    CCountedPointer<const FixtureSubmesh> FindNextSubMesh(const CCountedPointer<const FixtureSubmesh>& current) const
    { const FixtureSubmesh* next=current.Get()+1; return borrowed(next==list+n?0:next); }
};
struct FixtureFile {
    FixtureRoot root;
    CCountedPointer<const FixtureRoot> GetRoot() const { ++roots; return borrowed(&root); }
};
struct FixtureMesh {
    FixtureArray<C3DVector> TotalPoints;
    FixtureArray<C3DTriangle2> TotalFaceIndices;
    void GetMeshDataFromFileData(const FixtureFile&);
};
void FixtureMesh::GetMeshDataFromFileData(const FixtureFile& file_data)
{
    CCountedPointer<const FixtureRoot> root = file_data.GetRoot();
    CCountedPointer<const FixtureSubmesh> submesh_data = file_data.GetRoot()->FindFirstSubMesh();
    while (submesh_data.Get()) {
        CCountedPointer<const FixturePrimitive> prim_data = submesh_data->FindFirstPrimitive();
        while (prim_data.Get()) {
            const FixtureVertices* vertex_data = prim_data->PeekVertices().Get();
            const C3DVertex2* vertex_list = vertex_data->GetList();
            long index_offset = TotalPoints.size();
            TotalPoints.reserve(index_offset + vertex_data->GetCount());
            observe(vertex_data->GetCount() != 0);
            for (unsigned long i = 0; i < vertex_data->GetCount(); ++i) {
                TotalPoints.push_back(vertex_list[i].Position);
            }
            const FixtureTriangles* triangle_data = prim_data->PeekTriangles().Get();
            const C3DTriangle2* triangle_list = triangle_data->GetList();
            TotalFaceIndices.reserve(TotalFaceIndices.size() + triangle_data->GetCount());
            observe(triangle_data->GetCount() < 65535);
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

static void run(unsigned int submeshes,unsigned int shapes,unsigned int sizes,unsigned int prefix)
{
    FixtureFile f;
    FixtureMesh mesh;
    f.root.n=submeshes;
    const C3DVector sentinel(-2,3,7);
    unsigned int i;
    for(i=0;i<prefix;++i) mesh.TotalPoints.push_back(sentinel);
    C3DTriangle2 seed;
    seed.SetA(9); seed.SetB(7); seed.SetC(5);
    mesh.TotalFaceIndices.push_back(seed);
    unsigned int points=prefix, triangles=1, primitives=0, empty_vertices=0;
    C3DVector expected_points[96];
    C3DTriangle2 expected_triangles[96];
    for(i=0;i<prefix;++i) expected_points[i]=sentinel;
    expected_triangles[0]=seed;
    for(unsigned int s=0;s<submeshes;++s) {
        FixtureSubmesh& sub=f.root.list[s];
        sub.n=(shapes/(s==0?1:4))%4;
        for(unsigned int j=0;j<sub.n;++j) {
            ++primitives;
            FixturePrimitive& prim=sub.list[j];
            prim.vertices.n=(sizes+s+j)%4;
            prim.triangles.n=(sizes/4+2*s+j)%4;
            if(prim.vertices.n==0) ++empty_vertices;
            const unsigned int base=points;
            for(i=0;i<prim.vertices.n;++i) {
                float u=float(1+16*s+4*j+i);
                prim.vertices.list[i].Position=C3DVector(u,-2*u,4*u);
                prim.vertices.list[i].Normal=sentinel;
                prim.vertices.list[i].U=31.0f; prim.vertices.list[i].V=-31.0f;
                expected_points[points++]=C3DVector(u,-2*u,4*u);
            }
            for(i=0;i<prim.triangles.n;++i) {
                prim.triangles.list[i].SetA(65535-i); prim.triangles.list[i].SetB(2*i+1); prim.triangles.list[i].SetC(32768+i);
                expected_triangles[triangles].SetA((65535-i+base)&65535);
                expected_triangles[triangles].SetB(2*i+1+base);
                expected_triangles[triangles++].SetC(32768+i+base);
            }
        }
    }
    releases=0; acquisitions=0; roots=0; assertion_index=0; vertex_asserts=0; triangle_asserts=0;
    mesh.GetMeshDataFromFileData(f);
    check(releases==acquisitions);
    check(roots==2 && assertion_index==int(2*primitives));
    check(vertex_asserts==int(empty_vertices) && triangle_asserts==0);
    check(mesh.TotalPoints.count==points && mesh.TotalFaceIndices.count==triangles);
    check(mesh.TotalPoints.reserves==primitives && mesh.TotalFaceIndices.reserves==primitives);
    check(mesh.TotalPoints.trims==1 && mesh.TotalFaceIndices.trims==0);
    if(primitives) check(mesh.TotalPoints.last_reserve==points && mesh.TotalFaceIndices.last_reserve==triangles);
    for(i=0;i<points;++i) {
        const C3DVector& a=mesh.TotalPoints.data[i];
        const C3DVector& b=expected_points[i];
        check(a.X==b.X && a.Y==b.Y && a.Z==b.Z);
    }
    for(i=0;i<triangles;++i)
        for(unsigned int j=0;j<3;++j)
            check(mesh.TotalFaceIndices.data[i].GetVertexIndex(j)==expected_triangles[i].GetVertexIndex(j));
}
}
int main()
{
    for(unsigned int n=0;n<=2;++n)
        for(unsigned int shape=0;shape<16;++shape)
            for(unsigned int size=0;size<16;++size)
                for(unsigned int prefix=0;prefix<3;++prefix)
                    MeshTest::run(n,shape,size,prefix);
    puts("00a6cc10_TEST PASS");
    return 0;
}
