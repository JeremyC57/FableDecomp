// Forwarder to a member of the sub-object pointer at this+0x8. VC7.1 tail-calls
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0081e920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
