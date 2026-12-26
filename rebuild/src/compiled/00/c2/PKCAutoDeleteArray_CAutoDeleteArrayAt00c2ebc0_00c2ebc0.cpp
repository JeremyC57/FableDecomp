// PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index) -- the element; an index that is not below the count is logged first
// Leaf: ??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EBC0, 241 bytes, EH-framed.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The trace string names PKCAutoDeleteArray.h, line 77. CBankProcessor::AddEventTrigger
//   0x00C2E7A0 has this name for it. The unsigned short twin is 0x00C16B10.
// Naming (kit C_BANKREC_1): the self was ?At@CAutoDeleteArray_00c2ebc0@@QAEPAJK@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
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
template unsigned long& PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index);
