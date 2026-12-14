#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#ifndef FABLE_TEST_MODEL_0068DD00
// CInputProcessUseEnvironment::ProcessInput() -- dispatch the requested carried, talk or world interaction.
// Leaf: ?ProcessInput@CInputProcessUseEnvironment@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: 0x0068DD00, 1471 bytes, thiscall.
// Flags: /GS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOT29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MAP_TABLE_QUERY
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSUSEENVIRONMENT_PASS24
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE
#define FABLE_RETAIL_CPROCESSEDINPUT_ADDEVENT
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS3
#define FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISUSABLE
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_NTARGETING_MELEE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CInputEvent.h"
#include "engine/EGameAction.h"
#include "engine/CInputProcessUseEnvironment.h"
#include "engine/CGameEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CTCActionUseReadable.h"
#include "engine/CTCActionUseScriptedHook.h"
#include "engine/ETargetingType.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NTargeting.h"
#include "engine/CTCHero.h"
#include "engine/CTCSoundPlayer.h"

#include "engine/CExpressionDef.h"
#include "engine/CTCExpression.h"
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
#include <string.h>
#pragma intrinsic(memcpy)
inline __declspec(noinline) void CGameEvent::AddData(long count,const void* bytes) {
    memcpy(Data+EndPos,bytes,count);
    EndPos+=static_cast<unsigned char>(count);
}

#endif
void CInputProcessUseEnvironment::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input)
{
    if (MyPlayer->IsSpellMode())
        return;

    CThingPlayerCreature* pplayer_creature = MyPlayer->GetPPlayerCharacter();
    if (!IsEventGameAction(GAME_ACTION_INTERACT, event))
        return;

    unsigned long activation_flags = IsEventButtonPressed(event) ? 1 : 0;
    activation_flags |= IsEventButtonHeld(event) ? 2 : 0;
    activation_flags |= IsEventButtonReleased(event) ? 4 : 0;
    if (!activation_flags)
        return;

    const CTCCarrying* ptc_carrying = 0;
    pplayer_creature->PeekTC(&ptc_carrying);
    const CThing* pcarried_thing = ptc_carrying->GetThingInPrimarySlot();
    if (IS_THING_ALIVE(pcarried_thing) && pcarried_thing->HasTC(TCI_CARRIED_ON_ACTION_USE)) {
        const CTCActionUseBase* ptc_use = 0;
        if (pcarried_thing->PeekTC(&ptc_use) &&
            (activation_flags & ptc_use->GetWhenToActivate()) && ptc_use->IsUsable()) {
            CGameEvent action(0x11);
            action.AddUHUGE(pplayer_creature->GetUniqueID());
            action.AddUHUGE(pcarried_thing->GetUniqueID());
            processed_input.AddGameEvent(action);
        }
    } else {
        const CTCTargetingBase* ptc_targeting = 0;
        pplayer_creature->PeekTC(&ptc_targeting);
        {
            CThing* ptarget = ptc_targeting->GetPTargetedThing();
            if (IS_THING_ALIVE(ptarget) &&
                NTargeting::IsThingVulnerableToMeleeStrikesFromThing(*ptarget, *pplayer_creature))
                return;
        }
        const CThing* ptalk_thing = 0;
        if (ptc_targeting->IsTargetedThingOfType(TARGETING_TALKABLE) &&
            ptc_targeting->IsTargetedThingInRange(TARGETING_TALKABLE))
            ptalk_thing = ptc_targeting->GetPTargetedThing();

        if (ptalk_thing) {
            if (activation_flags & 1) {
                const CTCExpression* ptc_expression = 0;
                if (ptalk_thing->PeekTC(&ptc_expression)) {
                    CGameEvent action(0x13);
                    processed_input.AddGameEvent(action);
                } else {
                    CGameEvent action(0x23);
                    action.AddUBYTE(0);
                    processed_input.AddGameEvent(action);
                }
            }
        } else {
            CThing* puse_thing = 0;
            if (ptc_targeting->IsTargetedThingOfType(TARGETING_USABLE) &&
                ptc_targeting->IsTargetedThingInRange(TARGETING_USABLE))
                puse_thing = ptc_targeting->GetPTargetedThing();

            if (IS_THING_ALIVE(puse_thing)) {
                bool use = false;
                const CTCActionUseBase* ptc_use = 0;
                if (puse_thing->PeekTC(&ptc_use) && ptc_use->IsUsable()) {
                    if (ptc_use->GetTutorialCategory()) {
                        CThingPlayerCreature* phero = World->PeekMyPlayer()->GetPControlledCreature();
                        if (IS_THING_ALIVE(phero)) {
                            CTCHero* ptc_hero = 0;
                            phero->GetTC(TCI_HERO, &ptc_hero);
                            if (ptc_hero && ptc_hero->GiveTutorialForCategory(ptc_use->GetTutorialCategory(), false)) {
                                processed_input.SetAsPerformedEvent();
                                return;
                            }
                        }
                    }
                    if (activation_flags & ptc_use->GetWhenToActivate())
                        use = true;
                }
                if (activation_flags & 1) {
                    const CTCActionUseScriptedHook* ptc_scripted_hook = 0;
                    if (puse_thing->PeekTC(&ptc_scripted_hook) && ptc_scripted_hook->IsUsable())
                        use = true;
                }
                if (use) {
                    CTCActionUseReadable* ptc_readable = 0;
                    if (puse_thing->GetTCOfLeafType(&ptc_readable) && ptc_readable->PeekDef().UseInfoDisplay)
                        use = false;
                }
                if (use && puse_thing->HasTC(TCI_HERO_GUIDE) && !World->IsMapTableToShowQuestCardsWhenUsed())
                    use = false;
                if (use) {
                    CGameEvent action(0x11);
                    action.AddUHUGE(pplayer_creature->GetUniqueID());
                    action.AddUHUGE(puse_thing->GetUniqueID());
                    processed_input.AddGameEvent(action);
                } else if (puse_thing->HasTC(TCI_DOOR) && (activation_flags & 1)) {
                    CTCSoundPlayer* ptc_sound_player = 0;
                    if (puse_thing->GetTC(&ptc_sound_player)) {
                        ptc_sound_player->PlayAttachedCriteria("DOOR_OPEN_FAIL", false, false, false, -1);
                        processed_input.SetAsPerformedEvent();
                    }
                }
            }
        }
    }
}
#ifndef FABLE_TEST_MODEL_0068DD00


#endif
