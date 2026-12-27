// PKCTRUnkeyedList<CResourceWorld>::IsKeyLess -- an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0
// Leaf: ?IsKeyLess@?$PKCTRUnkeyedList@UCResourceWorld@@@@UBEHPBX0@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37610, 175 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B51F0 (CResourceWorldList) and 0x012B5238, the list class below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_KeyErrorHandler_00c37610@@YGJPAX0@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook
#include "libpk/CResourceLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsKeyLess(const void*, const void*) const
{
    {
        CString line;
        line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h" << "(" << (long)44 << ") : " << "Error: Cannot resolve access to a key object in a list!" << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(line.m_pchData);
    }
    CDebugBreak();
    return 0;
}

template int PKCTRUnkeyedList<CResourceWorld>::IsKeyLess(const void* key, const void* item) const;
