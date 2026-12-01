// CWorldMap::PostLoadInitialise(long map) -- initialise the cached volumes of the freshly loaded map (Maps[map].PMap)
// Leaf: ?PostLoadInitialise@CWorldMap@@QAEXJ@Z
// wfn1 WN1A (2026-12-01): ported onto engine/CWorldMap.h (FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29: Ego_r.pdb / FableWin.pdb
//   ?PostLoadInitialise@CWorldMap@@QAEXJ@Z, the spelling the landed caller 0x006C2170 binds here; was the made-up free
//   ?ConsVal_ParticleMorphs@@YIXPAUObj@@HH@Z over a local Obj / Entry model, its catalog label a propagated std::_Cons_val name). The
//   callee 0x00821850 is the protected Ego_r.pdb ?InitCachedVolumes@CMap@@IAEXXZ (engine/CMap.h FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26,
//   CWorldMap a friend of CMap per FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND), was the free ?sub_821850@@YIXPAX@Z. Maps is CArray<CMapInfo>
//   (+0x20, 0x48-byte entries) and CMapInfo::PMap the CCountedPointer<CMap> at +0x10, the two loads the stand-in modelled.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_TYPED_SAVE                         // CWorld::GetCurrentWorldName (PASS29) reads the typed CurrentWorldName
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED                          // CWorld TYPED_SAVE: SaveGameMarkerPos at +0x141
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"
#include "engine/CMapInfo.h"
#include "engine/CMap.h"

void CWorldMap::PostLoadInitialise(long map)
{
    Maps[map].PMap->InitCachedVolumes();
}
