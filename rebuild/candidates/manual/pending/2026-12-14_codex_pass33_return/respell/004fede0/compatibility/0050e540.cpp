// Flags: /O2 /Oy /W3
// Leaf: ??$__find@PAJJ@std@@YIPAJPAJ0ABJABUrandom_access_iterator_tag@0@@Z
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
namespace std { template long* FABLE_FASTCALL __find<long*,long>(long*,long*,const long&,const random_access_iterator_tag&); }
