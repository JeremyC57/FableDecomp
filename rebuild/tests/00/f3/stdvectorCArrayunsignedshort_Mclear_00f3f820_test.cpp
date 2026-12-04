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
#include <string.h>

// Behaviour test for 0x00F3F820, STLport vector<CArray<unsigned short> >::_M_clear, called on the real stripifier object
// code (the row source is the 0x00F3E120 translation unit). _M_clear frees every element buffer and the storage but leaves
// the three vector pointers as they were (retail only reads them), so the test resets them before the vector is destroyed.
typedef std::vector<CArray<unsigned short> > RingVector;
#ifdef _MSC_VER
extern "C" void __fastcall clear_rings(RingVector*);
#pragma comment(linker,"/alternatename:@clear_rings@4=?_M_clear@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@IAEXXZ")
#else
struct RingAccess : RingVector { void clear_it() { _M_clear(); } };
static void clear_rings(RingVector* v) { static_cast<RingAccess*>(v)->clear_it(); }
#endif

static int run(unsigned count, unsigned fillEvery) {
    RingVector* v = new RingVector;
    for (unsigned i = 0; i < count; ++i) {
        v->push_back(CArray<unsigned short>());
        if (fillEvery && i % fillEvery == 0)
            for (unsigned k = 0; k <= i; ++k) v->back().push_back((unsigned short)(k * 7 + i));
    }
    unsigned char before[sizeof(RingVector)];
    memcpy(before, v, sizeof before);
    clear_rings(v);
    if (memcmp(before, v, sizeof before) != 0) { printf("count %u: pointers changed\n", count); return 1; }
    memset(v, 0, sizeof(RingVector));   // storage already freed by _M_clear
    delete v;
    return 0;
}
#ifdef _MSC_VER
int __cdecl main() {
#else
int main() {
#endif
    int cases = 0;
    for (unsigned count = 0; count <= 9; ++count)
        for (unsigned every = 0; every <= 3; ++every) { if (run(count, every)) return 1; ++cases; }
    printf("00f3f820_TEST PASS (%d vectors cleared)\n", cases);
    return 0;
}
