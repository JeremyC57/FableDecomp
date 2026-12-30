// CAIStateGroup_HoverHornetQueen::IsRunnable() -- pick the combat enemy (or, failing that, the main player's
// Leaf: ?IsRunnable@CAIStateGroup_HoverHornetQueen@@UAE_NXZ
// creature), adopt it as the target, register the queen and the target with the combat manager and set up the
// arena; runnable whenever a target exists.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095B5A0, length 222 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined GetInterface, type 8 = bit 8 of +0x20), the component's
// virtual slot 29 (+0x74) GetPBestEnemyCreatureForAttack, the brain's player-manager accessor @ 0x008FCF90 (PBrain->+0x20; manifest label
// CPixelShader::CountReferences propagated), CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature
// @ 0x00487DC0 (+0x2c pointer), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor, the brain world accessor
// @ 0x008FCFC0, CCombatManager::RegisterCombatant(CThingCreatureBase&, CThingCreatureBase&, bool) @ 0x006EDC50,
// CAIStateGroup_HoverHornetQueen::SetupArena @ 0x0095B3E0.
// Shape: the type-8 lookup result used unconditionally (miss path reads the never-written slot); the fallback
// chain only when that slot returns null; `PTargetThing = enemy` goes through a frame temporary (vtable 0x0123E7D8).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCTARGETINGAI
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_SETUPARENA
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CCombatManager.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_HoverHornetQueen.h"

bool CAIStateGroup_HoverHornetQueen::IsRunnable()
{
    const CTCTargetingBase* targeting;
    GetCreature().PeekTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    if (!enemy)
        enemy = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (enemy) {
        PTargetThing = enemy;
        GetWorld().GetCombatManager().RegisterCombatant(GetCreature(), *PTargetThing, true);
        SetupArena();
        return true;
    }
    return false;
}
