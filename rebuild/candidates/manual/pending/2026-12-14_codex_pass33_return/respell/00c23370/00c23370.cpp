// Leaf: ?IsKeyEqual@CVtable_012b38f0@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: PKCTRList slot 2 on the 012b38f0 list. See LIST_SLOTS.tsv for the table and item family.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

int CVtable_012b38f0::IsKeyEqual(const void*, const void*) const
{
    {
        CString message;
        message << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h" << "(" << 39L << ") : "
                << "Error: Cannot resolve access to a key object in a list!" << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(message.m_pchData);
    }
    CDebugBreak();
    return 0;
}
