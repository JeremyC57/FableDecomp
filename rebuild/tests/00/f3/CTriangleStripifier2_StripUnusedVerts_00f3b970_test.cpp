// 00f3b970 CTriangleStripifier2::StripUnusedVerts
// Flags: default
// Inline-budget: the sibling BuildVertexAndPolyMaps header provides the folded assignment body.
// Plain header expansion inlined the growth call (341 bytes). Its out-of-line opt-in restores the retail call (243 bytes).
// Leaf: ?StripUnusedVerts@CTriangleStripifier2@@AAEXAAV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@ABV?$CArray@_N@@@Z
#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STRIPIFIER_VERTEX_MAPS_PASS30
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CTriangleStripifier2.h"
void CTriangleStripifier2::StripUnusedVerts(CArray<unsigned short>& verts, const CArray<CArray<long> >& vertTriangles, const CArray<bool>& triangleUsed)
{
    CArray<unsigned short> kept;
    for (unsigned long i = 0; i < verts.size(); ++i) {
        unsigned long vert = verts[i];
        for (unsigned long j = 0; j < vertTriangles[vert].size(); ++j) {
            if (triangleUsed[vertTriangles[vert][j]]) {
                kept.push_back(vert);
                break;
            }
        }
    }
    verts = kept;
}
#include <stdio.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static const CArray<CArray<long> >* testFaces;
static const CArray<bool>* testUsed;
void CTriangleStripifier2::GenerateTriangleListAndStrip(const CArray<C3DTriangle2>&,CArray<C3DTriangle2>&,CArray<unsigned short>&) {}
void CTriangleStripifier2::GenerateTriangleListAndStrip(CArray<unsigned short>& verts,CArray<unsigned short>&,CArray<unsigned short>&) {
    StripUnusedVerts(verts,*testFaces,*testUsed);
}
int main()
{
    CArray<CArray<long> > faces(4);
    CArray<bool> used;
    used.push_back(false); used.push_back(true);
    faces[0].push_back(0); faces[1].push_back(0); faces[1].push_back(1);
    faces[3].push_back(1); faces[3].push_back(1);
    CArray<unsigned short> vertices,unused;
    testFaces=&faces; testUsed=&used;
    CTriangleStripifier2 stripifier;
    stripifier.GenerateTriangleListAndStrip(vertices,unused,unused);
    if(vertices.size()!=0) return 1;
    const unsigned short input[]={2,0,1,3,1,2};
    for(unsigned i=0;i<6;++i) vertices.push_back(input[i]);
    stripifier.GenerateTriangleListAndStrip(vertices,unused,unused);
    if(vertices.size()!=3 || vertices[0]!=1 || vertices[1]!=3 || vertices[2]!=1) return 2;
    used[1]=false;
    stripifier.GenerateTriangleListAndStrip(vertices,unused,unused);
    if(vertices.size()!=0) return 3;
    // Exhaust every face-incidence mask on three vertices and each two-face use mask.
    // Keep input order and repeated vertices. Accept each input occurrence at most once.
    for (unsigned incidence=0; incidence<64; ++incidence) {
        CArray<CArray<long> > adjacency(3);
        for (unsigned vertex=0; vertex<3; ++vertex) {
            for (unsigned face=0; face<2; ++face)
                if (incidence & (1u << (vertex*2+face))) adjacency[vertex].push_back(face);
        }
        testFaces=&adjacency;
        for (unsigned live=0; live<4; ++live) {
            CArray<bool> enabled;
            enabled.push_back((live&1)!=0);
            enabled.push_back((live&2)!=0);
            testUsed=&enabled;
            for (unsigned length=0; length<=6; ++length) {
                const unsigned short order[]={2,0,1,0,2,1};
                CArray<unsigned short> sequence;
                unsigned short expected[6];
                unsigned count=0;
                for (unsigned index=0; index<length; ++index) {
                    unsigned short vertex=order[index];
                    sequence.push_back(vertex);
                    if (((incidence >> (2*vertex)) & live & 3u) != 0) expected[count++]=vertex;
                }
                stripifier.GenerateTriangleListAndStrip(sequence,unused,unused);
                if (sequence.size()!=count) return 4;
                for (unsigned index=0; index<count; ++index)
                    if (sequence[index]!=expected[index]) return 5;
            }
        }
    }
    puts("00f3b970_TEST PASS");
    return 0;
}
