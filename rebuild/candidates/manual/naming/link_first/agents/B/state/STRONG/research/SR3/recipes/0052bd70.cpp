// Leaf: ??$__destroy_aux@
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template void std::__destroy_aux<TElement*>(TElement*, TElement*, const std::__false_type&);
