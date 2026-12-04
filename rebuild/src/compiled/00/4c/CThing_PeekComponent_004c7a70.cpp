// Leaf: ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER_THINGTYPEFLAGS
#include "engine/CThing.h"
#include "engine/CThingManager.h"

const CMainGameComponent& CThing::PeekComponent() const { return GetPCurrentThingManager()->PeekComponent(); }
