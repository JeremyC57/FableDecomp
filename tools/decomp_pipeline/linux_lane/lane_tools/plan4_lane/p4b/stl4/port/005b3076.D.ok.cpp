#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; class CList; }
namespace std {
template NUISystem::CList*& map<NUISystem::CComponent*, NUISystem::CList* >::operator[](NUISystem::CComponent* const&);
}
