// PKCTRArray::~PKCTRArray() -- frees the entries; logs an error when items are still in it
// Leaf: ??1PKCTRArray@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32BF0, 223 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. it stores the table 0x012B4E80, that of libpk/PKCTRArray.h, and logs as ".\\PKCTRArray.cpp(59)".
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): it stood as CResourceArray_00c32bf0::~CResourceArray_00c32bf0, named by address, and gave the interface's table 0x012B2DB0 a second name.
// Shape: the interface's inline destructor stores its table at the end; EH state 0 covers the body (funclets 0x01214288 and 0x01214290).
// TU: the unit also emits the array's table and with it the scalar deleting destructor 0x00C32F10, which is an Option S thin row of this one.
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRArray.h"
#include "engine/CString.h"

PKCTRArray::~PKCTRArray()
{
    if (Count) {
        {
            CString line;
            line << ".\\PKCTRArray.cpp" << "(" << 59L << ") : " << "Error: this array collection still has items in it!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (Entries) {
        operator delete(Entries);
        Entries = 0;
    }
}
