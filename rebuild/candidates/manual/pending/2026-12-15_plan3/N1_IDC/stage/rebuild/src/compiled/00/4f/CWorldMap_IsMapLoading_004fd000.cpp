// CWorldMap::IsMapLoading(long map) const -- the Loading flag of world map entry `map` (CMapInfo +0x27)
// Leaf: ?IsMapLoading@CWorldMap@@QBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FD000, 15 bytes (`ret 4`): Maps (+0x20, 0x48-byte CMapInfo entries), byte load at +0x27.
// Name (N1_IDC): Ego_r.pdb CMapInfo +39 Loading; Ego_r world_map.obj proc 78 IsMapLoading after 77 SetMapAsLoading (0x004FCFE0), the
//   retail order; FableWin's CGameScriptInterface::IsLevelLoaded (the landed caller 0x0088E2A0) calls ?IsMapLoading@CWorldMap@@QBE_NJ@Z.
//   The landed self was the stand-in ?IsMapLoadedOnPlayerProximity@S@@QAEDH@Z; IsMapLoadedOnPlayerProximity reads +0x28 and is
//   retail 0x004FCF60 (Ego_r proc 73).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_ISMAPLOADING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

bool CWorldMap::IsMapLoading(long map) const
{
    return Maps[map].Loading;
}
