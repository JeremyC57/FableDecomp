#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_TRIANGLE_BOOL_INSERT
#define FABLE_RETAIL_TRIANGLE_BOOL_FILL
#define FABLE_RETAIL_STLP_BOOL_FILL_OWNER_PASS26
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_CBASECLASSNONCOPYABLE_ORIGINAL_ASSIGNMENT_RESULT_PASS22
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PASS22_TRIANGLE_BEST_START
#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS
#include "engine/CTriangleStripifier2.h"

// The four registered base lifetime bodies at 0099A2D0, 0099A2E0, 0099A2F0 and
// 0099A300 are empty C++ definitions. The compiler emits the original vtable changes.
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}

// The selected nonvirtual search uses the real stripifier object and all three original array types.
#ifdef _MSC_VER
extern "C" long __fastcall find_start(CTriangleStripifier2*, void*, const CArray<unsigned short>&,
    const CArray<CArray<long> >&, const CArray<CArray<unsigned short> >&);
#pragma comment(linker,"/alternatename:@find_start@20=?FindBestStartVertex@CTriangleStripifier2@@AAEJABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@ABV?$CArray@V?$CArray@G@@@@@Z")
#else
extern "C" long compiled_find_start(CTriangleStripifier2*, const CArray<unsigned short>&,
    const CArray<CArray<long> >&, const CArray<CArray<unsigned short> >&)
    asm("_ZN20CTriangleStripifier219FindBestStartVertexERK6CArrayItERKS0_IS0_IlEERKS0_IS1_E");
static long find_start(CTriangleStripifier2* stripifier, void*, const CArray<unsigned short>& faces,
    const CArray<CArray<long> >& polygons, const CArray<CArray<unsigned short> >& links) {
    return compiled_find_start(stripifier, faces, polygons, links);
}
#endif


struct MeshFixture {
    CArray<unsigned short> faces;
    CArray<CArray<long> > polygons;
    CArray<CArray<unsigned short> > links;

    explicit MeshFixture(unsigned count) {
        for (unsigned i = 0; i < count; ++i) {
            polygons.push_back(CArray<long>());
            links.push_back(CArray<unsigned short>());
        }
    }
    void addFace(unsigned short a, unsigned short b, unsigned short c) {
        unsigned short vertices[] = { a, b, c };
        const long number = static_cast<long>(faces.size() / 3);
        for (unsigned j = 0; j < 3; ++j) {
            unsigned short vertex = vertices[j];
            faces.push_back(vertex);
            polygons[vertex].push_back(number);
            CArray<unsigned short>& adjacent = links[vertex];
            for (unsigned k = 0; k < 3; ++k) {
                if (k == j) continue;
                unsigned q = 0;
                while (q < adjacent.size() && adjacent[q] != vertices[k]) ++q;
                if (q == adjacent.size()) adjacent.push_back(vertices[k]);
            }
        }
    }
};
#ifdef _MSC_VER
int __cdecl main() {
#else
int main() {
#endif
    CTriangleStripifier2 stripifier;
    for (int fixture = 0; fixture < 6; ++fixture) {
        for (unsigned short start = 0; start < 3; ++start) {
            MeshFixture mesh(fixture == 0 ? 0 : 9);
            if (fixture >= 2) mesh.addFace(start, start+1, start+2);
            if (fixture == 3 || fixture == 4) mesh.addFace(start+2, start+1, start+3);
            if (fixture == 4) {
                mesh.addFace(start+3, start+1, start);
                mesh.addFace(start+2, start+3, start);
            }
            if (fixture == 5) mesh.addFace(start+3, start+4, start+5);
            long actual = find_start(&stripifier, 0, mesh.faces, mesh.polygons, mesh.links);
            if (actual != (fixture < 2 ? -1L : static_cast<long>(start))) {
                printf("mesh %d, rotation %u, result %ld\n", fixture, start, actual);
                return 1;
            }
        }
    }
    puts("00f3e120_TEST PASS (18 native stripifier and CArray mesh cases)");
    return 0;
}