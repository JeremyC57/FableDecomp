// PKCTRUnkeyedList<CSoundAtmosChannel>::IsKeyEqual -- an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0
// Leaf: ?IsKeyEqual@?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UBEHPBX0@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CE60, 175 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B46B8 (CSoundAtmosChannelList) and 0x012B4670, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h. The message names PKCTRList.h, line 39: retail's class stands in that header.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?PKCTRList_KeyErrorHandler_00c2ce60@@YGJPAX0@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook
#include "libpk/CSoundAtmos.h"

template <class T>
int PKCTRUnkeyedList<T>::IsKeyEqual(const void*, const void*) const
{
    {
        CString line;
        line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h" << "(" << (long)39 << ") : " << "Error: Cannot resolve access to a key object in a list!" << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(line.m_pchData);
    }
    CDebugBreak();
    return 0;
}

template int PKCTRUnkeyedList<CSoundAtmosChannel>::IsKeyEqual(const void* key, const void* item) const;
