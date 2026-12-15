// CWorldMap::SetMapAsLoading(long map, bool loading) -- store the Loading flag of world map entry `map` (CMapInfo +0x27)
// Leaf: ?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FCFE0, 19 bytes (`ret 8`): Maps (+0x20, 0x48-byte CMapInfo entries), byte store at +0x27.
// Name (N1_IDC): Ego_r.pdb CMapInfo +39 Loading, +40 LoadedOnPlayerProximity; the retail world_map run 0x004FCF60 (+0x28 read) /
//   0x004FCF80 (+0x28 write) / 0x004FCFA0 SetLevelScriptName / 0x004FCFC0 GetLevelScriptName / 0x004FCFE0 (+0x27 write) /
//   0x004FD000 (+0x27 read) / 0x004FD020 PostLoadInitialise is Ego_r world_map.obj procs 73-79 (FableWin procs 308-317, same order).
//   The callers' FableWin bodies (CLevelLoader::CObject::OnAdd, Load) call ?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z. The landed self was
//   the made-up ?SetMapAsChanged@CEditWorldMap_Methods@@QAEXHD@Z; the real CEditWorldMap::SetMapAsChanged is another function
//   (Ego_r edit_world_map.obj proc 25).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

void CWorldMap::SetMapAsLoading(long map, bool loading)
{
    Maps[map].Loading = loading;
}
