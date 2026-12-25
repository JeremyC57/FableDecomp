// Leaf: ?GetKey@SSampleIndexNode@@QBEABKXZ
// B_SH_UNIT_00657BA0 (2026-12-22): the file now holds the getter and the four CSampleIndexList comparators 0x00C3B4D0 0x00C3B500 0x00C3B520 0x00C3B540 on libpk/CBankProcessor.h; those four are thin rows of it.
#include "libpk/CIndexNodeLists.h"

#pragma auto_inline(off)
const unsigned long& SSampleIndexNode::GetKey() const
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

template int PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsEqual(const void* a, const void* b) const;

template int PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsLess(const void* a, const void* b) const;

template int PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsKeyEqual(const void* key, const void* item) const;

template int PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsKeyLess(const void* key, const void* item) const;
