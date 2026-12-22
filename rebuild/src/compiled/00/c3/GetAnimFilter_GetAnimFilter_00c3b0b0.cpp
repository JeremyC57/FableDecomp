// Leaf: ?GetKey@SSampleIndexNode@@QBEABKXZ
// B_SH_UNIT_00657BA0 (2026-12-22): the file now holds the getter and the four CSampleIndexMap comparators 0x00C3B4D0 0x00C3B500 0x00C3B520 0x00C3B540 on libpk/CBankProcessor.h; those four are thin rows of it.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSAMPLEINDEXMAP_ADD
#define FABLE_RETAIL_SSAMPLEINDEXNODE_GETKEY
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

#pragma auto_inline(off)
const unsigned long& SSampleIndexNode::GetKey() const
{
    return m_index;
}
#pragma auto_inline(on)

int CSampleIndexMap::IsEqual(const void* a, const void* b) const
{
    return static_cast<const SSampleIndexNode*>(a)->GetKey() == static_cast<const SSampleIndexNode*>(b)->GetKey();
}

int CSampleIndexMap::IsLess(const void* a, const void* b) const
{
    return static_cast<const SSampleIndexNode*>(a)->GetKey() < static_cast<const SSampleIndexNode*>(b)->GetKey();
}

int CSampleIndexMap::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const unsigned long*>(key) == static_cast<const SSampleIndexNode*>(item)->GetKey();
}

int CSampleIndexMap::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const unsigned long*>(key) < static_cast<const SSampleIndexNode*>(item)->GetKey();
}
