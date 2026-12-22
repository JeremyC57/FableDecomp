// CAIStateGroup_Guildmaster::OnActivate() -- find the bodyguards, collect every "GuildmasterTeleportMarker" track thing within 55 units of the guildmaster as teleport markers, reset the will/teleport frames and make sure the creature is in mode 0x3b
// Leaf: ?OnActivate@CAIStateGroup_Guildmaster@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00977C40, length 436 bytes (+ int3 padding; `and esp,-8` frame for the 8-byte
// intelligent-pointer temporary).
// Callees: CAIStateGroup_Guildmaster::FindAndStoreBodyguards @ 0x00977B10, CCharString(const char*, long) @ 0x0099EBF0 / copy
// ctor @ 0x0099EC30 / ~CCharString @ 0x0099EAE0 ("GuildmasterTeleportMarker" @ 0x01298840), CThing::GetPos @ 0x004C73D0,
// __ftol2 @ 0x00BFEA70, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, the rough-area collector @ 0x00978250 (three
// arguments: box, filter, output vector; the manifest "GetPBestThingInRoughArea<HasTrackName, Nearest, CThingTrackNode>"
// is a BSim guess with five), CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 /
// dtor @ 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C), the member vector's _M_insert_overflow @ 0x004AC940,
// CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 = bit 17 of +0x24), CTCCreatureModeManager::HasMode
// @ 0x0073A8A0 / AddMode @ 0x0073AE10, the CRT free @ 0x00BFEA14 (the local vector's storage).
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_ONACTIVATE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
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
class CTCMapwho;   // the default CTCMapwho.h path needs it before NThingMap::CMapwhoNode
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_Guildmaster.h"

void CAIStateGroup_Guildmaster::OnActivate()
{
    FindAndStoreBodyguards();
    std::vector<CThing*> markers;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThing>(C2DBoxI(GetCreature().GetPos().ToC2DCoordI(), 55),
        CThingFilter_HasScriptName("GuildmasterTeleportMarker"), markers);
    unsigned long count = markers.size();
    for (unsigned long i = 0; i < count; ++i)
        TeleportMarkers.push_back(CIntelligentPointer<CThing>(markers[i]));
    LastWillFrame = 0;
    LastTeleportFrame = 0;
    CTCCreatureModeManager* ptc_mode_manager;
    GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &ptc_mode_manager);
    if (!ptc_mode_manager->IsModeActive(0x3b))
        ptc_mode_manager->AddMode(0x3b);
}
