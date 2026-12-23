// std::vector::_M_insert_overflow(CTCInventoryMap::CUIMiniMapMarker* position, const CUIMiniMapMarker& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD vector growth for mini-map markers: allocate old + max(old, n), copy the head, construct the n new copies, copy the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@IAEXPAVCUIMiniMapMarker@CTCInventoryMap@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006182F0, 304 bytes (299 without padding), thiscall `ret 14h`. Callers: the
//   MiniMapMarkers push_back sites in CTCInventoryMap (0x00603C14 .. 0x00605466), _M_fill_insert 0x00618860 and 0x00618D05.
// Callees: malloc 0x00BFEA0E (allocate), __uninitialized_copy(.., const __false_type&) 0x00613DD0 (twice),
//   CCharString copy ctor 0x0099EC30 (the fill_len == 1 _Construct, implicit marker copy inlined),
//   __uninitialized_fill_n(.., const __false_type&) 0x00613E30, ~CCharString 0x0099EAE0 (the inlined _Destroy loop of
//   _M_clear), free 0x00BFEA14 (deallocate).
// Label correction: the catalog "Vector_ReallocateForInsert" -- this is STLport 4.6 `_M_insert_overflow`.
// Model: PDB CTCInventoryMap::CUIMiniMapMarker (28 bytes) with the IMPLICIT copy constructor (inlined into _Construct here;
//   the 0x00618860 TU calls its out-of-line COMDAT 0x00612980) and implicit destructor.
// Shape: STLport 4.6 verbatim: const-reference `(max)` (`lea ecx,[esp+24h] / jb / lea ecx,[esp+10h]`), allocate =
//   `n ? malloc(n * 28) : 0`, _M_clear = inlined _Destroy loop + `if (_M_start) free(_M_start)`. Every `__false_type()`
//   temporary is homed in the atend argument slot although atend is read later (the empty tag is never written): the
//   two tag-taking helpers are same-TU noinline bodies (auto_inline off).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
typedef CTCInventoryMap::CUIMiniMapMarker TMarker;
template void std::vector<TMarker>::_M_insert_overflow(TMarker*, const TMarker&, const std::__false_type&, size_t, bool);
