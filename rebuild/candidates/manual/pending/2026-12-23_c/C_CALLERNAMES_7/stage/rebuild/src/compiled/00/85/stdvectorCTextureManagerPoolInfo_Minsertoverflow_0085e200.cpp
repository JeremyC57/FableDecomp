// std::vector<CTextureManagerPoolInfo>::_M_insert_overflow(pointer position, const CTextureManagerPoolInfo& x, const __false_type&, size_type fill_len, bool atend) -- STLport regrowth: allocate max(2*size, size+fill_len) 20-byte pool records, copy the head, fill_len copies of x and (unless at the end) the tail, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCMapwhoLevelInfo@NThingMap@@V?$allocator@VCMapwhoLevelInfo@NThingMap@@@std@@@std@@IAEXPAVCMapwhoLevelInfo@NThingMap@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085E200, 227 bytes (+13 int3 padding), thiscall, `ret 14h`, no EH frame.
// Identity: the manifest's "std::vector::Reallocate_element" is descriptive. The 20-byte element is the
//   CTextureManagerPoolInfo of the landed __uninitialized_fill_n 0x0085D7A0 (Ego_r.pdb: Width, Height, PixelFormat,
//   UseMipmaps, Count; the retail memberwise copy moves UseMipmaps as a whole word); __uninitialized_copy 0x0085DB50 is
//   its landed placement copy; the only caller 0x0085E6A6 is the landed _M_fill_insert 0x0085E570 of the same vector.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(first, last, result, const __false_type&) 0x0085DB50,
//   __uninitialized_fill_n(first, n, x, const __false_type&) 0x0085D7A0 (both `__fastcall`, the tag by reference),
//   free 0x00BFEA14.
// Shape: STLport 4.6 vector.c `_M_insert_overflow(.., const __false_type&, ..)` verbatim, as the 8-byte sibling
//   0x005E29D0: `len = old_size + (max)(old_size, fill_len)` through references (old_size homed in the `push ecx` word,
//   the 20-byte size as `imul 66666667h`), the fill_len == 1 copy inline (placement-new null test + the user memberwise
//   copy through edx/ecx), `_M_clear()` (the element's destructor is trivial, so the __false_type destroy loop folds
//   away and only the null-tested free remains) and `_M_set`. The tag-taking callees get the address of the LIVE
//   `atend` slot: same-TU noinline stand-ins that never touch the tag.
// Same-TU stand-ins for 0x0085DB50 / 0x0085D7A0 (their own landed rows), kept out of line.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template void std::vector<TLevelInfo>::_M_insert_overflow(TLevelInfo*, const TLevelInfo&, const std::__false_type&, unsigned int, bool);
