// std::vector::_M_range_insert(pair* pos, pair* first, pair* last, const forward_iterator_tag&) -- (vector<pair<CCharString, CSymbolMap::CSymbolInfo> >) STLport vector insert(pos, first, last) of the symbol map's 16-byte entries: shift the tail in place when capacity allows, else reallocate to size + max(size, n), copy prefix, range and suffix, destroy and free the old block
// Leaf: ??$_M_range_insert@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$allocator@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@2@@std@@QAEXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@1@00ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E73F0, 412 bytes, thiscall `ret 10h` (pos, first, last, the tag reference).
//   Callers: the inline insert(pos, first, last) wrapper 0x009E78F8 (jmp), 0x009E7B34 and CArray<pair<CCharString,
//   CSymbolInfo> >::DeallocateUnusedMemory 0x009E7C70 (its source names this callee). The catalog label
//   "Vector_InsertRange" is descriptive.
// Callees: __uninitialized_copy(first, last, result, const __false_type&) @ 0x009E6270 (`__fastcall`, `ret 8`),
//   __copy_backward(.., const random_access_iterator_tag&, int*) @ 0x009E6410, __copy(.., const
//   random_access_iterator_tag&, int*) @ 0x009E6600, __destroy_aux(first, last, const __false_type&) @ 0x006FBCC0 (the
//   CCharString-pair range destroy shared with other 16-byte CCharString pairs), malloc @ 0x00BFEA0E, free @ 0x00BFEA14.
// Layout: STLport pair<CCharString, CSymbolMap::CSymbolInfo> = 16 bytes (`sar 4`); CSymbolInfo {GroupName, EntryName,
//   Val} from Ego_r.pdb. The element's copy, assignment and destructor are out of line.
// Shape: STLport 4.6 `_M_range_insert(pos, first, last, const forward_iterator_tag&)` of stlport/fable_containers.h. The switches keep the
//   helpers that retail calls out of line with their bodies visible (as the landed 0x006FC950), so VC7.1 homes every tag temporary on the
//   live `first` argument slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> SSymbolPair;
template void std::vector<SSymbolPair>::_M_range_insert<SSymbolPair*>(SSymbolPair*, SSymbolPair*, SSymbolPair*, const std::forward_iterator_tag&);
