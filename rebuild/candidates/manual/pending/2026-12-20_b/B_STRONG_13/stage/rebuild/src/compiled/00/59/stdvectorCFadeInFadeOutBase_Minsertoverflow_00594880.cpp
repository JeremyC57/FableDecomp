// std::vector<CFadeInFadeOutBase >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@IAEXPAVCFadeInFadeOutBase@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594880, 183 bytes, `ret 14h`.
// Element: CFadeInFadeOutBase (0x1C bytes, Ego_r.pdb members) with an out-of-line copy ctor @ 0x00592D97 (landed);
// the vector is the CTCInventory-TU one resized at 0x00590EAF (resize(n) 0x00594DF4 -> resize(n, x) 0x00594CEE ->
// insert(pos, n, x) = _M_fill_insert 0x00594A73 (this chunk) -> here). Only caller 0x00594B40 (in _M_fill_insert).
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the inline allocate / `_M_clear` deallocate),
// __uninitialized_copy(first, last, result, const __false_type&) @ 0x00593851 and __uninitialized_fill_n(first, n, x,
// const __false_type&) @ 0x00592FD5 (both `/Gr` `__fastcall`, landed as UninitCopy/UninitFillN_CFadeInFadeOutBase).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "engine/CFadeInFadeOutBase.h"
#include "stlport/fable_containers.h"
template void std::vector<CFadeInFadeOutBase >::_M_insert_overflow(CFadeInFadeOutBase*, const CFadeInFadeOutBase&, const std::__false_type&, unsigned int, bool);
