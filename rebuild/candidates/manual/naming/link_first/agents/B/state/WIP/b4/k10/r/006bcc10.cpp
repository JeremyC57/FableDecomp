// std::__find<const long*, long>(first, last, value, const random_access_iterator_tag&) -- STLport 4.6 _algobase.c, four compares a trip.
// Leaf: ??$__find@PBJJ@std@@YIPBJPBJ0ABJABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BCC10, 112 bytes, __fastcall, /O2.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
namespace std { template const long* FABLE_FASTCALL __find<const long*,long>(const long*,const long*,const long&,const random_access_iterator_tag&); }
