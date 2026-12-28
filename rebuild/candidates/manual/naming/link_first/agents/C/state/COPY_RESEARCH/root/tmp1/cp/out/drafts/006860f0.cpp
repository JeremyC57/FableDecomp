// std::vector<bool>::_M_fill_assign(size_type n, const bool& val) -- STLport fill assign of a byte vector: rebuild through a temporary when n exceeds the capacity, else overwrite in place and grow or erase the tail
// Leaf: ?_M_fill_assign@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006860F0, length 205 bytes (+ int3 padding), `ret 8` (thiscall: n, &val).
// Callers: 0x006821F9 (`assign(0x5C, true)` on the member vector at +0x3C) and the assign forwarder 0x006864E0 (`jmp`).
// Callees: vector(size_type n, const bool& val, const allocator_type& a) @ 0x00451583 (landed: the fill constructor of
//   the temporary), free @ 0x00BFEA14 (the temporary's destructor after the swap), memmove @ 0x00BFEAE6 (erase's
//   __copy_trivial).
// Label: catalog "std::vector_insert_value" is descriptive; the body is STLport 4.x `_M_fill_assign` verbatim:
//   `if (__n > capacity()) { vector __tmp(__n, __val, get_allocator()); __tmp.swap(*this); } else if (__n > size()) {
//   fill(begin(), end(), __val); _M_finish = uninitialized_fill_n(_M_finish, __n - size(), __val); } else
//   erase(fill_n(begin(), __n, __val), end());`
// Layout: retail STLport's vector<bool> is a plain byte vector (as the landed fill constructor 0x00451583 models it):
//   start, finish, and the end of storage in an _STLP_alloc_proxy over the empty allocator.
// Shape: the swap leaves only the old start live for the temporary's destructor (`if (_M_start) free(_M_start)`); the
//   fills re-read val through its reference every pass (a byte store may alias it); erase is `__copy_ptrs(last,
//   _M_finish, first, __true_type)` = `__copy_trivial` (`last == first ? result : memmove(...) + n`); the allocator
//   temporary handed to the constructor sits in the dead `&val` slot. The temporary's constructors (0x00451583 and its
//   _Vector_base 0x00450CCC) are visible and called: declaration-only, VC7.1 assumes they keep &__tmp and leaves
//   the three dead swap stores into the temporary (221v205).
// Model: stlport/fable_containers.h (assign / _M_fill_assign: FABLE_RETAIL_STLP_VECTOR_FILL_ASSIGN); was a private copy of the STLport
//   classes in this file. The copies of the size homes are size bodies.
// Inline-budget: noinline on vector<bool>(n, value, a) (FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33) -- retail calls 0x00451583 at
//   0x00686115; without it VC7.1 expands the constructor (200 v 205 bytes).
#define FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33
#define FABLE_RETAIL_STLP_VECTOR_FILL_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26   // _Vector_base<bool>(n, a) 0x00450CCC, erase 0x004676BB
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30          // vector<bool>(n, value, a) 0x00451583
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

template void std::vector<bool>::_M_fill_assign(unsigned int, const bool&);
