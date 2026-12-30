// CAIStateGroup_JackOfBladesStage1::IsRunnable() -- runnable while the boss is in phase 0: target the main
// Leaf: ?IsRunnable@CAIStateGroup_JackOfBladesStage1@@MAE_NXZ
// player's creature and set up the arena.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00972280, length 185 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, 0xad = CTCBoss, bit 13 of +0x34),
// CTCBoss::GetBossPhase @ 0x007AED10, the brain's player-manager accessor @ 0x008FCF90, CPlayerManager::GetMainPlayer
// @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor,
// this->SetupArena (virtual slot 14, +0x38).
// Shape: the boss lookup used unconditionally (miss path reads the never-written slot); the player chain null
// tested; `PTargetThing = player` through a frame temporary (vtable 0x0123E7D8)
// into the JackOfBlades base pointer at +0x24; `mov al,1` / shared `xor al,al`. The three stage bodies differ
// only in the phase constant (0 / 1 / 4).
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
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_OVERRIDES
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
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

bool CAIStateGroup_JackOfBladesStage1::IsRunnable()
{
    CTCBoss* boss;
    GetCreature().GetTC(&boss);
    if (boss->GetBossPhase() == 0) {
        CThingPlayerCreature* player = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (player) {
            PTargetThing = player;
            SetupArena();
            return true;
        }
    }
    return false;
}
