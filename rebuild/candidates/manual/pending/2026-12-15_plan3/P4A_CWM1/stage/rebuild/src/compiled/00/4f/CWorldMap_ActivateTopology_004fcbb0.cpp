// CWorldMap::ActivateTopology(long map) -- mark the map's topology active: Maps[map].Activated = true
// Leaf: ?ActivateTopology@CWorldMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FCBB0: Maps (+0x20) start, map * 0x48, `mov byte [..+26h],1` (CMapInfo::Activated), `ret 4`.
// Name (P4A round 24, CWorldMap unit; was ?M@S@@QAEXH@Z on a padded stand-in S): Ego_r.pdb / FableWin.pdb ?ActivateTopology@CWorldMap@@QAEXJ@Z,
//   declared by engine/CWorldMap.h (FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29); the landed caller 0x006C2170 binds that spelling here.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

void CWorldMap::ActivateTopology(long map)
{
    Maps[map].Activated = true;
}
