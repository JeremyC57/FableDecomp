#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
enum FRONTEND_SCREEN { FRONTEND_SCREEN_0 };
namespace NUISystem { class CComponent; }

template NUISystem::CComponent*& std::map<FRONTEND_SCREEN, NUISystem::CComponent* >::operator[](FRONTEND_SCREEN const&);