// std::vector<CTexture>::_M_fill_insert(CTexture* pos, unsigned int n, const CTexture& x) -- STLport vector insert(pos, n, x): shift the tail in place when capacity allows, else grow through _M_insert_overflow
// Flags: /Gr
// Leaf: ?_M_fill_insert@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXPAVCTexture@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B5A0, 272 bytes, thiscall `ret 0Ch`. Callers: 0x0049B6F0 (jmp: the inline
//   insert(pos, n, x) / resize wrapper), 0x0049B748, 0x0049B841. The catalog label "Std_Vector_Insert_Range_CTexture" is
//   descriptive (a fill insert, not a range insert).
// Callees: CTexture copy constructor @ 0x009F9D00 (x_copy), ~CTexture @ 0x009F9F70, __uninitialized_copy @ 0x0049AD70,
//   __copy_backward_ptrs @ 0x0049B0F0 (__copy_backward inlined into it), fill @ 0x0049ADD0 (CTexture::operator=
//   @ 0x009FA1C0), uninitialized_fill_n @ 0x0049AE00 (the tag-less wrapper, __uninitialized_fill_n inlined),
//   _M_insert_overflow @ 0x0049B480 (this chunk).
// Shape: the `_M_fill_insert` of stlport/fable_containers.h (STLport 4.6). Every helper retail calls out of line is a
//   plain body of that header (no inline control: the compiler's own choice gives this row and the pick-any copy 0x0049B480 with one text), which lets VC7.1 home each `__false_type()` temporary in the dead
//   `n` argument slot (`lea eax,[esp+20h]`) and keep old_finish - n / n - elems_after there, as retail does. The else
//   branch calls the TAG-LESS `uninitialized_fill_n` (one stack argument, `ret 4`), exactly as the STLport source reads.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
template void std::vector<CTexture>::_M_fill_insert(CTexture*, unsigned int, const CTexture&);
