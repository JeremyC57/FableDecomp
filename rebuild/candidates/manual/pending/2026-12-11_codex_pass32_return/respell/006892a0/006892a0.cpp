// Leaf: ??0?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@QAE@PBVCThingPlayerCreature@@@Z
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#include "engine/CThingPlayerCreature.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThingPlayerCreature>::CIntelligentPointer(const CThingPlayerCreature*);
