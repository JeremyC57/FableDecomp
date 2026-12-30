// Leaf: ?Update@CAIStateGroup_JackDragon@@MAEXXZ
// CAIStateGroup_JackDragon::Update() -- target the main player's character, then until the enemy dies or the group stops: advance the boss phase when ready and run the current dragon state's handler; terminate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00952E80, length 380 bytes including the 24-byte jump table at 0x00952FE4.
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970,
//          CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary vtable
//          0x0123E7D8), CAIStateGroupBase::IsStopping @ 0x008FD010, the inlined STLport lower_bound of the interface map
//          (0xad = CTCBoss, bit 13 of +0x34), CTCBoss::IsReadyForPhaseChange @ 0x007AEE90 / IncrementBossPhase @ 0x007AED20,
//          the state handlers IntoGround @ 0x00951070, UpdateGround @ 0x00952890, IntoHover @ 0x00951D60, UpdateHover
//          @ 0x00951FB0, UpdateStrafe @ 0x00950CF0, IntoGroundSwoop @ 0x00951430, Terminate @ 0x008FCF40.
// Shape: `PEnemy = character` through a frame temporary; the boss pointer is
//          declared outside the loop and only written on a hit, so its never-written home (the temporary's slot) is
//          loaded into esi once before the loop; the six-state switch is a jump table whose default loops again.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCBOSS_EFFECTS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_UPDATESTRAFE_PASS26
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_UPDATEGROUND
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_INTOGROUND
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_INTOGROUND_PASS27
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CThingPlayerCreature.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCBoss.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_JackDragon::Update()
{
    PEnemy = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCBoss* boss;
    while (IS_THING_ALIVE(PEnemy) && !IsStopping()) {
        GetCreature().GetTC(&boss);
        if (boss->IsReadyForPhaseChange())
            boss->IncrementBossPhase();
        switch (CurrentState) {
        case 0: IntoGround(); break;
        case 1: UpdateGround(); break;
        case 2: IntoHover(); break;
        case 3: UpdateHover(); break;
        case 4: UpdateStrafe(); break;
        case 5: IntoGroundSwoop(); break;
        }
    }
    Terminate();
}
