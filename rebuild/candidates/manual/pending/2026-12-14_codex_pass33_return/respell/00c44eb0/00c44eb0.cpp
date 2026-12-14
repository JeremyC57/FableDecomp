// Leaf: ??0CAmbientEmitter@@QAE@PAUCResourceWorld@@PAX@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

#ifndef FABLE_TEST_LINK_SUBJECT
CAmbientEmitter::CAmbientEmitter(CResourceWorld* world, void* owner)
    : m_pWorld(world), m_pOwner(static_cast<COwner_00c44eb0*>(owner)), m_8(static_cast<COwner_00c44eb0*>(owner)->m_pPart->Get1C()), m_20(&m_8), m_50(0),
      m_80(m_pWorld->m_pResources->Lookup(m_pWorld->m_resourceKey))
{
    m_pWorld->m_registry.Register(this);
    InitializeThingFilters();
    AcquireSounds();
}
#endif
