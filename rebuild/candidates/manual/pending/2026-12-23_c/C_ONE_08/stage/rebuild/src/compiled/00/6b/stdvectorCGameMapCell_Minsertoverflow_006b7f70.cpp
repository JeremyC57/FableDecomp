// std::vector<CGameMapCell>::_M_insert_overflow(CGameMapCell* position, const CGameMapCell& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport vector growth: reallocate, copy the head, insert fill_len copies of x, copy the tail, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCGameMapCell@@V?$allocator@VCGameMapCell@@@std@@@std@@IAEXPAVCGameMapCell@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7F70, 219 bytes (+ int3 padding), `ret 14h` (thiscall).
// Callers: one site, 0x006B817E (vector<CGameMapCell>::_M_fill_insert, the CGameMap::Clear / resize path).
// Callees: malloc @ 0x00BFEA0E, free @ 0x00BFEA14 (the STLport malloc allocator),
//   __uninitialized_copy<const CGameMapCell*, CGameMapCell*> @ 0x006B7BB0 (landed),
//   __uninitialized_fill_n<CGameMapCell*, unsigned, CGameMapCell> @ 0x006B7C10.
// Shape: STLport 4.5 `_M_insert_overflow(__position, __x, const __false_type&, __fill_len, __atend)`:
//   `__len = __old_size + max(__old_size, __fill_len)` (max by const reference: `lea ecx,[fill_len] ; jb ; lea
//   ecx,[old_size]` with old_size in the `push ecx` frame word), `allocate(__len)` = `len ? malloc(len * 7) : 0`, the head
//   copy, `if (__fill_len == 1) { _Construct(__new_finish, __x); ++__new_finish; } else __uninitialized_fill_n(..)`, the
//   tail copy unless `__atend`, `_M_clear()` (trivial destroy + `if (start) free(start)`) and `_M_set(..)`. The empty
//   `__false_type()` tag temporaries take the address of the `atend` argument slot (`lea ecx,[esp+28h]`) only when the
//   two tag-taking callees have same-TU `auto_inline(off)` bodies (GOTCHAS 0x4ADB50); declared-only callees add a second
//   frame word (`sub esp,8`).
// Label correction: the catalog `Vector_InsertN` is descriptive.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
class CGameMapCell { public:
    unsigned char AtmosThemes[3];                            // +0x0
    unsigned char AtmosBlends[2];                            // +0x3
    signed char   SoundTheme;                                // +0x5
    unsigned char Music;                                     // +0x6
};
template void std::vector<CGameMapCell>::_M_insert_overflow(CGameMapCell*, const CGameMapCell&, const std::__false_type&, unsigned int, bool);
