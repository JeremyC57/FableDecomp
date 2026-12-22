// std::vector<unsigned char>::vector(size_type n, const unsigned char& val, const allocator_type& a) -- STLport fill constructor: allocate n bytes and memset them to val
// Leaf: ??0?$vector@DV?$allocator@D@std@@@std@@QAE@IABDABV?$allocator@D@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567560, 101 bytes, thiscall `ret 0Ch` (n, &val, &allocator). Callers: the
//   scoreboard/transaction code at 0x0055F0B8, 0x0055F167, 0x00560BE3 (byte buffers). The catalog label
//   "Vector_Fill_Byte" is descriptive.
// Callees: malloc @ 0x00BFEA0E (allocator<unsigned char>::allocate, null for n == 0).
// Shape: STLport 4.x verbatim: `_Vector_base(n, a)` zeroes start/finish/end (the end-of-storage word through the
//   _STLP_alloc_proxy), allocates and sets the three words; the body is `_M_finish = uninitialized_fill_n(
//   _M_start, n, val)`, which for the POD byte type goes to STLport's one-byte `fill_n` -> `fill` ->
//   `memset(first, tmp, last - first)` specialisation (the /Oi intrinsic: byte replicated into eax, `rep stosd`
//   + `rep stosb`), returning first + n (n re-read from its stack slot).
// B_VECFILL_1 (2026-12-22): respelt from vector<unsigned char> to vector<char>: its three callers build a vector<char>. The vector<unsigned char> twin is 0x009D2A40. Compiled from the shared header.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_CHAR
#include "stlport/fable_containers.h"

template std::vector<char>::vector(unsigned int, const char&, const std::allocator<char>&);
