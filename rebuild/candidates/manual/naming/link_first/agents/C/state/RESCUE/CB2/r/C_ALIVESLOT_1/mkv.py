import os
V=os.path.dirname(os.path.abspath(__file__))+'/v/'
BASE='''CTHING_GETTC_EXPANDED CTHING_ORIGINAL_VTABLE BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE
CTHINGAICREATURE CTCBASE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN CINTELLIGENTPOINTER_FORCEINLINE_CTOR CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
CINTELLIGENTPOINTER_COMPARE_NULL_INT IS_THING_ALIVE CINTELLIGENTPOINTER_CONVERT_INLINE CINTELLIGENTPOINTER_COPY_OUTOFLINE CMESSAGEEVENT CMESSAGEEVENT_ORIGINATOR_ORIGINAL
CMESSAGEEVENTFILTERS CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR MINION_GOSSIP_PREDICATES_PASS29 MINION_SINGLE_TARGET_PREDICATE_PASS29 CMESSAGEEVENTFILTERS_PAYMENT CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_GETCREATURE
CAIBRAIN_GETCREATURE CWORLD CWORLD_MESSAGEEVENTMANAGER CWORLD_MESSAGEEVENTMANAGER_CONST'''.split()
INC='''fable_string.h engine/EMessageEventType.h engine/CThingAICreature.h engine/CAIStateGroupBase.h engine/CAIBrain.h engine/CMessageEvent.h engine/CMessageEventFilters.h
engine/CMessageEventManager.h engine/CFilter_Bind2.h engine/CWorld.h'''.split()
def w(n,defs,inc,body,drop=()):
    d=[x for x in BASE if x not in drop]+defs.split()
    open(V+n+'.cpp','w').write(''.join('#define FABLE_RETAIL_%s\n'%x for x in d)+''.join('#include "%s"\n'%x for x in INC+inc.split())+'\n'+body)
w('26b0','CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PEEK_PROTECTED CMESSAGEEVENTMANAGER_FINDRECENT CAISTATEGROUP_DRUNK_UPDATE_PASS27 CAISTATEGROUP_DRUNK_CTOR VT_CTCDRUNKENNESS',
 'engine/CAIStateGroup_Drunk.h engine/CTCDrunkenness.h','''bool CAIStateGroup_Drunk::IsStillValid() const
{
    const CMessageEvent* message = PeekWorld().GetMessageEventManager().FindMostRecentMessage(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PLAYER_INTERACTION), CMessageEventFilter_IsTargettedAtThing(GetCreature())));
    const CTCDrunkenness* ptc_drunkenness;
    static_cast<const CThing&>(GetCreature()).PeekTC(&ptc_drunkenness);
    return !message && ptc_drunkenness->IsDrunk();
}
''')
w('c5a0','CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PEEK_PROTECTED CMESSAGEEVENTMANAGER_FINDRECENT CAISTATEGROUP_GOTOBED CAISTATEGROUP_MINIONSLEEP CTCENTITYEVENTS CTCENTITYEVENTS_HASEVENTOFTYPE CTCCREATUREMODEMANAGER CMODEBASE_VIRTUALS CMODEBASE_ORIGINAL_GETTYPE_PASS26',
 'engine/CTCVillageMember.h engine/CTCCreatureModeManager.h engine/CTCEntityEvents.h engine/CAIStateGroup_MinionSleep.h engine/ThingAlive.h','''bool CAIStateGroup_MinionSleep::IsStillValid() const
{
    CTCVillageMember* ptc_village_member;
    GetCreature().GetTC(&ptc_village_member);
    if (ptc_village_member->GetPVillage()) {
        if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
                GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_ATTACK), CMessageEventFilter_IsTargettedAtThing(GetCreature()))))
            return false;
    }
    CTCCreatureModeManager* ptc_modes;
    GetCreature().GetTC(&ptc_modes);
    if (ptc_modes->GetCurrentMode().GetType() == NCreatureMode::MODE_SLEEP_BED) {
        const C3DVector& pos = GetCreature().GetPos();
        float dx = BedPos.X - pos.X;
        float dy = BedPos.Y - pos.Y;
        if ((float)sqrt(dy * dy + dx * dx) > 0.1f)
            return false;
    }
    const CThing& creature = GetCreature();
    const CTCEntityEvents* ptc_events;
    creature.PeekTC(&ptc_events);
    if (ptc_events->HasEventOfType(NEntityEvents::EVENT_DIED) || ptc_events->HasEventOfType(NEntityEvents::EVENT_HIT_BY))
        return false;
    return IS_THING_ALIVE(PBed);
}
''')
w('cdc0','CTHINGAICREATURE_HOMEBUILDING GUARD_FRAMEUPDATE_PASS29 CAISTATEGROUPBASE_GOTOBED_WORLD CMESSAGEEVENTMANAGER_FINDRECENT CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL CAISTATEGROUP_MINIONREACTTONOISE_NOISEPOSITION CTCPERCEIVETHING_SMELL CTCPERCEIVETHING_AWAREOFTHING CTCPERCEIVETHING_ISTHINGHEARD_INLINE',
 'engine/CThingBuilding.h engine/CTCPerceiveThing.h engine/CMainGameComponent.h engine/CAIStateGroup_MinionReactToNoise.h','''// FableWin.pdb ?GetHomeBuilding@CThingAICreature@@QBEPAVCThingBuilding@@XZ, inline in retail (declared in engine/CThingAICreature.h).
inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }

bool CAIStateGroup_MinionReactToNoise::IsRunnable()
{
    if (CWorld::GetFrame() > FrameOfLastInteraction + CMainGameComponent::GetConstantFPS() * 120.0f)
        return false;
    if (!InvestigatingNoise) {
        CTCPerceiveThing* ptc_perceive;
        GetCreature().GetTC(&ptc_perceive);
        const CThing* noise = ptc_perceive->GetPerceivedThing();
        if (noise) {
            const C3DVector& noise_pos = noise->GetPos();
            CThingBuilding* home = GetCreature().GetHomeBuilding();
            if (home) {
                CMessageEventManager& messages = GetWorld().GetMessageEventManager();
                if (!messages.FindMostRecentMessage(GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_DEALING_WITH_NOISE_IN_HOUSE),
                        CMessageEventFilter_IsTargettedAtThing(*GetCreature().GetHomeBuilding())))
                    && ptc_perceive->IsThingHeard() && home->IsPointInside(noise_pos)) {
                    NoisePosition = noise_pos;
                    messages.AddMessage(MESSAGE_EVENT_DEALING_WITH_NOISE_IN_HOUSE, (unsigned long)(CMainGameComponent::GetConstantFPS() * 2.0f), NoisePosition,
                        &GetCreature(), GetCreature().GetHomeBuilding(), 0.0f, 0.0f, 0);
                    InvestigatingNoise = true;
                    FoundNoiseMaker = false;
                }
            }
        }
    }
    return InvestigatingNoise;
}
''')
w('83a0','CDEFSTRINGTABLE CTHINGAICREATURE_STATTYPEFLAGS CINTELLIGENTPOINTER_DEREFERENCE CAISTATEGROUPBASE_GOTOBED_WORLD CAISTATEGROUPBASE_WAITMESSAGE CAISTATEGROUPBASE_WAITMESSAGE_BODY CAISTATEGROUP_TAVERNKEEPER CAISTATEGROUP_TAVERNKEEPER_GETPAYMENTREQUEST CAIBRAIN_SUSPENDABLE_BASE CAISTATEGROUPBASE_PEEK CAIBRAIN_CREATURE_REFERENCE CMESSAGEEVENTMANAGER_FINDRECENT_DECL CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE',
 'engine/CAIStateGroup_TavernKeeper.h','''bool CAIStateGroup_TavernKeeper::GetPaymentRequest()
{
    if (AIAction_WaitForMessageCallback(ACTION_REPEAT_CALLBACK,
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PAYMENT_REQUEST), CMessageEventFilter_IsTargettedAtThing(GetCreature())),
            &PaymentRequestMessage) == AI_ACTION_FINISHED) {
        PPayee = PaymentRequestMessage->GetPOriginator<CThingAICreature>();
        JugSlot = PaymentRequestMessage->ExtraData;
        return true;
    }
    return false;
}
''')
t=open(V+'83a0.cpp').read().replace('#include "engine/EMessageEventType.h"','#include "engine/EAIAction.h"\n#include "engine/EMessageEventType.h"\nclass CMessageEvent;',1); open(V+'83a0.cpp','w').write(t)
w('2600','CAIBRAIN_STATEGROUPTEXT CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PEEK_PROTECTED CMESSAGEEVENTMANAGER_FINDRECENT CAISTATEGROUP_DRUNK_UPDATE_PASS27 CAISTATEGROUP_DRUNK_CTOR VT_CTCDRUNKENNESS',
 'engine/CAIStateGroup_Drunk.h engine/CTCDrunkenness.h','''bool CAIStateGroup_Drunk::IsRunnable()
{
    if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PLAYER_INTERACTION), CMessageEventFilter_IsTargettedAtThing(GetCreature()))))
        return false;
    const CTCDrunkenness* ptc_drunkenness;
    return !PBrain->PeekCurrentStateGroupName()
        && static_cast<const CThing&>(GetCreature()).PeekTC(&ptc_drunkenness)
        && ptc_drunkenness->IsDrunk();
}
''')
w('9760','CDEFSTRINGTABLE CTHINGAICREATURE_STATTYPEFLAGS CAISTATEGROUPBASE_GOTOBED_WORLD CAISTATEGROUPBASE_WAITMESSAGE CAISTATEGROUPBASE_WAITMESSAGE_BODY CAIBRAIN_SUSPENDABLE_BASE CAISTATEGROUPBASE_PEEK CMESSAGEEVENTMANAGER_FINDRECENT_DECL',
 '','''// The body is the header's (FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY); the explicit instantiation emits this filter's COMDAT.
template EAIActionReturn CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat,const CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_IsTargettedAtThing>&,const CMessageEvent**);
''')
t=open(V+'9760.cpp').read().replace('#include "engine/EMessageEventType.h"','#include "engine/EAIAction.h"\n#include "engine/EMessageEventType.h"\nclass CMessageEvent;',1); open(V+'9760.cpp','w').write(t)
