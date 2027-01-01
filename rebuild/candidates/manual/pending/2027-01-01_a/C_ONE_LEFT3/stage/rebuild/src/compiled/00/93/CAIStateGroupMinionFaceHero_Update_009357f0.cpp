// CAIStateGroup_MinionFaceHero::Update() -- for up to six seconds while the hero lives: look at the hero and stop once the hero is in the line of sight and within 2.2 units
// Leaf: ?Update@CAIStateGroup_MinionFaceHero@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009357F0, 384 bytes, virtual slot 12; both ways out jump to Terminate.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CWorld::GetFrame 0x0049D870, CBaseIntelligentPointer's constructor 0x00A01B10, GetPItem 0x00A01B50 and SetPItem 0x00A01B90, CAIStateGroupBase::AIAction_LookAtThing
// 0x0097D6F0, CTCPerceiveThing::IsPlayerLineOfSight 0x00744830, CThing::GetPos 0x004C73D0, AIAction_DoNothing 0x0097E200, Terminate 0x008FCF40.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020).
// Every class comes from the shared headers.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_ALLOC_DECLS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CWorld.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionFaceHero.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_MinionFaceHero::Update()
{
    unsigned long start_frame = CWorld::GetFrame();
    while (IS_THING_ALIVE(Hero)) {
        unsigned long frames_per_second = CMainGameComponent::GetConstantFPS();
        if (CWorld::GetFrame() - start_frame > frames_per_second * 6)
            break;
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, Hero, 0xf, 0.0027777f) != 2) {
            Terminate();
            return;
        }
        CTCPerceiveThing* ptc_perceive;
        if (GetCreature().GetTC(TCI_PERCEIVE_THING, &ptc_perceive) && ptc_perceive->IsPlayerLineOfSight()
            && IS_THING_ALIVE(Hero)) {
            CThingAICreature& creature = GetCreature();
            const C3DVector& hero_pos = Hero.Get()->GetPos();
            const C3DVector& pos = creature.GetPos();
            float dx = pos.X - hero_pos.X;
            float dy = pos.Y - hero_pos.Y;
            float dz = pos.Z - hero_pos.Z;
            if (dx * dx + dy * dy + dz * dz < 4.84f) {
                Terminate();
                return;
            }
        }
        if (AIAction_DoNothing() != 4) {
            Terminate();
            return;
        }
    }
    Terminate();
}
