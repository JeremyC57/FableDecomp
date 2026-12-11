// Leaf: ?GetLevelScriptName@CWorldMap@@QBEABVCCharString@@J@Z
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LEVELSCRIPTNAME_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

const CCharString& CWorldMap::GetLevelScriptName(long map) const
{
    return Maps[map].LevelScriptName;
}
