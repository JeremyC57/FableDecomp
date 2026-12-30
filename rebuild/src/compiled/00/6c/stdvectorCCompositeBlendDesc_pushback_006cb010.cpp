// std::vector<CCompositeBlendDesc>::push_back(const CCompositeBlendDesc& x) -- STLport push_back of a composite blend: copy it to the end, or grow the buffer (size + max(size, 1)) and copy everything over
// Leaf: ?push_back@?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEXABVCCompositeBlendDesc@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CB010, length 179 bytes (+ int3 padding), thiscall `ret 4`. Callers:
// CTextureMorphs::AddBlend 0x006CA950 (landed; its model declares `void push_back(const CCompositeBlendDesc&); //
// 0x006CB010`) and CEngineInternalPrimitive::RebuildDecals 0x0070A570. The manifest label
// "CCompositeBlendDesc_VectorGrow" is descriptive.
// Callees: CCompositeBlendDesc copy constructor @ 0x005BA48A (out of line, both arms), malloc @ 0x00BFEA0E, STLport
// __uninitialized_copy(first, last, result, const __false_type&) @ 0x006CAC20 (`__fastcall`, landed), free @ 0x00BFEA14.
// Layout: CCompositeBlendDesc (Ego_r.pdb, 16 bytes: TextureIndex, BlendType, DiffuseColour, SpecularColour); STLport
// vector {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x verbatim -- push_back with _M_insert_overflow(_M_finish, x, __false_type(), 1, true) inlined: the
// fill length 1 and the old size are homed in the two frame words for `(max)(old_size, fill_len)` by reference, the
// `fill_len == 1` and `!atend` tests fold away, the trivially destructible _M_clear is the null-tested free, and
// _M_set stores end, start, finish. The empty tag has a user constructor and the out-of-line copy loop's body sits in
// the TU (noinline, under auto_inline(off)) so VC7.1 homes the tag over the live `x` argument slot (`lea edx,[esp+1Ch]`).
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
// Inline-budget: noinline (switch FABLE_STLP_OUTOFLINE_UNINIT_COPY) -- __uninitialized_copy 0x006CAC20, called at 0x006CB083.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
// Inline-budget: noinline (switch FABLE_STLP_OUTOFLINE_UNINIT_FILL_N) -- __uninitialized_fill_n 0x006CACB0, called by the _M_insert_overflow copy;
//   without it that callee is a 132-byte __cdecl copy, which Fable.exe has nowhere.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"

template void std::vector<CCompositeBlendDesc>::push_back(const CCompositeBlendDesc&);
