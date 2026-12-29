// std::map<EClothingSuitPart, bool>::operator[]
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

template bool& std::map<EClothingSuitPart, bool>::operator[](const EClothingSuitPart&);
