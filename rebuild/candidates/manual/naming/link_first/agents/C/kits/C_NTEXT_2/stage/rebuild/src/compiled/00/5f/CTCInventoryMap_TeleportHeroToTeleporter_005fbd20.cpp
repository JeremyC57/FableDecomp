// CTCInventoryMap::TeleportHeroToTeleporter(CThing& teleporter) const -- a living hero goes through the teleporter
// Leaf: ?TeleportHeroToTeleporter@CTCInventoryMap@@QBEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FBD20, 98 bytes, `ret 4`.
// Callees: CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
//   the LowerBound of the interface map 0x0040F020 (GetTC<CTCTeleporter> is expanded), CTCTeleporter::TeleportHero 0x007DFCF0.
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
#define FABLE_RETAIL_CTCTELEPORTER_TELEPORTHERO
#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTeleporter.h"
void CTCInventoryMap::TeleportHeroToTeleporter(CThing& teleporter) const
{
    const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCTeleporter* tc_teleporter;
        if (teleporter.GetTC(&tc_teleporter))
            tc_teleporter->TeleportHero();
    }
}
