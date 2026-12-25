// PKCTRUnkeyedList<CAmbientChannel>::IsKeyEqual -- an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0
// Leaf: ?IsKeyEqual@?$PKCTRUnkeyedList@VCAmbientChannel@@@@UBEHPBX0@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47B90, 175 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B7FD0 (CAmbientChannelList) and 0x012B7F40, the list class below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?IsKeyEqual@CAmbientChannelList@@UBEHPBX0@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook
#include "libpk/CAmbientTriggerLists.h"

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

template int PKCTRUnkeyedList<CAmbientChannel>::IsKeyEqual(const void* key, const void* item) const;
