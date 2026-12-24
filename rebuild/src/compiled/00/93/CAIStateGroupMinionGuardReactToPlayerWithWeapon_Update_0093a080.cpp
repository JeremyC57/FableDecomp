// CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Update() -- face the armed player; when another guard is already admonishing, keep watching until the player disarms; otherwise post a numbered warning, follow and watch the player for four seconds, and on the third warning declare the player a criminal
// Leaf: ?Update@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093A080, length 832 bytes (+ int3 padding), plain `ret`, frame 0xb8.
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90, IsPlayerCarryingWeapon
// @ 0x00939E70, IsAnotherGuardAdmonishingPlayer @ 0x00939D00, CheckForOtherGuardsNewWarning @ 0x00939D70, the own-warning
// removal RemoveMessageEventsAdded @ 0x00939DD0 (private; manifest "CheckAndRemove"), AIAction_LookAtThing @ 0x0097D6F0, AIAction_MoveToThingProximity
// @ 0x0097E380 (its pointer argument built by the out-of-line ctor @ 0x00930D20), CAIStateGroupBase::GetPThingWorld
// @ 0x008FCFA0 / GetPWorld @ 0x008FCFC0 / Terminate @ 0x008FCF40, CWorld::GetFrame @ 0x0049D870,
// CThingCreatureBase::PeekPos @ 0x006A4D00, CThing::PeekPos @ 0x004C73D0, CMessageEventManager::AddMessage
// @ 0x00687540, CCreatureAction_DeclarePlayerACriminal ctor @ 0x00910C30 / dtor @ 0x00910B20, AIAction_PerformActionAndWait
// @ 0x0097DB70.
// Shape: the admonishing watch loop is placed at the end; the frame window compare is unsigned. In IsWithinWarningTime
//         the world pointer is fetched into a local BEFORE CMainGameComponent::GetConstantFPS() is read (retail calls GetPThingWorld, then
//         loads the global into ebx; a frames-per-second local read first puts the load ahead of the call).
// Headers: the group, the pointers, the world, the message manager and the action are the shared headers. The converting constructor 0x00930D20 is
//   CIntelligentPointer<const CThing>(CIntelligentPointer<CThingPlayerCreature>&), out of line for the MoveToThingProximity argument and
//   expanded for the two AIAction_LookAtThing arguments, as in retail.
#define FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_UPDATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/CMessageEventManager.h"
#include "engine/CCreatureAction_DeclarePlayerACriminal.h"

FABLE_FORCEINLINE bool IsThingAlive(const CIntelligentPointer<CThingPlayerCreature>& thing) { return thing.Get() != 0 && !thing->IsDead(); }

void CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Update()
{
    if (IsThingAlive(Player) && IsPlayerCarryingWeapon()) {
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, Player, 0xf, 0.0027777f) != AI_ACTION_FINISHED)
            return;
        if (IsThingAlive(Player) && IsPlayerCarryingWeapon()) {
            if (!IsAnotherGuardAdmonishingPlayer()) {
                ++NumberOfTimesPlayerTold;
                CThingPlayerCreature* player = Player.Get();
                CThingAICreature* creature = &GetCreature();
                CMessageEventManager& manager = GetWorld().GetMessageEventManager();
                manager.AddMessage((EMessageEventType)0x1b, 300, creature->PeekPos(), creature, player, 0.0f, 0.0f, NumberOfTimesPlayerTold);
                bool justWarning = false;
                if (NumberOfTimesPlayerTold == 1 || NumberOfTimesPlayerTold == 2)
                    justWarning = true;
                FrameLastToldPlayer = PeekWorld().GetFrame();
                while (PeekWorld().GetFrame() - FrameLastToldPlayer < (unsigned long)(CMainGameComponent::GetConstantFPS() * 4)) {
                    if (!IsThingAlive(Player)) {
                        Terminate();
                        return;
                    }
                    if (!IsPlayerCarryingWeapon()) {
                        RemoveMessageEventsAdded();
                        Terminate();
                        return;
                    }
                    if ((Player->GetPos() - GetCreature().GetPos()).GetSquaredMagnitude() > 25.0f) {
                        bool arrived;
                        AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, Player, 5.0f, arrived, AI_MOVEMENT_RUNNING, true, false, true, true, 0.0f);
                    }
                    if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, Player, 0xf, 0.0027777f) != AI_ACTION_FINISHED)
                        return;
                }
                if (justWarning)
                    return;
                AIAction_PerformActionAndWait(CCreatureAction_DeclarePlayerACriminal(GetCreature(), *Player), false);
            } else {
                EAIActionReturn result;
                do {
                    result = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, Player, 0xf, 0.0027777f);
                    if (!IsThingAlive(Player) || !IsPlayerCarryingWeapon()) {
                        Terminate();
                        return;
                    }
                    CheckForOtherGuardsNewWarning();
                } while (result == AI_ACTION_IN_PROGRESS);
                return;
            }
        }
    }
    Terminate();
}