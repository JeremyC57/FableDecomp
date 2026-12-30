// std::map<unsigned long, unsigned long>::map() -- STLport map default constructor (Compare() and allocator() temporaries passed to _Rb_tree(comp, alloc) @ 0x004301C9); kept as the landed by-value method shape returning this
// Leaf: ?map@map_T_0043024e@std@@QAEPAU12@XZ
// Renamed (fistp2, 2026-10-24) from CDisplayManager::CopyBackBufferToTexture @ 00/43/CDisplayManager_CopyBackBufferToTexture_0043024e.cpp: map/set default constructor: two empty temporaries (the Compare and the allocator) are built in one reused [ebp-1] slot and passed by reference to the two-argument tree constructor @ 0x004301C9 (whose body is _Rb_tree(comp, alloc): _Rb_tree_base(alloc) then size = 0, head colour/parent cleared, left/right self-linked); the CDisplayManager::CopyBackBufferToTexture label is propagated nonsense (no display manager, no texture); key/value types not recoverable from the bytes
#pragma optimize("s",on)
// CDisplayManager::CopyBackBufferToTexture @ 0x004df7ff
// __fastcall CTexture* (CDisplayManager*)
//
// The retail body forms two 1-byte stack temporaries in disjoint lifetimes
// (so both reuse the same [ebp-1] slot), takes the address of each, passes
// the pair to a __fastcall member helper (call 0x004dd12f), keeps `this` in a
// callee-saved register (esi) across the call, and returns `this` cast to
// CTexture*. VC7.1 emits two separate `lea eax,[ebp-1]` because the two temps
// are distinct source objects that happen to share the reused slot.


#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
typedef std::pair<const unsigned long, unsigned long> CEntry_;
typedef std::_Rb_tree<unsigned long, CEntry_, std::_Select1st<CEntry_>, std::less<unsigned long>, std::allocator<CEntry_> > CTree_;
namespace std {
template <> CTree_::_Rb_tree(const less<unsigned long>& compare, const allocator<CEntry_>& a);   // 0x004301C9
struct map_T_0043024e {
    map_T_0043024e* map();
};
}

std::map_T_0043024e* std::map_T_0043024e::map()
{
    char* p;
    char* q;
    { char a; p = &a; }
    { char b; q = &b; }
    ((CTree_*)this)->CTree_::_Rb_tree(*(less<unsigned long>*)p, *(allocator<CEntry_>*)q);
    return (map_T_0043024e*)this;
}