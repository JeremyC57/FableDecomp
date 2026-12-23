// PKCTRArray::FindValueIndex(const CTypedListBase* comparator, const void* item, int* found) const -- binary search by value; the index, or the insertion point
// Leaf: ?FindValueIndex@PKCTRArray@@QBEHPBVCTypedListBase@@PBXPAH@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32160, 191 bytes, thiscall, `ret 0Ch`.
// Name: descriptive (libpk has no PDB); twin of FindKeyIndex 0x00C32220, which uses the comparator's key slots 2 and 3.
// Option S unit for libpk PKCTRArray.cpp: owner 0x00C32160 (lowest), thin rows 0x00C322E0, 0x00C32470, 0x00C32CD0. All of them sit between trace
// strings ".\PKCTRArray.cpp" (0x012B4E4C) in one object; slots of vtable 0x012B4E80.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE
#include "engine/CString.h"
#include "libpk/PKCTRList.h"
#include "libpk/PKCTRArray.h"
extern PFNASSERTHOOK g_pfnAssertHook;           // 0x0143BB2C

int PKCTRArray::FindValueIndex(const CTypedListBase* comparator, const void* item, int* found) const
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
        if (comparator->IsEqual(item, Entries[mid])) {
            *found = 1;
            return mid;
        }
        if (comparator->IsLess(item, Entries[mid]))
            high = mid - 1;
        else
            low = mid + 1;
    }
    *found = 0;
    mid = (low + high) / 2;
    if (comparator->IsLess(item, Entries[mid]))
        return mid;
    return mid + 1;
}

#define PK_TRACE(line_no, message)                                                                             \
    do {                                                                                                       \
        {                                                                                                      \
            CString line;                                                                                      \
            line << ".\\PKCTRArray.cpp" << "(" << (long)(line_no) << ") : " << message << "\n";                \
            if (g_pfnAssertHook)                                                                               \
                g_pfnAssertHook(line.m_pchData);                                                               \
        }                                                                                                      \
        CDebugBreak();                                                                                         \
    } while (0)

void PKCTRArray::Add(void* owner, void* item)
{
    CTypedListBase* comparator = static_cast<CTypedListBase*>(owner);
    if (item == 0)
        PK_TRACE(131, "Error: NULL object");
    int found;
    int index = FindValueIndex(comparator, item, &found);
    if (found)
        PK_TRACE(134, "Error: this object already exists...");
    if (Capacity - Count == 0)
        ResizeAllocation(1);
    if (Capacity - Count < 1)
        PK_TRACE(139, "Error: Growing did not work?");
    if (Count != 0) {
        for (int i = (int)Count - 1; i >= index; --i)
            Entries[i + 1] = Entries[i];
    }
    Entries[index] = item;
    ++Count;
}

void PKCTRArray::Remove(void* owner, void* item)
{
    CTypedListBase* comparator = static_cast<CTypedListBase*>(owner);
    if (item == 0)
        PK_TRACE(154, "Error: NULL object");
    int found;
    int index = FindValueIndex(comparator, item, &found);
    if (!found)
        PK_TRACE(157, "Error: Could not find this object...");
    for (unsigned int i = index; i < Count - 1; ++i)
        Entries[i] = Entries[i + 1];
    --Count;
}

void* PKCTRArray::Find(void* owner, const void* item)
{
    CTypedListBase* comparator = static_cast<CTypedListBase*>(owner);
    int found;
    int index = FindValueIndex(comparator, item, &found);
    if (!found)
        return 0;
    return Entries[index];
}
