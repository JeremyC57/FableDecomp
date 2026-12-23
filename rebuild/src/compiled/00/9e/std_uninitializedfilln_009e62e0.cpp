// std::__uninitialized_fill_n(std::pair<CCharString, CSymbolMap::CSymbolInfo>*, unsigned int, const std::pair<..>&, const __false_type&)
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E62E0; one caller, 0x009E788C.
// Identity: the caller vector::_M_insert_overflow 0x009E77E0 binds this name; the element of CSymbolMap::SLONGMap.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "engine/CSymbolMap.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Element;
template Element* __fastcall std::__uninitialized_fill_n(Element*, unsigned int, const Element&, const std::__false_type&);
