// Leaf: ??$__uninitialized_copy@
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
