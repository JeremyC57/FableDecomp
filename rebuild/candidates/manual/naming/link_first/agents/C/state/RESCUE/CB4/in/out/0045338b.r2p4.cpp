// std::map<T_0045338b>::map() -- STLport map default constructor (Compare() and allocator() temporaries passed to _Rb_tree(comp, alloc) @ 0x00451876); kept as the landed by-value method shape returning this
// Leaf: ??0?$map@W4ECombatCreatureType@@JU?$less@W4ECombatCreatureType@@@std@@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CDisplayManager::CopyBackBufferToTexture @ 00/45/CDisplayManager_CopyBackBufferToTexture_0045338b.cpp: map/set default constructor: two empty temporaries (the Compare and the allocator) are built in one reused [ebp-1] slot and passed by reference to the two-argument tree constructor @ 0x00451876 (whose body is _Rb_tree(comp, alloc): _Rb_tree_base(alloc) then size = 0, head colour/parent cleared, left/right self-linked); the CDisplayManager::CopyBackBufferToTexture label is propagated nonsense (no display manager, no texture); key/value types not recoverable from the bytes
// CDisplayManager::CopyBackBufferToTexture @ 0x004df7ff
// __fastcall CTexture* (CDisplayManager*)
//
// The retail body forms two 1-byte stack temporaries in disjoint lifetimes
// (so both reuse the same [ebp-1] slot), takes the address of each, passes
// the pair to a __fastcall member helper (call 0x004dd12f), keeps `this` in a
// callee-saved register (esi) across the call, and returns `this` cast to
// CTexture*. VC7.1 emits two separate `lea eax,[ebp-1]` because the two temps
// are distinct source objects that happen to share the reused slot.

#pragma optimize("s", on)
enum ECombatCreatureType;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator { };
template <class _Tp> struct less { };
}
struct ListNodeOwner_00451876 { ListNodeOwner_00451876* ListNode_Init_G(unsigned long comp, unsigned long alloc); };   // 0x00451876, the _Rb_tree constructor
namespace std {
template <class _Key, class _Tp, class _Compare, class _Alloc> class map {
public:
    void*        _M_header;
    unsigned int _M_node_count;
    _Compare     _M_key_compare;
    map();
};
template <class _Key, class _Tp, class _Compare, class _Alloc> map<_Key, _Tp, _Compare, _Alloc>::map()
{
    char* p;
    char* q;
    { char a; p = &a; }
    { char b; q = &b; }
    ((ListNodeOwner_00451876*)this)->ListNode_Init_G((unsigned long)p, (unsigned long)q);
}
template map<ECombatCreatureType, long, less<ECombatCreatureType>, allocator<pair<const ECombatCreatureType, long> > >::map();
}
