// PKCTRUnkeyedList<CSoundAtmos>::IsKeyLess -- an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0
// Leaf: ?IsKeyLess@?$PKCTRUnkeyedList@VCSoundAtmos@@@@UBEHPBX0@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C157F0, 175 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B29B0 (CSoundAtmosList) and 0x012B2920, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h. The message names PKCTRList.h, line 44: retail's class stands in that header.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?NScript_BuildFilterPredicate_00c157f0@@YGJPAX0@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook
#include "libpk/CSoundAtmos.h"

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

template int PKCTRUnkeyedList<CSoundAtmos>::IsKeyLess(const void* key, const void* item) const;
