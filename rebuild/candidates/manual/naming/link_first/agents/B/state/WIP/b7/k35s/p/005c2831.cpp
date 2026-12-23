// std::vector<NInventory::CItem>::_M_fill_insert(iterator position, size_type n, const NInventory::CItem& x) -- STLport fill-insert of n copies of x at position: in place when the spare capacity suffices (shift the tail up, then fill), else through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXPAVCItem@NInventory@@IABV34@@Z
// Retail: Fable.exe @ 0x005C2831, 237 bytes, `ret 0Ch` (thiscall). Callers: vector::insert(pos, n, x) @ 0x005C2A09 (a tail
// `jmp`) and vector::resize(n, x) @ 0x005C2A13 (call 0x005C2A51). Catalog label "STL_VectorInsertRange" is descriptive.
// Callees (all the CItem instantiations of this TU): CItem copy ctor @ 0x005C08E6 (x_copy), __uninitialized_copy(first,
// last, result, const __false_type&) @ 0x005C0DF0, __copy_backward(first, last, result, const random_access_iterator_tag&,
// int*) @ 0x005C135E (this chunk's row), __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x005C0E1B,
// fill(first, last, x) @ 0x005C1121 (CItem::operator= @ 0x005C0C24 per element), ~CCountedPointer<CPerItemData> @ 0x005C04BF
// (x_copy's only non-trivial member: the implicit CItem destructor inlines to that one call on [ebp-0Ch]),
// _M_insert_overflow(pos, x, const __false_type&, n, false) @ 0x005C276C.
// Body: STLport 4.x _vector.c _M_fill_insert (`_Tp __x_copy = __x;` then the elems_after > n / else arms, each ending in fill).
// Layout: a local CItem model -- engine/CItem.h flattens the CCountedPointer member whose out-of-line destructor this body calls.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)
template void std::vector<NInventory::CItem>::_M_fill_insert(NInventory::CItem*, unsigned int, const NInventory::CItem&);
