// NF35 (2026-11-16): renamed to the Ego_r.pdb + FableWin.pdb private spelling with the nested EDragonState result (was QAEJXZ).
// Leaf: ?ChooseHoverOrStrafeState@CAIStateGroup_JackDragon@@AAE?AW4EDragonState@1@XZ
// CAIStateGroup_JackDragon::ChooseHoverOrStrafeState() -- hover (state 2) when the enemy is within the dragon
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Grade: RELOCATION_MATCH -- the stored XY delta is a 12-byte local (z never written), giving retail's sub esp,0x10 frame.
// def's hover range of the landing marker in the XY plane, else strafe (state 4).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094FFF0, length 167 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PEnemy +0x14, PLandedMarker +0x1c; engine header
// CAIStateGroup_JackDragon.h names), CThing::GetPosition @ 0x004C73D0 (twice), CDefClassBase::GetSubDef
// @ 0x008E3300 on the creature's def (+0x70), the def's virtual slot 1 (+4) on the last release.
// Shape: the enemy pointer first (ebx), the landed position before the enemy position; the 2D delta is a named
// aggregate stored to the frame across the def call; a zeroed CDefPointer local filled by GetSubDef and released
// on both returns (VC drops the null test after the dereference); GetSubDef<CJackDragonDef> is compiled in this
// TU above the caller under auto_inline(off) so the def pointer stays register-held; `sqrt(len2) < HoverRange`.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x008E3300 is called under the home row's own name.
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CJACKDRAGONDEF
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CJackDragonDef.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/CJackDragonDef.h"
#include "engine/CDefinitionManager.h"

CAIStateGroup_JackDragon::EDragonState CAIStateGroup_JackDragon::ChooseHoverOrStrafeState()
{
    C3DVector offset = PEnemy->GetPos() - PLandedMarker->GetPos();
    CDefPointer<const CJackDragonDef> def;
    GetCreature().PeekBaseDef().GetSubDef(&def);
    if (offset.GetMagnitude2D() < def->StrafeTriggerDistance)
        return DRAGON_STATE_INTO_HOVER;
    return DRAGON_STATE_STRAFE;
}
