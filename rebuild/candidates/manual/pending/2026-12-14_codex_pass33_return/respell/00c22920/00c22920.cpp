// Leaf: ?Return@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@UAEXPAUPKCTRRedblackNode@@@Z
// Descriptive: libpk node allocator, from the ring in the tree constructor and the PKCFrallocStatic.h diagnostics.
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

template<class T> void PKCFrallocStatic<T>::Return(T* object)
{
    if (AvailableCount >= m_count) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << 85L << ") : " << "Overflow" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    FreeList[WriteIndex] = object;
    WriteIndex = (WriteIndex + 1) % m_count;
    ++AvailableCount;
}
template void PKCFrallocStatic<PKCTRRedblackNode>::Return(PKCTRRedblackNode*);
