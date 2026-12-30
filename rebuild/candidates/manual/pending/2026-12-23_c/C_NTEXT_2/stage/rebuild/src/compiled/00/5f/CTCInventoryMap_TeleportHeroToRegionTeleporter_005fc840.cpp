// CTCInventoryMap::TeleportHeroToRegionTeleporter(long region_index) const -- a living hero goes to the teleporter of the region, when there is one
// Leaf: ?TeleportHeroToRegionTeleporter@CTCInventoryMap@@QBEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FC840, 87 bytes, `ret 4`.
// Callees: CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
//   CTCBase::PeekWorldMap 0x00686D20, CWorldMap::GetRegion 0x004FC180, GetRegionTeleporter 0x005FBEA0, TeleportHeroToTeleporter 0x005FBD20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORT
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOGUILD
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOREGIONTELEPORTER
#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
void CTCInventoryMap::TeleportHeroToRegionTeleporter(long region_index) const
{
    const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead()) {
        CThing* teleporter = GetRegionTeleporter(PeekWorldMap().GetRegion(region_index));
        if (teleporter && !teleporter->IsDead())
            TeleportHeroToTeleporter(*teleporter);
    }
}
