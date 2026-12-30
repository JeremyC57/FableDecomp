// Leaf: ?Update@CAIStateGroup_PerformAction@@UAEXXZ
// CAIStateGroup_PerformAction::Update() -- scripted "perform action": while the perceived thing lives and the scratchpad says FaceHeroForAction, keep looking at it; then loop on the scratchpad's scripting state group (1: play the scratchpad's Action as a combat animation at the hero, 2: speak to the hero) while the action is still running; mark the group fired and terminate (state 0 terminates at once)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009352C0, length 572 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: the player-manager accessor @ 0x008FCF80, GetPMainPlayer @ 0x00449960, CPlayer::GetPControlledCreature @ 0x00487DC0,
// CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface 0x34 = CTCPerceiveThing, bit 20 of +0x24) and
// non-const @ 0x0040F020 (GetInterface 0xAA = CTCAIScratchpad, bit 10 of +0x34), CTCPerceiveThing::GetPerceivedThing
// @ 0x007446A0, CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 (by-value CIntelligentPointer<const
// CThing>, vtable 0x01237F1C, and CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), AIAction_LookAtThing
// @ 0x0097D6F0, Fired @ 0x009350C0, AIAction_SpeakToTarget @ 0x00980BD0, CCharString copy ctor @ 0x0099EC30 /
// ~CCharString @ 0x0099EAE0, CCreatureAction_PlayCombatAnimation ctor @ 0x008B7F80 / ~CCombatActionBase @ 0x0062E900,
// AIAction_PerformAction @ 0x0097D8B0, Terminate @ 0x008FCF40.
// Data: 1/72 (0.013888889f) look speed (immediate).
// Layout: all classes come from the shared headers.
// Shape: both lookups use the out-parameter GetInterface with the HasTC byte bound to a `const unsigned char&`; the
// perception lookup is PeekTC (const LowerBound); the misses read the never-written slots.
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
#define FABLE_RETAIL_CTCAISCRATCHPAD
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/ThingAlive.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_PerformAction.h"

void CAIStateGroup_PerformAction::Update()
{
    CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    CThingAICreature& creature = GetCreature();
    const CTCPerceiveThing* perceive;
    creature.PeekTC(TCI_PERCEIVE_THING, &perceive);
    CTCAIScratchpad* scratchpad;
    creature.GetTC(&scratchpad);
    if (IS_THING_ALIVE(perceive->GetPerceivedThing()) && scratchpad->FaceHeroForAction) {
        do {
            if (scratchpad->ScriptingStateGroup == 0) {
                Terminate();
                return;
            }
        } while (AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, perceive->GetPerceivedThing(), 11, 0.013888889f) == AI_ACTION_IN_PROGRESS
                && IS_THING_ALIVE(perceive->GetPerceivedThing()));
        Fired();
    }
    if (IS_THING_ALIVE(perceive->GetPerceivedThing()) && scratchpad->ScriptingStateGroup != 0) {
        for (;;) {
            EAIActionReturn result;
            if (scratchpad->ScriptingStateGroup == 0) {
                Terminate();
                return;
            }
            switch (scratchpad->ScriptingStateGroup) {
            case 1: {
                bool face = scratchpad->FaceHeroForAction;
                CCharString action(scratchpad->Action);
                result = AIAction_PerformAction(CCreatureAction_PlayCombatAnimation(GetCreature(), *hero, action, face));
                break;
            }
            case 2:
                result = AIAction_SpeakToTarget(ACTION_REPEAT_CALLBACK, &GetCreature(), hero, 0, true, 0x93, false);
                break;
            default:
                continue;
            }
            if (result == AI_ACTION_IN_PROGRESS)
                continue;
            break;
        }
    }
    Fired();
    Terminate();
}
