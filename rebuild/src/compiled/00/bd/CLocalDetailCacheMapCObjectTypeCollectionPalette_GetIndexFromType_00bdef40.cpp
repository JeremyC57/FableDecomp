// CLocalDetailCacheMap::CObjectTypeCollectionPalette::GetIndexFromType(const CLocalDetailObjectCollectionType*) -- index of an object type in the palette, appending it when it is not there yet
// Leaf: ?GetIndexFromType@CObjectTypeCollectionPalette@CLocalDetailCacheMap@@QAEJPBVCLocalDetailObjectCollectionType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDEF40, 121 bytes (+ int3 padding; `ret 4`).
// Callees: STLport vector<const CLocalDetailObjectCollectionType*>::_M_insert_overflow(pointer, const T&, const __true_type&,
//   size_type, bool) @ 0x00BDFC00.
// Layout (retail): the palette is the STLport vector itself (start +0, finish +4, end of storage +8).
// Shape: the search is `for (i < size()) if ((*this)[i] == type) return i;` (the element pointer strength-reduced, size re-read each
//   iteration); STLport push_back is inlined: the null-tested placement copy at finish, else _M_insert_overflow with the empty
//   __true_type temporary and the value both addressed in the `type` argument slot.
class CLocalDetailObjectCollectionType;
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#include "stlport/fable_containers.h"

class CLocalDetailCacheMap { public:
    class CObjectTypeCollectionPalette { public:
        std::vector<const CLocalDetailObjectCollectionType*> Types;   // +0x00
        long GetIndexFromType(const CLocalDetailObjectCollectionType* type);
    };
};

long CLocalDetailCacheMap::CObjectTypeCollectionPalette::GetIndexFromType(const CLocalDetailObjectCollectionType* type)
{
    for (unsigned long i = 0; i < Types.size(); ++i) {
        if (Types[i] == type)
            return i;
    }
    Types.push_back(type);
    return Types.size() - 1;
}