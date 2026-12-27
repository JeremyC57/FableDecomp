// SDriverIndexNode::GetKey() const -- the address of the node's driver index (+0x04)
// Leaf: ?GetKey@SDriverIndexNode@@QBEABKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AB20 (`lea eax,[ecx+4] ; ret`).
// Unit (Option S): the four comparators of CDriverIndexList (0x00C3AF40 IsEqual, 0x00C3AF70 IsLess, 0x00C3AF90 IsKeyEqual, 0x00C3AFB0 IsKeyLess) are its only direct callers; they are written here
//   and their rows are thin. The getter is kept out of line (auto_inline off), as Fable.exe calls it from all four.
#include "libpk/CIndexNodeLists.h"

#pragma auto_inline(off)
const unsigned long& SDriverIndexNode::GetKey() const
{
    return m_index;
}
#pragma auto_inline(on)

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsEqual(const void* a, const void* b) const;

template int PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsLess(const void* a, const void* b) const;

template int PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsKeyEqual(const void* key, const void* item) const;

template int PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsKeyLess(const void* key, const void* item) const;
