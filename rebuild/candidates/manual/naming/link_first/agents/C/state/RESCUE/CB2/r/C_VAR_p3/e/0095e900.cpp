// Leaf: ?Update@CAIStateGroup_BoastingCrowdMember@@MAEXXZ
// CAIStateGroup_BoastingCrowdMember::Update() -- while the boasting hero is alive, stand in the crowd: when the hero moves more than 2.5 away (or on the first pass, unless the crowd is off the podium) pick a directed spot facing the hero and wander near it, otherwise look at the hero
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095E900, 752 bytes.
// Callees: CBaseIntelligentPointer GetPItem 0x00A01B50 / ctor 0x00A01B10 / SetPItem 0x00A01B90 (CIntelligentPointer<const
//   CThing> vtable 0x01237F1C), CVectorMap::LowerBound 0x0040F020 / const 0x004365B0, CThing::GetPos 0x004C73D0,
//   CTCCreatureGroupBoastingCrowd::CurrentStateIsOffPodiumType 0x007841C0, CTCCreatureNavigation GetNearbyDirectedPosition
//   0x006CB780 / GetNearbyWanderPosition 0x006CB6E0, GetPWorldSeed 0x008FCFD0, GFFloatRandom 0x004978A0, AIAction_LookAtThing
//   0x0097D6F0, AIAction_MoveToPosProximity 0x0097E890, Terminate 0x008FCF40. Floats 2.5 @ 0x0129532C, 4.0 @ 0x0123088C,
//   0.3 @ 0x01238170, 3.0 @ 0x01295338.
// Layout: Ego_r.pdb CAIStateGroup_BoastingCrowdMember PCrowdThing +0x14; CTCCreatureGroupBoastingCrowd (interface 0x74)
//   PHero retail +0x24 (PDB +0x28); CThing interface bitset +0x20, map +0x44, flags +0x91.
// Shape: the interface lookups are inline with the found flag written through a bool* and a named map pointer (the crowd
//   through the non-const LowerBound, the navigation through the const one); the brain pointer is named so both creature
//   loads read it; delta/away vectors use the constructor-argument operator- (Z first, dead Z dropped for the 2D test);
//   the look-at speed literal is 0.0027777f (0x3B360A13, not 1/360).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CQuestManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CAIStateGroup_BoastingCrowdMember.h"

// ?PeekPHero@CTCCreatureGroupBoastingCrowd@@QBEPAVCThing@@XZ (both PDBs, public), expanded here.
inline CThing* CTCCreatureGroupBoastingCrowd::PeekPHero() const { return PHero.Get(); }
class CTCCreatureNavigation : public CTCBase { public:                  // interface 7
    bool GetNearbyDirectedPosition(const C3DVector& from, float distance, const C3DVector& direction, float spread, C3DVector& out) const;     // 0x006CB780
    bool GetNearbyWanderPosition(const C3DVector& from, float radius, C3DVector& out, bool flag) const;   // 0x006CB6E0
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);    // 0x004978A0
inline float Get2DLength(const C3DVector& v) { return (float)sqrt(v.X * v.X + v.Y * v.Y); }   // Fidelity: scaffolding, not retail; the length on the ground

void CAIStateGroup_BoastingCrowdMember::Update()
{
    if (IsStillValid()) {
        CTCCreatureGroupBoastingCrowd* crowd = 0;
        PCrowdThing->GetTC(TCI_CREATURE_GROUP_BOASTING_CROWD, &crowd);
        CThing* hero = crowd->PeekPHero();
        if (hero && !hero->IsDead()) {
            bool moving = false;
            bool first = true;
            C3DVector heroPos = hero->GetPos();
            C3DVector dest;
            for (;;) {
                EAIActionReturn result;
                if (first || !crowd->CurrentStateIsOffPodiumType()) {
                    C3DVector delta = hero->GetPos() - heroPos;
                    if (first || Get2DLength(delta) > 2.5f) {
                        first = false;
                        const CTCCreatureNavigation* nav = 0;
                        const CAIBrain* brain = PBrain;
                        const CThing* thing = brain->Creature;
                        thing->PeekTC(TCI_NAVIGATION, &nav);
                        const CThing* creature = brain->Creature;
                        C3DVector away = creature->GetPos() - hero->GetPos();
                        C3DVector directed;
                        if (nav->GetNearbyDirectedPosition(hero->GetPos(), 7.0f, away, 0.33333334f, directed)) {
                            heroPos = hero->GetPos();
                            if ((GetCreature().GetPos() - directed).GetMagnitude() > 4.0f
                                && nav->GetNearbyWanderPosition(directed,
                                       (GFFloatRandom(0.7f, GetPWorldSeed()) + 0.3f) * 3.0f, dest, false))
                                moving = true;
                            else
                                moving = false;
                        }
                    }
                }
                if (moving) {
                    bool walking;
                    result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, dest, 1.0f, walking, AI_MOVEMENT_RUNNING, true, true,
                                                         true, 0, true, 0.0f);
                    if (result == AI_ACTION_FINISHED) {
                        moving = false;
                        continue;
                    }
                } else
                    result = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, CIntelligentPointer<const CThing>(hero), 1,
                                                  0.0027777f);
                if (result != AI_ACTION_IN_PROGRESS && result != AI_ACTION_FINISHED)
                    break;
            }
        }
    }
    Terminate();
}
