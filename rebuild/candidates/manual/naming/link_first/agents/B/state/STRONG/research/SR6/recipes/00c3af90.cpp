// Leaf: ?IsKeyEqual@CDriverIndexList@@UBEHPBX0@Z
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CDRIVERINDEXLIST
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

#pragma auto_inline(off)
const unsigned long& SDriverIndexNode::GetKey() const
{
    return m_index;
}
#pragma auto_inline(on)

int CDriverIndexList::IsEqual(const void* a, const void* b) const
{
    return static_cast<const SDriverIndexNode*>(a)->GetKey() == static_cast<const SDriverIndexNode*>(b)->GetKey();
}

int CDriverIndexList::IsLess(const void* a, const void* b) const
{
    return static_cast<const SDriverIndexNode*>(a)->GetKey() < static_cast<const SDriverIndexNode*>(b)->GetKey();
}

int CDriverIndexList::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const unsigned long*>(key) == static_cast<const SDriverIndexNode*>(item)->GetKey();
}

int CDriverIndexList::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const unsigned long*>(key) < static_cast<const SDriverIndexNode*>(item)->GetKey();
}
