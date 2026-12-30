// CCombatActionBase::SetupCombatInterrupts() -- reads the strike-interrupt, reset-combo, movement-interrupt and strike-speed-variation events of the action's animation into the interrupt times / frame and their Has* flags
// Leaf: ?SetupCombatInterrupts@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00858A20, 665 bytes (+ int3 padding), plain `ret`.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0, CManager::GetEvents (virtual slot 0), AnimHasEvent 0x006F9720, GetEventTimeInSeconds 0x006F9790, the virtual GetAnimDelayTime (slot 6), CBaseIntelligentPointer::GetPItem
//   0x00A01B50, CDefClassBase::GetSubDef<CCreatureStatsDef> 0x00696130, CCharString's constructor 0x0099EBF0 / destructor 0x0099EAE0, _ftol 0x00BFEA70, free 0x00BFEA14.
// Data: CMainGameComponent::ConstantFPS 0x01375550, STRIKE_ACTION_FINISHED 0x013BAC88, STRIKE_EVENT_RESET_COMBO 0x013BAC74, COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT 0x013BACE0 (their initializers in both PDBs).
// Shape: the list of events is fetched and never read. A time scale of 1.0f leaves the four `*=` as plain copies and the movement frame's way through a float, as in Fable.exe.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER                // engine/CCreatureStatsDef.h's retail variant (on CSubDefClassBase)
#define FABLE_RETAIL_CCREATURESTATSDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_CTHINGBASEDEF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCombatActionBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/NAnimationEvents_CManager.h"

extern const CCharString STRIKE_ACTION_FINISHED;                         // 0x013BAC88 ("COMBT_ACTION_FINISHED")
extern const CCharString STRIKE_EVENT_RESET_COMBO;                       // 0x013BAC74 ("STRIKE_EVENT_RESET_COMBO")
extern const CCharString COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT;   // 0x013BACE0 ("ALLOW_MOVEMENT_INTERRUPT")

void CCombatActionBase::SetupCombatInterrupts()
{
    float framesPerSecond = (float)CMainGameComponent::GetConstantFPS();
    float timeScale = 1.0f;
    unsigned long animID = PAnimEntry->BankIndex;
    const NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    std::vector<std::pair<CCharString, float> > events;
    manager.GetEvents(animID, events);
    if (manager.AnimHasEvent(animID, STRIKE_ACTION_FINISHED)) {
        HasStrikeEventInterrupt = true;
        float eventTime = manager.GetEventTimeInSeconds(animID, STRIKE_ACTION_FINISHED);
        float totalTime = (TotalTime - GetAnimDelayTime()) / framesPerSecond;
        float speed = 1.0f;
        CDefPointer<const CCreatureStatsDef> stats;
        if (PCreature->PeekBaseDef().GetSubDef(&stats))
            speed = stats->Speed;
        StrikeEventInterruptTime = eventTime + (totalTime - eventTime) * (1.0f - speed) * 0.5f;
    }
    if (manager.AnimHasEvent(animID, STRIKE_EVENT_RESET_COMBO)) {
        HasStrikeEventResetCombo = true;
        StrikeEventResetComboTime = manager.GetEventTimeInSeconds(animID, STRIKE_EVENT_RESET_COMBO);
    }
    if (manager.AnimHasEvent(animID, COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT)) {
        HasMovementEventInterrupt = true;
        MovementEventInterruptFrame = (long)(manager.GetEventTimeInSeconds(animID, COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT) * framesPerSecond);
    }
    bool hasStart;
    {
        CCharString name("STRIKE_SPEED_VARIATION_START");
        hasStart = manager.AnimHasEvent(animID, name);
    }
    if (hasStart) {
        {
            CCharString name("STRIKE_SPEED_VARIATION_START");
            StrikeSpeedVariationStartTime = manager.GetEventTimeInSeconds(animID, name);
        }
        bool hasEnd;
        {
            CCharString name("STRIKE_SPEED_VARIATION_END");
            hasEnd = manager.AnimHasEvent(animID, name);
        }
        if (hasEnd) {
            CCharString name("STRIKE_SPEED_VARIATION_END");
            StrikeSpeedVariationEndTime = manager.GetEventTimeInSeconds(animID, name);
        } else {
            StrikeSpeedVariationStartTime = -1.0f;
            StrikeSpeedVariationEndTime = -1.0f;
        }
    }
    StrikeEventInterruptTime *= timeScale;
    StrikeEventResetComboTime *= timeScale;
    StrikeSpeedVariationStartTime *= timeScale;
    StrikeSpeedVariationEndTime *= timeScale;
    if (HasMovementEventInterrupt) {
        MovementEventInterruptFrame = (long)(MovementEventInterruptFrame * timeScale);
        MovementEventInterruptFrame += GetAnimDelayTime();
    }
}
