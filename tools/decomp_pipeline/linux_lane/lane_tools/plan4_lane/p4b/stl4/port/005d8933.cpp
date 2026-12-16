#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
template long& map<unsigned long, long >::operator[](unsigned long const&);
}
