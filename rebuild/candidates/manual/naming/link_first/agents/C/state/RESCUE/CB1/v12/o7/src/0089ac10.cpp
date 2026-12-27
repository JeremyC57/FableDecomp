// CGameScriptInterface::MsgOnLevelLoaded(std::list<CCharString>&) const -- the script names of the levels loaded since the last message frame; whether there are any
// Leaf: ?MsgOnLevelLoaded@CGameScriptInterface@@UBE_NAAV?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089AC10, slot 18 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FOREACH
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

// The callback of the template argument (Ego_r.pdb / FableWin.pdb, struct): the world and the list of names.
struct CGameScriptInterface_MsgOnLevelLoaded_Callback {
    const CWorld& World;
    std::list<CCharString>& LevelNames;
    CGameScriptInterface_MsgOnLevelLoaded_Callback(const CWorld& world, std::list<CCharString>& names) : World(world), LevelNames(names) {}
    void operator()(const CMessageEvent& message) const;
};

bool CGameScriptInterface::MsgOnLevelLoaded(std::list<CCharString>& levels) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CWorld* world = World;
    world->GetMessageEventManager().ForEachMessage(
        CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_LEVEL_LOADED), CMessageEventFilter_OccuredBetween(first, last)),
        CGameScriptInterface_MsgOnLevelLoaded_Callback(*world, levels));
    return levels.begin() != levels.end();
}
