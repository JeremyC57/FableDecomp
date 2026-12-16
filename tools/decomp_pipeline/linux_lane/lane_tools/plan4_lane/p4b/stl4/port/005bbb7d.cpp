#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
enum EClothingSuitPart { CLOTHING_SUIT_PART_0 };

namespace std {
template map<EClothingSuitPart, bool >::iterator map<EClothingSuitPart, bool >::insert(iterator, const value_type&);
}

