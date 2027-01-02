#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
class CThingGameObject;
typedef std::list<CThingGameObject*> TGameObjectList;
template size_t TGameObjectList::size() const;
