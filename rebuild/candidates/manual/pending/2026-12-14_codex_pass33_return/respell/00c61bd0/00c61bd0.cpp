// Leaf: ??1CPKArray@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: CPKArray owns the array allocated by its constructor and released at emitter offset +0x80.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

void __cdecl operator delete[](void*);
CPKArray::~CPKArray()
{
    operator delete[](m_pData);
}
