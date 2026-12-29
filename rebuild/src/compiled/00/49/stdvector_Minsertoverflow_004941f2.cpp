// std::vector::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len, bool __atend) -- (vector<CSubtitleRenderer::CEmbeddedHighlight >) STLport growth insert: allocate size + max(size, fill_len), copy the head, construct fill_len copies of x, copy the tail unless atend, release the old block, adopt the new one
// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@IAEXPAVCEmbeddedHighlight@CSubtitleRenderer@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004941F2, 176 bytes (size-optimised TU with a frame pointer), thiscall, `ret 14h`.
// Identity (proven): std::vector<CSubtitleRenderer::CEmbeddedHighlight >::_M_insert_overflow (the non-POD overload); evidence: its fill_len == 1 constructor 0x00493617 copy-constructs exactly that layout (CWideString copy 0x0099B720 at +0, dwords +4 / +8 / +0x0C, the byte +0x10); its only caller is the push_back 0x004942C3, called by CSubtitleRenderer::ProcessEmbeddedHighlightTags 0x00491AD2 on the highlight vector (+0xC4, whose erase agent951 landed as vector<CSubtitleRenderer::CEmbeddedHighlight>::erase 0x004940AC)
// Label: the manifest's "CEmbeddedHighlight_Load" is a propagated / behavioural label (family J071: five 176-byte growth inserts, each its own element).
// Callees: allocator::allocate(n, const void* = 0) 0x00493503 (out of line on _M_end_of_storage), __uninitialized_copy(first, last,
//   result, const __false_type&) 0x004939BF (__fastcall, head and tail), the element copy constructor 0x00493617 (behind the placement
//   null test, fill_len == 1), __uninitialized_fill_n(first, n, x, const __false_type&) 0x004939EA (__fastcall), _M_clear() 0x004940E3.
// Shape: STLport 4.6 _vector.c `_M_insert_overflow` (non-POD, no EH) verbatim: `(max)` through its references, old size and then
//   new_finish in the frame. The constructor-less __false_type tags get no store and share the padding of the `atend` slot
//   ([ebp+1Bh]) because this TU compiles both callee bodies (STLport's loops, stlport/fable_containers.h) ahead of the growth insert.
// Element: CSubtitleRenderer::CEmbeddedHighlight (Ego_r.pdb 0x14 bytes)
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK   // the record is 0x14 bytes (Ego_r), not pack(1) 0x11
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
typedef CSubtitleRenderer::CEmbeddedHighlight TEntry;
extern template void std::vector<TEntry>::_M_clear();   // 0x004940E3, called
template void std::vector<TEntry>::_M_insert_overflow(TEntry*, const TEntry&, const std::__false_type&, unsigned int, bool);
