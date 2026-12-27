// PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count) -- a block of the new size with the elements that fit; count 0 frees the block
// Leaf: ?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C31810, 325 bytes, EH-framed.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The trace string names PKCAutoDeleteArray.h, line 57; the elements are the values of
//   a CEventRecord (0x00C3B710, 0x00C3B7A0). The unsigned short twin is 0x00C169D0.
// Naming (kit C_BANKREC_1): the self was ?Resize@CAutoDeleteArray_00c31810@@QAEXK@Z.
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22
void __cdecl operator delete[](void* block);       // 0x00BFEB1C
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"

template <class T> void PKCAutoDeleteArray<T>::Resize(unsigned long count)
{
    if (count == Count)
        return;
    if (count == 0) {
        if (Count) {
            operator delete[](Data);
            Data = 0;
        }
        Count = 0;
        return;
    }
    T* block = (T*)operator new[](count * sizeof(T));
    if (!block) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 57L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    unsigned long keep = count;
    if (Count < count)
        keep = Count;
    if (keep != 0) {
        for (unsigned long i = 0; i < keep; ++i)
            block[i] = Data[i];
    }
    if (Data)
        operator delete[](Data);
    Data = block;
    Count = count;
}
template void PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count);
