// PKCTRMorphable::PKCTRMorphable(long mode) -- makes the container it holds at +4: a red-black tree when mode is not 0, else a sorted array; logs "Error: EMEM" when there is no memory
// Leaf: ??0PKCTRMorphable@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C185B0, 278 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. It stores the table 0x012B2DEC, that of libpk/PKCTRMorphable.h, and logs as ".\\PKCTRMorphable.cpp(12)".
// Naming (kit NE3_MORPHABLE_1, 2026-12-23): it stood as ??0CMorphableNode_00c185b0@@QAE@J@Z, and its callers knew it under five more names.
// Callees: PKCTRRedblackTree::PKCTRRedblackTree 0x00C194F0, PKCTRArray::PKCTRArray 0x00C32BA0, the CString appenders and CDebugBreak 0x00C16750.
// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRARRAY_CTOR
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRMorphable.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCTRArray.h"
#include "engine/CString.h"

PKCTRMorphable::PKCTRMorphable(long mode)
    : Implementation(0)
{
    Implementation = mode ? (PKCContainer_00c17b70*)new PKCTRRedblackTree(0) : (PKCContainer_00c17b70*)new PKCTRArray(0);
    if (Implementation == 0) {
        {
            CString line;
            line << ".\\PKCTRMorphable.cpp" << "(" << 12L << ") : " << "Error: EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
