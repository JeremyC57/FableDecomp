// PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) -- an empty tree on this node allocator, or on one of its own when it gets none
// Leaf: ??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C194F0, 268 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. it stores the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h, and logs as ".\\PKCTRRedblackTree.cpp(35)".
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18b20), while the ported callers call it by the header's name.
// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0 (funclets 0x012120D8 and 0x012120E0).
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"
#include "engine/CString.h"

PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator)
    : PAllocator(allocator), POwnedAllocator(0), Root(&Sentinel), LastFound(0)
{
    if (allocator == 0) {
        POwnedAllocator = new PKCTRAllocator;
        if (POwnedAllocator == 0) {
            {
                CString line;
                line << ".\\PKCTRRedblackTree.cpp" << "(" << 35L << ") : " << "Error: EMEM" << "\n";
                if (g_pfnAssertHook)
                    g_pfnAssertHook(line.m_pchData);
            }
            CDebugBreak();
        }
        PAllocator = POwnedAllocator;
    }
    Sentinel.Right = &Sentinel;
    Sentinel.Left = &Sentinel;
    Sentinel.Parent = 0;
    Sentinel.Colour = 0;
    Sentinel.Key = 0;
}
