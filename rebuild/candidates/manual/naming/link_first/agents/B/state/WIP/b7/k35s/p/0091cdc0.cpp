// CAIStateGroup_MinionReactToNoise::IsRunnable() -- runnable when the creature has perceived a noise inside its home, or is still investigating one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091CDC0, length 384 bytes.
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ
// Callees: CWorld::GetFrame @ 0x0049D870, the inlined GetInterface 0x34 (CTCPerceiveThing, bit 20 of +0x24),
//          CTCPerceiveThing::GetPerceivedThing @ 0x007446A0, CThing::GetPos @ 0x004C73D0, CBaseIntelligentPointer::
//          GetPItem @ 0x00A01B50 (the creature's PHome +0x168), CAIStateGroupBase::GetWorld @ 0x008FCFC0,
//          CMessageEventFilter_IsTargettedAtThing ctor @ 0x006AF290, CMessageEventManager::FindMostRecentMessage<
//          CFilter_Bind2<...>> @ 0x008D46D0 / AddMessage @ 0x00687540 (world +0x60), CThingBuilding::IsPointInside
//          @ 0x0082D000, __ftol2 @ 0x00BFEA70.
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550, 120.0f @ 0x0128FF64.
// Shape: the frame-rate operand is read before the frame call (right operand first); the filter chain is
//          `IsOfType(0x1f) && IsTargettedAtThing(home)` bound by pointers; every exit returns InvestigatingNoise.
// Layout: engine/CAIStateGroup_MinionReactToNoise.h (NoisePosition +0x14, InvestigatingNoise +0x20, FoundNoiseMaker
//          +0x21, FrameOfLastInteraction +0x24); PBrain is the first dword at +0x04.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29            // filters IsOfType / IsOriginatedByThing: operator() declared only (0x006AF1C0 / 0x006AF200)
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29      // filter IsTargettedAtThing: operator() declared only (0x006AF1E0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_NOISEPOSITION
#define FABLE_RETAIL_CTCPERCEIVETHING_ISTHINGHEARD_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroup_MinionReactToNoise.h"
inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }
bool CAIStateGroup_MinionReactToNoise::IsRunnable()
{
    if ((float)CWorld::GetFrame() > (float)(CMainGameComponent::GetConstantFPS() * 120.0f + FrameOfLastInteraction))
        return false;
    if (!InvestigatingNoise) {
        CTCPerceiveThing* perceive;
        GetCreature().GetTC(&perceive);
        const CThing* noise = perceive->GetPerceivedThing();
        if (noise) {
            const C3DVector& noise_pos = noise->GetPos();
            CThingBuilding* home = GetCreature().GetHomeBuilding();
            if (home) {
                CMessageEventManager& messages = GetWorld().GetMessageEventManager();
                if (!messages.FindMostRecentMessage(GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_DEALING_WITH_NOISE_IN_HOUSE),
                        CMessageEventFilter_IsTargettedAtThing(*GetCreature().GetHomeBuilding())))
                    && perceive->IsThingHeard() && home->IsPointInside(noise_pos)) {
                    NoisePosition = noise_pos;
                    messages.AddMessage(MESSAGE_EVENT_DEALING_WITH_NOISE_IN_HOUSE, (unsigned long)((float)CMainGameComponent::GetConstantFPS() * 2.0f), NoisePosition,
                        &GetCreature(), GetCreature().GetHomeBuilding(), 0.0f, 0.0f, 0);
                    InvestigatingNoise = true;
                    FoundNoiseMaker = false;
                }
            }
        }
    }
    return InvestigatingNoise;
}
