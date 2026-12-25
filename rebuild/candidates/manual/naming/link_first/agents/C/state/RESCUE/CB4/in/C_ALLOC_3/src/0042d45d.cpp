// std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString& k) -- STLport subscript: lower_bound, insert (k, null counted pointer) when absent, return the value
// Leaf: ??A?$map@VCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@@std@@QAEAAV?$CCountedPointer@VCComponent@NUISystem@@@@ABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042D45D, length 118 bytes, `ret 4` after `leave`. The catalog's
// "CPersistTraits_Transfer_And_Construct" is a propagated label. Callers: NUISystem::CManager::CreateMenuEntryComponent
// (0x004284D4, 0x004284F3, 0x00428511, 0x00428671), which store `CCountedPointer<CComponent>(CreateComponent(...))` under a
// name -- the PDB's map<CCharString, CCountedPointer<NUISystem::CComponent> > (CManager::BastardChildren) value type.
// Body (STLport 4.x verbatim, the same template as the landed map<CCharString, unsigned long>::operator[] 0x0042D131):
// i = lower_bound(k) (_M_lower_bound @ 0x0042AE58); if (i == end() || key_comp()(k, (*i).first))
// i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
// Callees: less<CCharString>::operator() @ 0x0042AAB3 (out of line; its `this` is the key_comp() temporary homed in the
// high byte of the dead `k` slot, `lea ecx,[ebp+0Bh]`), pair<const CCharString, CCountedPointer<CComponent> >::pair
// @ 0x00429F9C (out of line here: CCharString copy 0x0099EC30 + CCountedPointer copy 0x00428928), insert(iterator,
// const value_type&) @ 0x0042D2A9 (iterator built in its argument slot, result returned through the dead `k` slot),
// ~CCountedPointer @ 0x004291DE (pair.second, then the T() temporary), ~CCharString @ 0x0099EAE0 (pair.first).
// Shape: frame-pointer size TU; the T() temporary is the zeroed 8-byte counted pointer at [ebp-8] (`and dword ptr`),
// the value_type temporary sits at [ebp-14h]; the less<CCharString> functor body is a same-TU noinline COMDAT as in
// the landed sibling.
#include "fable_compiler.h"
#pragma optimize("s", on)

template <class C> class CBasicString {
public:
    bool operator<(const CBasicString& other) const;     // 0x00429950
};

class CCharString
{
public:
    CBasicString<char>* PData;                           // +0x00
    CCharString(const CCharString& other);               // 0x0099EC30
    ~CCharString();                                      // 0x0099EAE0
    FABLE_FORCEINLINE bool operator<(const CCharString& other) const
    {
        if (other.PData == PData)
            return false;
        if (PData == 0)
            return true;
        if (other.PData == 0)
            return false;
        return *PData < *other.PData;
    }
};

namespace std {
template <class _Tp> class allocator;
template <class T> struct less {
    __declspec(noinline) bool operator()(const T& x, const T& y) const { return x < y; }   // 0x0042AAB3 for CCharString
};
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const T1& a, const T2& b);                      // 0x00429F9C for pair<const CCharString, CCountedPointer<CComponent> >
};
struct _Rb_tree_node_base {
    bool                _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template <class V> struct _Rb_tree_node : _Rb_tree_node_base {
    V _M_value_field;                                    // +0x10
};
struct _Rb_tree_base_iterator {
    _Rb_tree_node_base* _M_node;
    bool operator==(const _Rb_tree_base_iterator& y) const { return _M_node == y._M_node; }
};
template <class V> struct _Rb_tree_iterator : _Rb_tree_base_iterator {
    _Rb_tree_iterator(_Rb_tree_node_base* x) { _M_node = x; }
    _Rb_tree_iterator(const _Rb_tree_iterator& it) { _M_node = it._M_node; }
    V& operator*() const { return static_cast<_Rb_tree_node<V>*>(_M_node)->_M_value_field; }
};
template <class K, class T, class C = less<K>, class _Alloc = allocator<pair<const K, T> > > class map {
public:
    typedef pair<const K, T> value_type;
    typedef _Rb_tree_iterator<value_type> iterator;
    _Rb_tree_node_base* _M_header;
    unsigned int        _M_node_count;
    C                   _M_key_compare;
    _Rb_tree_node_base* _M_lower_bound(const K& k) const;        // 0x0042AE58
    iterator insert(iterator position, const value_type& v);     // 0x0042D2A9
    iterator lower_bound(const K& k) { return iterator(_M_lower_bound(k)); }
    iterator end() { return iterator(_M_header); }
    C key_comp() const { return _M_key_compare; }
    T& operator[](const K& k)
    {
        iterator i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, value_type(k, T()));
        return (*i).second;
    }
};
}
namespace NUISystem { class CComponent; }
// NF221 (q12403): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY so the 0x004291DE calls bind ?ReleaseData@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXXZ
//   (FableWin.pdb; ??1 is the 5-byte jmp thunk 0x00429C53, Ego_r.pdb 5-byte ??1), as the other 104 landed callers of 0x004291DE do.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
template CCountedPointer<NUISystem::CComponent>& std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString&);