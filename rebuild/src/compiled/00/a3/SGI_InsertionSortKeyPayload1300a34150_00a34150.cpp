// 00a34150 SGI::InsertionSort_KeyPayload13_00a34150
// Leaf: ??$__insertion_sort@PAU?$pair@KVC3DDummyObject@@@std@@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@0V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /Gr
// Layout: retail stride 56; first dword key, remaining 13 dwords copied by rep movsd.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
// STLport 4.6 _algo.c __insertion_sort with __linear_insert, copy_backward and __unguarded_linear_insert expanded in place (retail has no call here).
namespace std {
template<class T, class C> inline void __unguarded_linear_insert_in_place(T* last, T value, C comp) {
    T* next = last; --next;
    while (comp(value, *next)) { *last = *next; last = next; --next; }
    *last = value;
}
template<class T> FABLE_FORCEINLINE T* __copy_backward_in_place(T* first, T* last, T* result) {
    for (int count = last - first; count > 0; --count) *--result = *--last;
    return result;
}
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp) {
    if (first == last) return;
    for (I i = first + 1; i != last; ++i) {
        TElem value = *i;
        if (comp(value, *first)) { __copy_backward_in_place(first, i, i + 1); *first = value; }
        else __unguarded_linear_insert_in_place(i, value, comp);
    }
}
}
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
