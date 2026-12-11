// Leaf: ?Return@?$PKCFrallocStatic@VCSoundEvent@@@@UAEXPAVCSoundEvent@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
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
template void PKCFrallocStatic<CSoundEvent>::Return(CSoundEvent*);
