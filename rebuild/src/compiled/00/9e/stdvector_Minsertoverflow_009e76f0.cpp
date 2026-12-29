// std::vector::_M_insert_overflow(...) -- Grow storage and insert string-bearing records.
// Leaf: ?_M_insert_overflow@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@IAEXPAVCSymbolInfo@CSymbolMap@@ABV34@ABU__false_type@2@I_N@Z
// Identity: Own GetSymbolsFromGroupName009e5290 outputs CArray<CSymbolInfo>; original GroupName/EntryName/Val and class V. Helpers009e5fa0/009e5fe0/_M_clear009e7250.
// Layout: the element is CSymbolMap::CSymbolInfo of engine/CSymbolMap.h, 12 bytes; std::vector is the one of stlport/fable_containers.h.
// Inline-budget: noinline __uninitialized_copy / __uninitialized_fill_n -- Fable.exe calls 0x009E5FA0 and 0x009E5FE0 here, and puts the empty tag
//   in an argument slot (0x009E7727): the compiler does that only when it sees the two bodies; declared only, the row differs from its first instruction on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSymbolMap.h"
typedef CSymbolMap::CSymbolInfo Element;
// The STLport loops 0x009E5FA0 and 0x009E5FE0.
namespace std {
template<> inline __declspec(noinline) Element* FABLE_FASTCALL __uninitialized_copy(Element* first, Element* last, Element* result, const __false_type&) { Element* current = result; for (; first != last; ++first, ++current) _Construct(&*current, *first); return current; }
template<> inline __declspec(noinline) Element* FABLE_FASTCALL __uninitialized_fill_n(Element* first, unsigned int count, const Element& value, const __false_type&) { Element* current = first; for (; count > 0; --count, ++current) _Construct(&*current, value); return current; }
}
template void std::vector<Element>::_M_insert_overflow(Element*, const Element&, const std::__false_type&, unsigned int, bool);
