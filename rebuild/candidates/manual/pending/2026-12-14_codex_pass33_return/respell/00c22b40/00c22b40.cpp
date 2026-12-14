// Leaf: ?Return@?$PKCFrallocStatic@VCSoundEventGroup@@@@UAEXPAVCSoundEventGroup@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: CSoundEventGroup array, paired allocation and teardown in CSoundEventSet. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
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
template void PKCFrallocStatic<CSoundEventGroup>::Return(CSoundEventGroup*);
