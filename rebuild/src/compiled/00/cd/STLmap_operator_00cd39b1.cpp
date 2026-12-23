// std::map<CCharString, EScriptActiveStatus>::operator[](const CCharString& k) -- STLport 4.6 _map.h (size TU): lower_bound, insert (k, 0) when absent, return the value
// Leaf: ??A?$map@VCCharString@@W4EScriptActiveStatus@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@4@@std@@QAEAAW4EScriptActiveStatus@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD39B1, 96 bytes, thiscall `ret 4`, frame-pointer size TU.
// Identity: only caller SetScriptActiveStatus 0x00CBFAB8 on the global map 0x0143E910, which binds this name. Byte twin of the landed 0x0042D131.
// Callees: _M_lower_bound @ 0x00CD2884 (node pointer in eax), less<CCharString>::operator() @ 0x0042AAB3 (landed; its
//   `this` is the key_comp() temporary homed in the high byte of the dead `k` slot), CCharString copy ctor @ 0x0099EC30
//   / dtor @ 0x0099EAE0, insert(iterator, const value_type&) @ 0x00CD367C (iterator built in its slot, result through
//   the dead `k` slot).
// Model (2026-12-22, kit B_TREE_BOUNDS_1): the shared string and map headers with the macro set of 0x0042D131; was a local map model on unsigned long.
// Pick-any: the file also emits a 39-byte copy of ??MCCharString@@QBE_NABV0@@Z, the inline operator< of fable_string.h, expanded at every use here. Unreached; identical to the copy in 0x0042D131 at HEAD. One old line of reloc_bindings.tsv (caller 0x009E5120) has the name at 0x009E6530, which is CCharString::FastCompare.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/EScriptActiveStatus.h"
#pragma optimize("s", on)

template EScriptActiveStatus& std::map<CCharString, EScriptActiveStatus>::operator[](const CCharString&);
