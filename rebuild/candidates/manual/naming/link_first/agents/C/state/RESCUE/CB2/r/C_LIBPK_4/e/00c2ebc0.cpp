// PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index) -- libpk's owner of an array: report an index out of range, return the element
// Leaf: ??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2EBC0, 241 bytes, `ret 4`, EH frame.
// Flags: /EHsc
// Identity (descriptive; libpk is in no PDB and has no RTTI): the trace string names libpk\PKCAutoDeleteArray.h line 77, and libpk names a class after its file. The landed
//   caller 0x00C2E7A0 has this name for it. The twin for unsigned short is 0x00C16B10.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"
template <class T> T& PKCAutoDeleteArray<T>::operator[](unsigned long index)
{
    if (!(index < Count)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 77L << ") : " << "Index " << index << " is out of range (" << Count << ")" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return Data[index];
}
template unsigned long& PKCAutoDeleteArray<unsigned long>::operator[](unsigned long);
