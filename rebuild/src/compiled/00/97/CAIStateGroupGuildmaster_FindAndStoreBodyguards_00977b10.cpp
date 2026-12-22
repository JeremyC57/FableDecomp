// CAIStateGroup_Guildmaster::FindAndStoreBodyguards() -- find the guild bodyguards within 55 units of the guildmaster and register each live one as a helper of his boss component
// Leaf: ?FindAndStoreBodyguards@CAIStateGroup_Guildmaster@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00977B10, 298 bytes (`ret`). Ego_r.pdb: ?FindAndStoreBodyguards@CAIStateGroup_Guildmaster@@IAEXXZ.
// Callees: CCharString(const char*, long) 0x0099EBF0 ("CREATURE_GUILDMASTER_BODYGUARD" 0x01285C70) / ~CCharString
// 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0 (`__fastcall`; the string argument of the following call is pushed
// first), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CThing::GetPos 0x004C73D0, __ftol2 0x00BFEA70,
// CAIStateGroupBase::PeekThingSearchTools() const 0x008FD000, CThingSearchTools::GetAllThingsInRoughArea<CThingAICreature,
// vector<CThingAICreature*>, CThingFilter_HasDefGlobalIndex>(const C2DBoxI&, const filter&, vector&) const 0x008E3EB0
// (Ego_r.pdb names this instantiation; its body tests the creature type bits and calls the filter 0x006A70B0),
// CVectorMap::LowerBound 0x0040F020 (inlined GetInterface 0xad), CTCBoss::SetHelperCreature(CThingAICreature&)
// 0x007AF310, free 0x00BFEA14 (the vector buffer).
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CTCBOSS_SETHELPER
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
class CTCMapwho;   // the default CTCMapwho.h path needs it before NThingMap::CMapwhoNode
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroup_Guildmaster.h"

void CAIStateGroup_Guildmaster::FindAndStoreBodyguards()
{
    std::vector<CThingAICreature*> guards;
    long guard_def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_GUILDMASTER_BODYGUARD");
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingAICreature>(C2DBoxI(GetCreature().GetPos().ToC2DCoordI(), 55),
        CThingFilter_HasDefGlobalIndex(guard_def_index), guards);
    CTCBoss* ptc_boss;
    GetCreature().GetTC(&ptc_boss);
    for (unsigned long i = 0; i < guards.size(); ++i) {
        if (IS_THING_ALIVE(guards[i]))
            ptc_boss->SetHelperCreature(*guards[i]);
    }
}
