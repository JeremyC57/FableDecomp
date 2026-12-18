// CWorldMap::UnloadAllMapsExceptPlayerPos() -- unload every loaded map more than one map away from every player, posting a level-unloaded
//   message event for each
// Leaf: ?UnloadAllMapsExceptPlayerPos@CWorldMap@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FF390. Callees: GetMinPlayerDistanceFromMap 0x004FCB30, IsMapLoaded (vftable slot 10, +0x28),
//   CMessageEventManager::AddMessage 0x00687540 (on World +0x08 -> PMessageEventManager +0x60), UnloadLevel 0x004FEDE0.
// Name (P4A round 24, CWorldMap unit; was ?UnloadAllMapsExceptPlayerPos@CWorldMap_Methods@@QAEXXZ on a stand-in class with a slot view):
//   Ego_r.pdb (0x004D3190) / FableWin.pdb (0x01C8CCF0) ?UnloadAllMapsExceptPlayerPos@CWorldMap@@IAEXXZ (protected); the landed caller 0x00502500
//   binds that spelling here. Defined on the real class of engine/CWorldMap.h (FABLE_RETAIL_CWORLDMAP_UNLOADALLMAPSEXCEPTPLAYERPOS,
//   FABLE_RETAIL_CWORLDMAP_UNLOADLEVEL_DECL); the message event manager is engine/CWorld.h
//   (default branch) PMessageEventManager_Data, the Data word of CWorld::PMessageEventManager (+0x60).
// Shape: the loop bound is FableWin.pdb's inline ?GetNoMaps@CWorldMap@@QBEJXZ (a long, so the compare is signed); the distance is read before the IsMapLoaded test (retail calls GetMinPlayerDistanceFromMap first); the zero position is a named local.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_UNLOADALLMAPSEXCEPTPLAYERPOS
#define FABLE_RETAIL_CWORLDMAP_UNLOADLEVEL_DECL
#define FABLE_RETAIL_CWORLDMAP_GETNOMAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CMessageEventManager.h"
#include "engine/CWorld.h"
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"

void CWorldMap::UnloadAllMapsExceptPlayerPos()
{
    for (long i = 0; i < GetNoMaps(); ++i) {
        long distance = GetMinPlayerDistanceFromMap(i);
        if (IsMapLoaded(i) && distance > 1) {
            C3DVector pos;
            pos.X = 0.0f; pos.Y = 0.0f; pos.Z = 0.0f;
            CMessageEventManager* manager = World.PMessageEventManager_Data;
            manager->AddMessage(MESSAGE_EVENT_LEVEL_UNLOADED, 0x32, pos, 0, 0, 0.0f, 0.0f, i);
            UnloadLevel(i);
        }
    }
}
