// CLevelLoader::CObject::OnAdd(const CLevelLoader& loader) -- remember the level loader and mark every map this object occupies as loading in the world map
// Leaf: ?OnAdd@CObject@CLevelLoader@@QAEXABV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C20B0, 109 bytes (+ int3 padding; `ret 4`).
// Signature (FINDINGS chunk 386): Ego_r.pdb `?OnAdd@CObject@CLevelLoader@@QAEXABV2@@Z` -- the nested
//   CLevelLoader::CObject taking `const CLevelLoader&` (the landed model was a top-level CObject::OnAdd(CLevelLoader*));
//   bytes are the same (a reference is passed as its address).
// Callees: CWorldMap::SetMapAsLoading(long, bool) @ 0x004FCFE0 (Ego_r.pdb / FableWin.pdb `?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z`:
//   FableWin's OnAdd calls it; it stores CMapInfo +0x27 Loading) on the loader's world map at +0x1c (N1_IDC; was the made-up
//   CEditWorldMap::SetMapAsChanged binding).
// Layout (retail): Ego_r.pdb CLevelLoader::CObject = LoadableSections (set<CCharString>, 12 bytes in retail STLport) +0x0,
//   PLevelLoader +0xc (PDB +0x10), RegionLevelFiles (vector<CLevelFiles>, STLport start/finish/end) +0x10 (PDB +0x14),
//   CLevelFiles 28 bytes with LevelID first; CLevelLoader WorldMap at retail +0x1c (PDB +0x24: its ObjectList list is
//   4 bytes in retail, 12 in the PDB). Modelled with engine/CLevelLoader.h (retail opt-in) and engine/CWorldMap.h.
// Shape: `size()` is the signed pointer difference divided by 28 (`imul 92492493h`) re-evaluated every iteration and compared
//   unsigned; `operator[]` is `*(begin() + n)` (the index strength-reduced to a byte offset in ebx); the loader and its map are
//   re-read for every call.
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELLOADER_OBJECT_ONADD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CLevelLoader.h"
#include "engine/CWorldMap.h"

void CLevelLoader::CObject::OnAdd(const CLevelLoader& loader)
{
    PLevelLoader = const_cast<CLevelLoader*>(&loader);
    for (unsigned long i = 0; i < RegionLevelFiles.size(); ++i)
        PLevelLoader->WorldMap->SetMapAsLoading(RegionLevelFiles[i].LevelID, true);
}
