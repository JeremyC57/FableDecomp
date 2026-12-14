// Flags: /O2 /Oy /W3
// Leaf: ?GetNavigationLayerAt@CMap@@QBEJABVC3DVector@@@Z
#define FABLE_RETAIL_MAP_LAYER_QUERY_PASS33
#define FABLE_RETAIL_CMAP_NAVIGATIONLAYER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "engine/CMap.h"

long CMap::GetNavigationLayerAt(const C3DVector& position) const {
    return CachedVolumes->GetNavigationLayerAt(position);
}
