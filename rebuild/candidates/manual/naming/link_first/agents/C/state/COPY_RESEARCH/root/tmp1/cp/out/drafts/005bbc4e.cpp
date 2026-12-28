// std::map::operator[](const EClothingSuitPart& k) -- STLport subscript of map<EClothingSuitPart, bool> (size TU): lower_bound, insert (k, false) when absent, return the flag
// Leaf: ??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEAA_NABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBC4E, 69 bytes, __fastcall `ret 4`, frame-pointer size TU.
// Identity: four calls from CTCInventoryClothing vfunc 77 (0x005B76D1); the mapped value is a byte (`mov byte [ebp-4],0`),
//   the key an enum (signed `jge` compare). Ego_r.pdb's CTCInventoryClothing members are later-build maps of long.
// Callees: _M_lower_bound @ 0x005BACEC (node pointer in eax), insert(iterator, const value_type&) @ 0x005BBB7D (iterator
//   built in its slot, result through the dead `k` slot).
// Shape: the shared STLport 4.6 text (stlport/fable_map.h), like map<..>::operator[] 0x0047CB50: the whole chain insert 0x005BBB7D -> insert_unique(hint)
//   0x005BB85A -> insert_unique(v) 0x005BB2A8 / _M_insert 0x005BB220 -> _M_create_node 0x005BAF06 is visible, so VC7.1 sees that the pair's address is
//   not kept and stores its `false` after the hidden-result push (with insert or its callees only declared the byte store moves up).
// CompilerFlags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's _Construct inside _M_create_node: retail expands it (the flag of the _M_create_node rows).
// Inline-budget: noinline (_STLP_TREE_BOUNDS_OUTOFLINE) -- _M_lower_bound inside operator[]: this function calls 0x005BACEC.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// map<EClothingSuitPart, bool>::insert(iterator, const value_type&) 0x005BBB7D: the text of the shared header, kept a call.
// Inline-budget: __declspec(noinline) -- insert(iterator, ..), one site in operator[]: Fable.exe calls 0x005BBB7D there; /d2inlS20 would expand it (70 bytes for 69).
namespace std {
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
map<EClothingSuitPart, bool>::iterator map<EClothingSuitPart, bool>::insert(iterator position, const value_type& value)
{
    return _M_t.insert_unique(position, value);
}
}

template bool& std::map<EClothingSuitPart, bool>::operator[](const EClothingSuitPart&);
