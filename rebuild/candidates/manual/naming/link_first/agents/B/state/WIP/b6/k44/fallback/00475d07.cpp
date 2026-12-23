// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, _Select1st, less<CCharString> >::_M_lower_bound(const CCharString& k) -- STLport: walk down from the root keeping the last node whose key is not less than k (the header when none)
// Grade: RELOCATION_MATCH (near-miss retry agent901) -- port of the landed twin 0x0047547D (_Base_ptr-typed walk, size TU, compare body in the TU)
// Leaf: ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475D07, 73 bytes, `ret 4` (thiscall: the key by reference; returns the node).
// Identity: map<CCharString, EGameAction> (proven): its only caller is that tree's equal_range 0x00475CDD, reached from erase(key) 0x00475BF6 and
//   CPersistContext::TransferMap<EGameAction, CCharString> 0x0047550F (CPlayerGuiDef::Transfer). Same text as the map<CCharString, long> twin.
// Callees: CBasicString<char> compare @ 0x00411570 (__fastcall, the two C strings).
// Model: STLport 4.6 `_M_lower_bound` returning _Base_ptr, `while (x) if (!comp(key(x), k)) y = x, x = left; else
//   x = right;` with less<CCharString> and CCharString's operator< inlined: same block -> false, null left -> true,
//   null right -> false, else the data compare `< 0` (the key's block is read once into ebx).
// Shape: size TU (#pragma optimize("s", on)), no frame pointer; the compare's body is visible so the key's block stays in ebx
//   (with only a declaration VC reloads it after every call: 69v73).
#include "fable_compiler.h"
#include "engine/EGameAction.h"

// CBasicString<char>'s character compare @ 0x00411570 (Ego_r.pdb ?Compare@?$CBasicString@D@@KIJPBD0@Z, protected static; the landed body, in
// speed code as its home), visible to this TU so VC knows it writes no memory (the key's block stays in a register across the calls).
template <class T> class CBasicString { public:     // PDB 13 bytes; only the text pointer is read here
    T* PData;                                       // +0x00
protected:
    static long __fastcall Compare(const T* a, const T* b);
public:
    FABLE_FORCEINLINE bool operator<(const CBasicString& other) const { return Compare(PData, other.PData) < 0; }
};
#pragma auto_inline(off)
template <class T> __declspec(noinline) long __fastcall CBasicString<T>::Compare(const T* a, const T* b)   // 0x00411570
{
    for (;;) {
        T ca = *a;
        if (ca == 0 && *b == 0)
            return 0;
        T cb = *b;
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
        ++a;
        ++b;
    }
}
#pragma auto_inline(on)
#pragma optimize("s", on)

class CCharStringData { public:                            // the shared string block (PDB 17 bytes: Data, then NoRefs at +0x0D)
    CBasicString<char> Data;                          // +0x00
};
class CCharString {
public:
    CCharStringData* PStringData;                   // +0x00
    FABLE_FORCEINLINE bool operator<(const CCharString& other) const
    {
        if (other.PStringData == PStringData)
            return false;
        if (PStringData == 0)
            return true;
        if (other.PStringData == 0)
            return false;
        return PStringData->Data < other.PStringData->Data;
    }
};

namespace std {
template <class T> struct less {
    FABLE_FORCEINLINE bool operator()(const T& a, const T& b) const { return a < b; }
};
template <class T> class allocator { };
template <class P> struct _Select1st { };
template <class T1, class T2> struct pair {
    T1 first;                                       // +0x00
    T2 second;                                      // +0x04
};
struct _Rb_tree_node_base {
    bool                _M_color;                   // +0x00
    _Rb_tree_node_base* _M_parent;                  // +0x04
    _Rb_tree_node_base* _M_left;                    // +0x08
    _Rb_tree_node_base* _M_right;                   // +0x0C
};
template <class Value> struct _Rb_tree_node : _Rb_tree_node_base {
    Value _M_value_field;                           // +0x10
};

template <class Key, class Value, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
public:
    typedef _Rb_tree_node<Value>* _Link_type;       // STLport-4.6.2 _tree.h (P4B_R7FIX)
    typedef _Rb_tree_node_base* _Base_ptr;
    _Rb_tree_node_base* _M_header;                  // +0x00
    unsigned int        _M_node_count;              // +0x04
    Compare             _M_key_compare;             // +0x08
    FABLE_FORCEINLINE _Base_ptr _M_root() const { return _M_header->_M_parent; }
    static FABLE_FORCEINLINE const Key& _S_key(_Base_ptr x) { return static_cast<_Rb_tree_node<Value>*>(x)->_M_value_field.first; }
private:
    _Link_type _M_lower_bound(const Key& k) const;
};

template <class Key, class Value, class KeyOfValue, class Compare, class Alloc>
typename _Rb_tree<Key, Value, KeyOfValue, Compare, Alloc>::_Link_type _Rb_tree<Key, Value, KeyOfValue, Compare, Alloc>::_M_lower_bound(const Key& k) const
{
    _Base_ptr y = _M_header;                        // last node which is not less than k
    _Base_ptr x = _M_root();                        // current node
    while (x != 0)
        if (!_M_key_compare(_S_key(x), k))
            y = x, x = x->_M_left;
        else
            x = x->_M_right;
    return static_cast<_Link_type>(y);
}

typedef pair<const CCharString, EGameAction> _MapValue;
typedef _Rb_tree<CCharString, _MapValue, _Select1st<_MapValue>, less<CCharString>, allocator<_MapValue> > _MapTree;
template _MapTree::_Link_type _MapTree::_M_lower_bound(const CCharString& k) const;
}
