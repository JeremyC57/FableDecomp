// CSmallVector<CThingComponentSet::CEntry, 8>::erase(CThingComponentSet::CEntry* position) -- move the other entries into an array one shorter; returns the place after the removed entry
// Leaf: ?erase@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEPAVCEntry@CThingComponentSet@@PAV23@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008709F0.
// Callees: operator new[] (import thunk 0x00BFEB22), operator delete[] (0x00BFEB1C).
// Layout: pointer +0, signed-byte size +4; an entry is 9 bytes, packed.
// Flags: /O2 /Oy /Gr
#include <new>
void* __cdecl operator new[](unsigned int size);
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CSMALLVECTOR_ERASE_ONE
#include "fable_string.h"
#include "engine/CThingComponentSet.h"

inline CThingComponentSet::CEntry::CEntry() : DriverType(0), Override(false) { }

template <class T, long N> T* CSmallVector<T, N>::erase(T* position)
{
    T* next = new T[Size - 1];
    int index = position - Start;
    for (int i = 0; i < index; ++i)
        next[i] = Start[i];
    for (int j = index + 1; j < Size; ++j)
        next[j - 1] = Start[j];
    int old_size = Size;
    delete [] Start;
    Start = next;
    Size = (signed char)(old_size - 1);
    if (index > Size)
        return next + Size;
    return next + index;
}

template CThingComponentSet::CEntry* CSmallVector<CThingComponentSet::CEntry, 8>::erase(CThingComponentSet::CEntry*);
