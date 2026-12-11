#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "fixture-options.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00ac9a60.cpp"
#else
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#endif

unsigned long GFastOneOverSqrtTable[128];
float GFastCosTable[1026], GFastArcCosTable[1028], g_ASinTable[1028];
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
void __fastcall GFInitMaths();
using namespace QuadricOptimiserInternals;

// Provision empty STLport vectors with constructed elements and spare capacity.
// Member pointers expose the protected base storage to the fixture without casting the container.
template<class T> struct TestArrayStorage : public std::vector<T> {
    static void initialise(CArray<T>& array, unsigned size, unsigned capacity)
    {
        typedef std::_Vector_base<T, std::allocator<T> > Base;
        T* Base::*start = &TestArrayStorage::_M_start;
        T* Base::*finish = &TestArrayStorage::_M_finish;
        std::_STLP_alloc_proxy<T*,T,std::allocator<T> > Base::*limit = &TestArrayStorage::_M_end_of_storage;
        assert(array.empty() && capacity >= size);
        T* data = std::allocator<T>().allocate(capacity);
        array.*start = data;
        array.*finish = data;
        (array.*limit)._M_data = data + capacity;
        for (unsigned i = 0; i < size; ++i) {
            new (data + i) T;
            ++(array.*finish);
        }
    }
};
static unsigned scenario, accepted, rejected;
void COptimisedPrimitive::Initialise(const COptimisationParameters&)
{
    unsigned count = scenario < 2 ? scenario : 2;
    TestArrayStorage<COptimisedVertex>::initialise(Vertices,4,4);
    TestArrayStorage<CUniqueVertex>::initialise(UniqueVertices,4,4);
    TestArrayStorage<COptimisedFace>::initialise(Faces,count,2);
    TestArrayStorage<COptimisedEdge>::initialise(Edges,1,4);
    Edges[0].FaceA = 0xBAD;
    float y = (scenario & 4) ? 1.0f : -1.0f;
    float z = (float)((scenario >> 6) % 12) * 0.028f;
    Vertices[0].Position = C3DVector(0,0,0);
    Vertices[1].Position = C3DVector(1,0,0);
    Vertices[2].Position = C3DVector(0,1,0);
    Vertices[3].Position = C3DVector(0,y,z);
    unsigned long triangles[2][3] = {{0,1,2},{1,0,3}};
    bool correctWinding = !(scenario & 8);
    if (!correctWinding) { triangles[1][0] = 0; triangles[1][1] = 1; }
    bool occupied = (scenario & 16) != 0;
    bool duplicate = (scenario & 32) != 0;
    if (duplicate) triangles[1][2] = 2;
    for (unsigned i = 0; i < count; ++i) {
        for (unsigned j = 0; j < 3; ++j) {
            unsigned long v = triangles[i][j];
            Faces[i].VertexIndices[j] = Faces[i].UniqueVertexIndices[j] = v;
            Faces[i].Edges[j] = occupied && !i && !j ? 77 : -1;
            UniqueVertices[v].FaceList.AddIndex(i);
        }
    }
    FindAdjacentFaces();
    double dot = -y / sqrt((double)y*y + (double)z*z);
    bool joined = count == 2 && correctWinding && !duplicate && !occupied && dot > -0.99;
    assert(Edges.size() == unsigned(joined));
    if (joined) {
        ++accepted;
        assert(Edges[0].FaceA == 0 && Edges[0].FaceB == 1);
        assert(Edges[0].UniqueVertex1 == 0 && Edges[0].UniqueVertex2 == 1);
    } else ++rejected;
    for (unsigned i = 0; i < count; ++i)
        for (unsigned j = 0; j < 3; ++j) {
            long expected = joined && !j ? long(1-i) : occupied && !i && !j ? 77L : -1L;
            assert(Faces[i].Edges[j] == expected);
        }
}
int main()
{
    GFInitMaths();
    COptimisationParameters config = {};
    for (scenario = 0; scenario < 1024; ++scenario) {
        COptimisedPrimitive mesh;
        mesh.Initialise(config);
    }
    assert(accepted && rejected);
    printf("1024 meshes, %u joined, %u rejected\n00ac9a60_TEST PASS\n",accepted,rejected);
    return 0;
}
