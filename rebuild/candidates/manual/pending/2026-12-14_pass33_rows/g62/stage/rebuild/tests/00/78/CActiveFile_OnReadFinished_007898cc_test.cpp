#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "007898cc.cpp"
#else
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
typedef std::pair<C3DVector, C3DVector> PointPair;
typedef std::vector<PointPair> Trail;
typedef std::vector<Trail> TrailLists;


#endif
struct Bounds { void* first; void* last; void* limit; };
static union { unsigned long align; unsigned char bytes[sizeof(Trail) * 5]; } storage;
static union { unsigned long align; unsigned char bytes[sizeof(PointPair) * 3]; } points[5];
static unsigned calls, errors, destroyed;
static void* releases[8];
extern "C" void __cdecl free(void* ptr) {
    if (calls < 8) releases[calls++] = ptr;
    else ++errors;
}
template<> inline void FABLE_FASTCALL std::__destroy_aux(Trail* first, Trail* last, const std::__false_type&) {
    for (; first != last; ++first) {
        ++destroyed;
        const Bounds& allocation = *reinterpret_cast<const Bounds*>(first);
        if (allocation.first) free(allocation.first);
    }
}
int __cdecl main() {
    Trail* emptyRange=0;std::__destroy_aux(emptyRange,emptyRange,std::__false_type());
    Trail* trails = reinterpret_cast<Trail*>(storage.bytes);
    for (unsigned n = 0; n <= 5; ++n) {
        for (unsigned occupied = 0; occupied < (1u << n); ++occupied) {
            calls = destroyed = 0;
            unsigned expected = 0;
            for (unsigned i = 0; i != n; ++i) {
                new (trails + i) Trail;
                Bounds& b = *reinterpret_cast<Bounds*>(trails + i);
                if (occupied & (1u << i)) {
                    b.first = points[i].bytes;
                    b.last = points[i].bytes + (i % 3)*sizeof(PointPair);
                    b.limit = points[i].bytes + 3*sizeof(PointPair);
                }
            }
            unsigned long outer[sizeof(TrailLists) / sizeof(unsigned long)];
            TrailLists* lists = new (outer) TrailLists;
            Bounds& b = *reinterpret_cast<Bounds*>(lists);
            b.first = n ? trails : 0;
            b.last = n ? trails + n : 0;
            b.limit = b.last;
            lists->~TrailLists();
            if (destroyed != n) ++errors;
            for (unsigned i = 0; i != n; ++i)
                if (occupied & (1u << i))
                    if (releases[expected++] != points[i].bytes) ++errors;
            if (n && releases[expected++] != trails) ++errors;
            if (calls != expected) ++errors;
        }
    }
    printf("007898cc_TEST %s\n", errors ? "FAIL" : "PASS");
    return errors != 0;
}
