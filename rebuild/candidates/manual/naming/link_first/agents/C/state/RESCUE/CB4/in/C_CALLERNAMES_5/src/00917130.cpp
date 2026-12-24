// CAIStateGroup_ThrowLogsOnFire::Update() -- collect the knothole logs, walk to and throw each onto the fire
// Leaf: Update
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00917130.
// Name fix (agentNF7 2026-11-10): the local CBaseIntelligentPointer stand-in replaced by the shared engine/CIntelligentPointer.h (Ego_r.pdb CBaseIntelligentPointer: GetPItem returns CBaseObject*, SetPItem takes CBaseObject*, virtual dtor), so the calls bind the PDB spellings.
// NF49 (round 7): the AI state-group base and the manager come from the shared headers (were local CAIStateGroupBase /
// CDefinitionManager models): the manager accessor 0x008FCFB0 is the protected const
// ?PeekDefinitionManager@CAIStateGroupBase@@IBEABVCGameDefinitionManager@@XZ (Ego_r.pdb / FableWin.pdb; engine/CAIStateGroupBase.h
// _MEMBERS + _PEEKDEFINITIONMANAGER + _PROTECTED), was a made-up GetPDefinitionManager returning CDefinitionManager*; the nested
// CAIFilterBase is the header's (_FILTER, which needs the _AIACTIONS forward enums); GetDefGlobalIndexFromName 0x009AD410 is
// engine/CDefinitionManager.h's const member, reached through CGameDefinitionManager.
// CIntelligentPointerThing = the shared CIntelligentPointer<CThing> (engine/CIntelligentPointer.h).
// Same-TU body of the STLport vector<const CCharString*>::_M_insert_overflow instantiation (tag unused).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PUTGOODSDOWN
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CTCEXCLUSIVEUSE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCrateStack.h"
#include "engine/CTCExclusiveUse.h"
#include "engine/CTCSolidToThing.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CCreatureAction_PutGoodsDown.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CAIStateGroup_MoveGoodsBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CAnimationEntry.h"
#include "engine/CThingObject.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CAIStateGroup_ThrowLogsOnFire.h"
namespace { extern CCharString LOG_DEF_NAME; }      // "OBJECT_KNOTHOLE_LOG_MOVEABLE"
namespace { extern CCharString PICK_UP_ANIM_NAME; }      // "ST_WORK_GET_CRATE"
namespace { extern CCharString HOLDING_LOG_ANIM_NAME; }      // "ST_HOLDING_CRATE"
namespace { extern CCharString PUT_LOG_IN_BONFIRE_ANIM_NAME; }      // "ST_WORK_PUT_CRATE"


void CAIStateGroup_ThrowLogsOnFire::Update()
{
    CThing* pile = GetPNearestFreeLogPile();
    if (pile == 0) {
        Terminate();
        return;
    }
    CThing* fire = GetPNearestBonfire();
    if (fire == 0) {
        Terminate();
        return;
    }
    const CTCCarrying* carrying;
    GetCreature().PeekTC(TCI_CARRYING, &carrying);
    if (carrying->GetThingInPrimarySlot() == 0) {
        PeekDefinitionManager().GetDefGlobalIndexFromName(LOG_DEF_NAME);
        GetCreature().GetAnimFromName(HOLDING_LOG_ANIM_NAME, 0);
        std::vector<const CCharString*> getAnims;
        getAnims.push_back(&PICK_UP_ANIM_NAME);
        bool failed = !FetchGoods(CIntelligentPointer<CThing>(pile), 3.5f, getAnims, CAIFilterBase(), 0);
        if (failed) {
            Terminate();
            return;
        }
    }
    {
        std::vector<const CCharString*> putAnims;
        putAnims.push_back(&PUT_LOG_IN_BONFIRE_ANIM_NAME);
        PlaceGoods(CIntelligentPointer<CThing>(fire), 4.0f, putAnims, CAIFilterBase(), 0);
        Terminate();
    }
}
