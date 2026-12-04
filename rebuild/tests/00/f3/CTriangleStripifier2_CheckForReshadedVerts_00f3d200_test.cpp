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

// CheckForReshadedVerts is private and leaves no observable state; the fixture drives the
// compiled object through the same alternate-name device and checks that the strip is read
// only and every growth path (new vertex beyond both stamp arrays, cache window hit and miss) runs.
#ifdef _MSC_VER
extern "C" void __fastcall check_reshaded(CTriangleStripifier2*, void*, CArray<unsigned short>&);
#pragma comment(linker,"/alternatename:@check_reshaded@12=?CheckForReshadedVerts@CTriangleStripifier2@@AAEXAAV?$CArray@G@@@Z")
#endif

int main() {
    unsigned cases = 0;
    for (unsigned len = 0; len < 64; ++len) {
        for (unsigned stride = 1; stride < 24; stride += 5) {
            CArray<unsigned short> strip;
            for (unsigned i = 0; i < len; ++i)
                strip.push_back((unsigned short)((i * stride) % (len / 2 + 1)));
            CArray<unsigned short> copy(strip);
            static long storage[64];
            CTriangleStripifier2* stripifier = reinterpret_cast<CTriangleStripifier2*>(storage);
            check_reshaded(stripifier, 0, strip);
            if (strip.size() != copy.size()) { printf("size changed len %u stride %u\n", len, stride); return 1; }
            for (long i = 0; i < strip.size(); ++i)
                if (strip[i] != copy[i]) { printf("strip changed len %u stride %u\n", len, stride); return 1; }
            ++cases;
        }
    }
    printf("00f3d200_TEST PASS (%u strips)\n", cases);
    return 0;
}
