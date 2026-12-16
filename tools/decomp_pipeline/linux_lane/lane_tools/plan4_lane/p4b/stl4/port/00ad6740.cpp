#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
void __cdecl operator delete(void* p);                  // 0x00BFE9BC

#include "engine/CCountedPointer.h"


namespace QuadricOptimiserInternals {
class CVertexPairContraction;
}

namespace std {
template CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction>& map<pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::operator[](const pair<long, long>&);
}
 // namespace std