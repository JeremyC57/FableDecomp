// PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual -- an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0
// Leaf: ?IsKeyEqual@?$PKCTRUnkeyedList@VCStreamSoundBank@@@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A250, 175 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B1C98 (CSoundSystemList) and 0x012B1DE0, the list class below it. Classes: libpk/CSoundSystemOwner.h, libpk/PKCTRKeyedList.h. The message names PKCTRList.h, line 39: retail's class stands in that header.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?PKCTRList_ErrorHandler_00c0a250@@YGJPAX0@Z.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#include "libpk/PKCTRKeyedList.h"

class CStreamSoundBank;                 // the item: libpk/CStreamSoundBank.h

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

template int PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual(const void* key, const void* item) const;
