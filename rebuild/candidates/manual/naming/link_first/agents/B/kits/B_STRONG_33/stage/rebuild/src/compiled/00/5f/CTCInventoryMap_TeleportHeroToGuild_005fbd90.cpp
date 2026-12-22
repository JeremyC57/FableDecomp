// CTCInventoryMap::TeleportHeroToGuild() const -- while the hero creature is alive, find the guild teleport marker among the world's teleporters and send the hero through it
// Leaf: ?TeleportHeroToGuild@CTCInventoryMap@@QBEXXZ
// Flags: /d2inlT65
// Inline-budget: /d2inlT65 (smallest; 64 gives 266v258) -- the list destructor: retail expands it at the normal exit and calls it at the
//   early return (0x005FBE85). The default budget expands both; 65 to 70 give the split. No pragma, plain source.
// Retail: 0x005FBD90, 272 bytes (+ int3), esp frame (speed TU).
// Callees: CTCBase::PeekPlayerManager() const 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960,
// CPlayer::PeekPControlledCreature 0x00487DD0, malloc 0x00BFEA0E (the STLport list head node), CTCBase::GetWorld
// 0x00686A70 (non-const twin of 0x00686A80), CThingSearchTools::GetAllLeafThings<CThingMarker, list<CThingMarker*>,
// CThingFilter_HasTC> 0x00617860,
// CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0
// (__fastcall), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, TeleportHeroToTeleporter 0x005FBD20
// (landed), the out-of-line list destructor 0x006153C0 (manifest "CGuiControlTreePane::SortTreeRecursively" is a
// propagated twin), free 0x00BFEA14.
// Shape: list<CThingMarker*> of every marker with a teleporter component (0xDD); the first whose def global index (short at
// +0x8C) equals the "HERO_GUILD_TELEPORT_MARKER" def gets the hero; the compare is taken into a bool before the
// string temporary dies (`sete bl`). The list dtor is inline at the normal exit and out of line at the early return.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORT
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOGUILD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCTeleporter.h"
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ThingAlive.h"

void CTCInventoryMap::TeleportHeroToGuild() const
{
    const CThingPlayerCreature* phero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (IS_THING_ALIVE(phero)) {
        std::list<CThingMarker*> markers;
        GetWorld().GetThingSearchTools().GetAllLeafThings<CThingMarker>(CThingFilter_HasTC(TCI_TELEPORTER), markers);
        for (std::list<CThingMarker*>::iterator it = markers.begin(); it != markers.end(); ++it) {
            CThingMarker* pmarker = *it;
            bool is_guild = pmarker->GetDefGlobalIndex() == CGameDefinitionManager::Get().GetDefGlobalIndexFromName("HERO_GUILD_TELEPORT_MARKER");
            if (is_guild) {
                TeleportHeroToTeleporter(*pmarker);
                return;
            }
        }
    }
}
