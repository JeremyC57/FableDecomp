// std::vector::_M_fill_insert(CTCInventoryMap::CUIMiniMapMarker* position, unsigned int n, const CUIMiniMapMarker& x) -- STLport insert of n copies of a mini-map marker: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXPAVCUIMiniMapMarker@CTCInventoryMap@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618860, 304 bytes (302 without padding), thiscall `ret 0Ch`. Callers: the
//   insert(pos, n, x) jmp thunk 0x00618F60 and resize(n, x) (`call` at 0x006190AD) of CTCInventoryMap::MiniMapMarkers.
// Callees: CUIMiniMapMarker copy constructor 0x00612980 (landed; x_copy), __uninitialized_copy(.., const __false_type&)
//   0x00613DD0, __copy_backward(.., const random_access_iterator_tag&, int*) 0x00613390, fill 0x00613180,
//   __uninitialized_fill_n(.., const __false_type&) 0x00613E30 (all `__fastcall`, COMDAT-folded with other 28-byte
//   element types, hence their propagated labels), _M_insert_overflow 0x006182F0 (atend defaulted false: `push 0`),
//   ~CCharString 0x0099EAE0 (x_copy's inline destructor).
// Label correction: the catalog "Vector_InsertRange_MiniMapMarker" -- this is STLport 4.6 `_M_fill_insert`.
// Model: PDB CTCInventoryMap::CUIMiniMapMarker (28 bytes): Region, UIDefName (CCharString), Position (C2DVector),
//   DefNameLength, GraphicIndex, Angle; the copy constructor is the out-of-line 0x00612980, the destructor implicit.
// Shape: STLport 4.6 `_M_fill_insert` verbatim; the helpers are same-TU noinline bodies (auto_inline off) so VC7.1 homes
//   the empty tags and `old_finish - n` / `n - elems_after` in the dead n argument slot as retail does; the two
//   `fill(.., x_copy)` calls tail-merge into one block before x_copy's destructor.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
typedef CTCInventoryMap::CUIMiniMapMarker TMarker;
template void std::vector<TMarker>::_M_fill_insert(TMarker*, unsigned int, const TMarker&);
