// PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count) -- libpk's owner of an array: a new block with the old elements, or none for a count of zero
// Leaf: ?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31810, 325 bytes, `ret 4`, EH frame.
// Flags: /EHsc
// Identity (descriptive; libpk is in no PDB and has no RTTI): the trace string names libpk\PKCAutoDeleteArray.h line 57, and libpk names a class after its file. The element
//   type is the one of CEventRecord, whose Serialise 0x00C3B7A0 resizes its values with it. The twin for unsigned short is 0x00C169D0.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
void* __cdecl operator new[](unsigned int size);                // 0x00BFEB22
void __cdecl operator delete[](void* block);                    // 0x00BFEB1C
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"
template <class T> void PKCAutoDeleteArray<T>::Resize(unsigned long count)
{
    if (count == Count)
        return;
    if (count == 0) {
        if (Count) {
            delete[] Data;
            Data = 0;
        }
        Count = 0;
        return;
    }
    T* block = new T[count];
    if (!block) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 57L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    unsigned long keep = count; if (Count < count) keep = Count;
    if (keep != 0) {
        for (unsigned long i = 0; i < keep; ++i)
            block[i] = Data[i];
    }
    if (Data)
        delete[] Data;
    Data = block;
    Count = count;
}
template void PKCAutoDeleteArray<unsigned long>::Resize(unsigned long);
