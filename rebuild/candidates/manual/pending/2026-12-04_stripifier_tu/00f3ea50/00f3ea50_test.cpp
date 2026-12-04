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

// Behaviour test for 0x00F3EA50, the public index-list GenerateTriangleListAndStrip: the real stripifier compiland
// (row source includes 0x00F3E120's TU) runs on native CArray meshes. Every input triangle must come back exactly once in
// poly_list with its winding kept (any rotation), and every triangle must be covered by the strip.
static unsigned key(unsigned a, unsigned b, unsigned c) {   // sorted vertex triple
    unsigned t;
    if (a > b) { t = a; a = b; b = t; }
    if (b > c) { t = b; b = c; c = t; }
    if (a > b) { t = a; a = b; b = t; }
    return (a << 20) | (b << 10) | c;
}
static bool sameWinding(const unsigned short* x, const unsigned short* y) {
    for (int r = 0; r < 3; ++r)
        if (x[0] == y[r] && x[1] == y[(r + 1) % 3] && x[2] == y[(r + 2) % 3]) return true;
    return false;
}
static int checkMesh(int id, const CArray<unsigned short>& tris) {
    CTriangleStripifier2 stripifier;
    CArray<unsigned short> in(tris), list, strip;
    list.push_back(77); strip.push_back(77);   // stale contents must be cleared (non-empty input)
    stripifier.GenerateTriangleListAndStrip(in, list, strip);
    unsigned long n = tris.size() / 3;
    if (n == 0) return (list.size() == 1 && strip.size() == 1) ? 0 : 1;   // empty input returns before clearing
    if (in.size() != tris.size() || list.size() != tris.size()) { printf("mesh %d: list %lu of %lu\n", id, list.size(), tris.size()); return 1; }
    for (unsigned long i = 0; i < n; ++i) {
        int found = 0;
        for (unsigned long j = 0; j < n; ++j)
            if (key(list[j*3], list[j*3+1], list[j*3+2]) == key(tris[i*3], tris[i*3+1], tris[i*3+2])) {
                ++found;
                if (!sameWinding(&tris[i*3], &list[j*3])) { printf("mesh %d: winding of tri %lu\n", id, i); return 1; }
            }
        if (found != 1) { printf("mesh %d: tri %lu found %d times\n", id, i, found); return 1; }
        bool covered = false;
        for (unsigned long s = 2; s < strip.size() && !covered; ++s)
            covered = key(strip[s-2], strip[s-1], strip[s]) == key(tris[i*3], tris[i*3+1], tris[i*3+2]);
        if (!covered) { printf("mesh %d: tri %lu not in strip (%lu indices)\n", id, i, strip.size()); return 1; }
    }
    return 0;
}
static void tri(CArray<unsigned short>& m, int a, int b, int c) {
    m.push_back((unsigned short)a); m.push_back((unsigned short)b); m.push_back((unsigned short)c);
}
#ifdef _MSC_VER
int __cdecl main() {
#else
int main() {
#endif
    int cases = 0;
    { CArray<unsigned short> m; if (checkMesh(0, m)) return 1; ++cases; }
    { CArray<unsigned short> m; tri(m, 0, 1, 2); if (checkMesh(1, m)) return 1; ++cases; }
    { CArray<unsigned short> m; tri(m, 0, 1, 2); tri(m, 2, 1, 3); if (checkMesh(2, m)) return 1; ++cases; }
    { CArray<unsigned short> m; for (int i = 1; i < 7; ++i) tri(m, 0, i, i + 1); if (checkMesh(3, m)) return 1; ++cases; }
    for (int w = 2; w <= 5; ++w) for (int h = 1; h <= 4; ++h) {   // w x h quad grids, two triangles per quad
        CArray<unsigned short> m;
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            int v = y * (w + 1) + x;
            tri(m, v, v + 1, v + w + 1); tri(m, v + 1, v + w + 2, v + w + 1);
        }
        if (checkMesh(10 + w * 10 + h, m)) return 1; ++cases;
    }
    { CArray<unsigned short> m; tri(m, 0, 1, 2); tri(m, 2, 1, 3); tri(m, 10, 11, 12); tri(m, 12, 11, 13); tri(m, 11, 14, 13);
      if (checkMesh(5, m)) return 1; ++cases; }
    printf("00f3ea50_TEST PASS (%d native meshes)\n", cases);
    return 0;
}
