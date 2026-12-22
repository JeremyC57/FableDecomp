// SDriverIndexNode::GetKey() const -- the address of the node's driver index (+0x04)
// Leaf: ?GetKey@SDriverIndexNode@@QBEABKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AB20 (`lea eax,[ecx+4] ; ret`).
// Names (descriptive): libpk is in no PDB name set and has no RTTI; trace strings "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h". The class is the shared one of libpk/CBankProcessor.h.
// Unit (Option S): the four comparators of CDriverIndexList (0x00C3AF40 IsEqual, 0x00C3AF70 IsLess, 0x00C3AF90 IsKeyEqual, 0x00C3AFB0 IsKeyLess) are its only direct callers; they are defined here
//   and their rows are thin. They sit in this order in the vtable 0x012B5530, before the deleting destructor; the abstract base table 0x012B1AB0 has four pure slots. Each compares unsigned keys and leaves `this` unused.
// The getter is kept out of line (auto_inline off) as retail calls it directly from all four.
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
