// Leaf: ??1CAmbientEmitter@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

#ifndef FABLE_TEST_LINK_SUBJECT
CAmbientEmitter::~CAmbientEmitter()
{
    ReleaseSounds();
    ClearEvents();
    m_pWorld->m_registry.Remove(this);
}
#endif
