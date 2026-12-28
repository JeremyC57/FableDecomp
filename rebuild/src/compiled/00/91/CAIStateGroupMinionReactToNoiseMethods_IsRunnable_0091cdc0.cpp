// CAIStateGroup_MinionReactToNoise::IsRunnable() -- within two minutes of the last interaction: a thing heard inside the creature's home starts an investigation, unless another
//   creature has told the home already that it deals with a noise there; the group takes the position and sends that message itself, for two seconds
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091CDC0, length 384 bytes, slot 11 of the class table 0x0128A104. FableWin.pdb: ai_state_group_minion_react_to_noise.cpp, lines 56-92.
// Callees: CWorld::GetFrame 0x0049D870, LowerBound 0x0040F020 of the component map (interface 0x34, perception), CTCPerceiveThing::GetPerceivedThing 0x007446A0,
//   CThing::GetPos 0x004C73D0, CBaseIntelligentPointer::GetPItem 0x00A01B50 (the creature's HomeBuilding, +0x168), CAIStateGroupBase::GetWorld 0x008FCFC0,
//   CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CMessageEventManager::FindMostRecentMessage with the bound pair of
//   filters 0x008D46D0, CThingBuilding::IsPointInside 0x0082D000, CMessageEventManager::AddMessage 0x00687540, __ftol2 0x00BFEA70.
// Globals: CMainGameComponent::ConstantFPS 0x01375550; 120.0f 0x0128FF64.
// Layout: NoisePosition +0x14, InvestigatingNoise +0x20, FoundNoiseMaker +0x21, FrameOfLastInteraction +0x24.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_NOISEPOSITION
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTCPERCEIVETHING_ISTHINGHEARD_INLINE
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIStateGroup_MinionReactToNoise.h"

// FableWin.pdb ?GetHomeBuilding@CThingAICreature@@QBEPAVCThingBuilding@@XZ, inline in retail (declared in engine/CThingAICreature.h).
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
