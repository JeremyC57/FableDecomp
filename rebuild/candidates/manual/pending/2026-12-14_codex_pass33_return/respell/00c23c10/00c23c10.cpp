// Leaf: ??0?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@K@Z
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
void* __cdecl operator new[](unsigned int);
template<class T> PKCFrallocStatic<T>::PKCFrallocStatic(unsigned long count)
    : m_count(count), AvailableCount(0), WriteIndex(0)
{
    if (count == 0) {
        m_pData = 0;
        FreeList = 0;
        return;
    }
    m_pData = new T[count];
    if (!m_pData) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << 63L << ") : " << "Memory allocation failure" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    FreeList = new T*[m_count];
    if (!FreeList) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << 65L << ") : " << "Memory allocation failure" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    for (unsigned long i = 0; i < m_count; ++i)
        Return(&m_pData[i]);
}
template PKCFrallocStatic<PKCTRRedblackNode>::PKCFrallocStatic(unsigned long);
