// PKCTRArray::FindKeyIndex(const CTypedListBase* comparator, const void* key, int* found) const -- binary search by key; the index, or the insertion point
// Leaf: ?FindKeyIndex@PKCTRArray@@QBEHPBVCTypedListBase@@PBXPAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32220, 192 bytes, thiscall, `ret 0Ch`.
// Option S unit for libpk PKCTRArray.cpp: owner 0x00C32220, thin row 0x00C324B0 (FindByKey, vtable 0x012B4E80 slot 8). The caller keeps registers over the
//   call, which VC7.1 does only with the callee earlier in the same source.
// Name: descriptive (libpk has no PDB); twin of FindValueIndex 0x00C32160, on the comparator's key slots 2 and 3.
#define FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE
#include "engine/CString.h"
#include "libpk/PKCTRList.h"
#include "libpk/PKCTRArray.h"

#pragma auto_inline(off)
int PKCTRArray::FindKeyIndex(const CTypedListBase* comparator, const void* key, int* found) const
{
    if (Count == 0) {
        *found = 0;
        return 0;
    }
    int high = Count - 1;
    int low = 0;
    int mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (comparator->IsKeyEqual(key, Entries[mid])) {
            *found = 1;
            return mid;
        }
        if (comparator->IsKeyLess(key, Entries[mid]))
            high = mid - 1;
        else
            low = mid + 1;
    }
    *found = 0;
    mid = (low + high) / 2;
    if (comparator->IsKeyLess(key, Entries[mid]))
        return mid;
    return mid + 1;
}
#pragma auto_inline(on)

void* PKCTRArray::FindByKey(void* owner, const void* key)
{
    CTypedListBase* comparator = static_cast<CTypedListBase*>(owner);
    int found;
    int index = FindKeyIndex(comparator, key, &found);
    if (!found)
        return 0;
    return Entries[index];
}
