//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004fcfc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
