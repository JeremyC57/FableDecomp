// std::vector<unsigned char>::_M_insert_overflow(unsigned char* position, const unsigned char& x, const __true_type&, size_t fill_len, bool atend) -- STLport POD grow-and-insert: allocate size + max(size, n), copy the head, fill n bytes of x, copy the tail, free the old block
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485B6C, 132 bytes, `ret 14h`.
// Callees: malloc @ 0x00BFEA0E, __copy_trivial(first, last, result) @ 0x00405BA0 (`__fastcall` /Gr, memmove),
// fill(unsigned char*, unsigned char*, const unsigned char&) @ 0x0047CE40 (row of this chunk), free @ 0x00BFEA14.
// Shape: STLport 4.x `_M_insert_overflow` for a POD element, verbatim: `__len = __old_size + (max)(__old_size,
// __fill_len)` (const-reference max: the old size goes to the frame word for its address), allocate,
// `__new_finish = __copy_trivial(_M_start, position, new_start)`, `__new_finish = fill_n(new_finish, fill_len, x)`
// (the inline `unsigned char` overload: `fill(first, first + n, x); return first + n;`), the tail copy unless
// `atend`, the inline `_M_clear()` (trivial destroy + `if (p) free(p)`) and `_M_set`. VC7.1 homes new_start in
// the dead `fill_len` slot (`mov [ebp+14h],eax` / `and dword ptr [ebp+14h],0`). Frame-pointer size TU
// (`optimize("y", off)` + `("s", on)`), the inline helpers `__forceinline`.
// Label: the catalog's "vector_reallocate_with_padding"; callers are the landed _M_fill_insert 0x00485F3A (as
// its documented callee) and the push_back/insert paths at 0x009E98A9.. / 0x00A4F4C4.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00485b6c (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@EV?$allocator@E@std@@@std@@IAEXPAEABEABU__true_type@2@I_N@Z
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {template void vector<unsigned char>::_M_insert_overflow(iterator,const unsigned char&,const __true_type&,size_type,bool);}
