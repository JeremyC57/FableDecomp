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