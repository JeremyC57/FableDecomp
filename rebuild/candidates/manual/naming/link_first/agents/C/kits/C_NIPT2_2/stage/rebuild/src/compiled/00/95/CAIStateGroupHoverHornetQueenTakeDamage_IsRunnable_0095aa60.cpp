// CAIStateGroup_HoverHornetQueenTakeDamage::IsRunnable() -- target the main player's creature; runnable while the
// Leaf: ?IsRunnable@CAIStateGroup_HoverHornetQueenTakeDamage@@UAE_NXZ
// boss is in phase 3 or 6, a hit event was found and the queen's +0x1c8 bit 6 is clear.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095AA60, length 204 bytes (+ int3 padding). Vtable slot 11.
// Callees: the brain's player-manager accessor @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970,
// CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor, CVectorMap::LowerBound
// @ 0x0040F020 (inlined GetInterface, 0xad = bit 13 of +0x34), CTCBoss::GetBossPhase @ 0x007AED10,
// CAIStateGroup_HoverHornetQueenTakeDamage::FindHitEvent @ 0x0095A7D0.
// Shape: `PTargetThing = player` through a frame temporary (vtable 0x0123E7D8);
// the boss lookup used unconditionally (miss path reads the never-written slot); phase 3 / 6 tests then two
// early-out tests with `mov al,1` / shared `xor al,al`.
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
#define FABLE_RETAIL_CTHINGAICREATURE_ISIMMUNETOATTACK
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_FINDHITEVENT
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
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_HoverHornetQueenTakeDamage.h"

bool CAIStateGroup_HoverHornetQueenTakeDamage::IsRunnable()
{
    PTargetThing = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCBoss* boss;
    GetCreature().GetTC(&boss);
    long phase = boss->GetBossPhase();
    if (phase == 3 || phase == 6) {
        if (FindHitEvent() && !GetCreature().IsImmuneToAttack())
            return true;
    }
    return false;
}
