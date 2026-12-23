// std::sort_heap(SSymbolEntry* first, SSymbolEntry* last, CCompareString comp) -- SGI sort_heap over the symbol map's (CCharString, CSymbolMap::CSymbolInfo) vector map: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@0V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7950, length 115 bytes, `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<float,CCharString>*,CKeyPairCompareLess<float,CCharString>>` is
// propagated over the byte-identical skeleton. The callee 0x009E7060 (manifest `_Pop_heap_0<pair<CCharString,
// CSymbolMap::CSymbolInfo>*,...>`) is the SGI `__pop_heap` of that 16-byte pair, and the inline copy here is
// exactly it: Ego_r.pdb CSymbolInfo (12 bytes) = GroupName, EntryName (CCharString), Val (long); the map is
// CSymbolMap::SLONGMap, a CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo>> (empty comparator).
// Callees: __pop_heap @ 0x009E7060 (out of line, __fastcall), CCharString copy constructor @ 0x0099EC30 (x3).
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline (16-byte stride: `and -16 ; cmp 16`). The value copy in the argument area is the implicit
// pair copy: the key string, then CSymbolInfo's implicit copy through its own address (`add edi,4`: two string
// copies and the Val dword).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TElem;
typedef CCompareString<CSymbolMap::CSymbolInfo> TLess;
template void __fastcall std::sort_heap(TElem*, TElem*, TLess);
