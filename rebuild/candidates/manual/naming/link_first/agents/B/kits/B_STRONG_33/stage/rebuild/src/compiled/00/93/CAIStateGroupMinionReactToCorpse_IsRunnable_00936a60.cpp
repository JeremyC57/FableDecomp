// CAIStateGroup_MinionReactToCorpse::IsRunnable() -- find the nearest dead creature, latch it, and react when it is
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToCorpse@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00936A60, length 304 bytes (+ int3 padding).
// Callees: the physics-position accessor @ 0x006A4D00, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
// CThingSearchTools::GetPBestLeafThing<CThingFilter_None, CThingCompare_Nearest, CThingDeadCreature> @ 0x00936950,
// CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0128B080), CVectorMap::LowerBound @ 0x0040F020
// (0x40 = bit 0 of +0x28, entry form), AreThingsAllies @ 0x0076D4F0 (__fastcall), CThing::GetPosition @ 0x004C73D0,
// the creature's look test (const C3DVector&, bool) @ 0x00665260 (manifest label propagated).
// Shape: the dead creature is zeroed up front and filled through the out slot; the empty CThingFilter_None is one
// frame byte; the final call's bool is returned directly.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISPOSINFOV
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGDEADCREATURE_KILLER_PASS26
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD
#define FABLE_RETAIL_CAISTATEGROUPBASE_CAIFILTERBASE_RESTORE_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHINGDEADCREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGDEADCREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_DISTANCE_PASS26
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMessageEventDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingDeadCreature.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxI.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CTCDiscovery.h"
#include "engine/CTCTalk.h"
#include "engine/CAIStateGroup_MinionReactToCorpse.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureAction_OrderSecuritySweep.h"
#include "engine/ThingAlive.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CTCEnemy.h"

bool CAIStateGroup_MinionReactToCorpse::IsRunnable()
{
    CThingDeadCreature* pdead_thing = 0;
    if (PeekThingSearchTools().GetPBestLeafThing(CThingFilter_None(), CThingCompare_Nearest(GetCreature().PeekPos()), &pdead_thing)) {
        PDeadThing = CIntelligentPointer<CThingDeadCreature>(pdead_thing);
        if (IS_THING_ALIVE(PDeadThing)) {
            CTCDiscovery* ptc_discovery;
            if (PDeadThing->GetTC(&ptc_discovery) && !ptc_discovery->IsDiscovered()) {
                if (CTCEnemy::AreThingsAllies(GetCreature(), *PDeadThing.Get()))
                    return GetCreature().IsPosInFOV(PDeadThing->GetPos(), true);
            }
        }
    }
    return false;
}
