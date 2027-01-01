"""e1.py : LowerBound rows on the shared headers -> w/e1"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/e1/'"))
COMMON='''#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
'''
def head(a,n):
    t=rd(a)[1].split('\n'); return t
T={}
T['00911d90']=('''// CAIStateGroup_ChickenPanic::Update() -- while the last attacker is within 8 units run to the nearest flee position away from it, otherwise stand still; ends when the group is told to stop
// Leaf: ?Update@CAIStateGroup_ChickenPanic@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00911D90, 332 bytes, virtual slot 12, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0, CThingPhysical::PeekPos 0x006A4D00, CTCCreatureNavigation::GetNearestFleePosition
// 0x006CB840, CAIStateGroupBase::AIAction_MoveToPosProximity 0x0097E890, AIAction_DoNothing 0x0097E200, Terminate 0x008FCF40.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020).
// Every class comes from the shared headers.
'''+COMMON+'''#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_KID_EVADE_PASS23   // CTCCreatureNavigation::GetNearestFleePosition
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ChickenPanic.h"

void CAIStateGroup_ChickenPanic::Update()
{
    CTCCreatureNavigation* ptc_navigation;
    do {
        if (!GetCreature().GetPLastAttackedByCreature())
            break;
        CThingAICreature& creature = GetCreature();
        const C3DVector& attacker_pos = creature.GetPLastAttackedByCreature()->GetPos();
        const C3DVector& pos = creature.GetPos();
        C2DVector delta;
        delta.X = pos.X - attacker_pos.X;
        delta.Y = pos.Y - attacker_pos.Y;
        float distance_squared = delta.GetSquaredMagnitude();
        if (!(distance_squared < 64.0f))
            break;
        CThingAICreature& chicken = GetCreature();
        chicken.GetTC(TCI_NAVIGATION, &ptc_navigation);
        C3DVector flee_pos;
        if (ptc_navigation->GetNearestFleePosition(chicken.GetPLastAttackedByCreature()->PeekPos(), 8.0f, flee_pos)) {
            bool reached = false;
            AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, flee_pos, 1.0f, reached, AI_MOVEMENT_RUNNING, true, false, true, 0, true, 0.0f);
        }
    } while (AIAction_DoNothing() == 4);
    Terminate();
}
''')
T['0093e090']=('''// CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition() -- walk to the preferred combat position, which is asked for again every few frames; true once the creature stands there
// Leaf: ?MoveToEnemyCreatureCombatPosition@CAIStateGroup_MeleeCombatNearby2@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093E090, 428 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CAIStateGroupBase::GetWorld 0x008FCFC0, CCombatManager::GetPreferredPos 0x006EA770, CWorld::GetFrame 0x0049D870, IsStillRunnable (slot 14),
// IsEnemyCreatureInCombatPosition 0x0093DCD0, CThingCreatureBase::IsInMeleeAsAttacker 0x00662410, CBaseIntelligentPointer::GetPItem 0x00A01B50,
// AIAction_MoveToPosProximity 0x0097E890, CCombatManager::SetAttackerProngAsInvalid 0x006E9D10.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020); the navigation component it finds is not used.
// Every class comes from the shared headers.
'''+COMMON+'''#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_PREFERREDPOS
#define FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERPRONGASINVALID
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_ISENEMYCREATUREINCOMBATPOSITION_ONE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CCountedPointer.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby2.h"

bool CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition()
{
    bool reached = false;
    C3DVector pos = GetCombatManager().GetPreferredPos(GetCreature());
    long last_frame = CWorld::GetFrame();
    if (IsStillRunnable(true)) {
        CTCCreatureNavigation* ptc_navigation;
        do {
            if (IsEnemyCreatureInCombatPosition())
                return true;
            if (!GetCreature().IsInMeleeAsAttacker())
                return false;
            if ((GetCreature().GetUniqueID() + CWorld::GetFrame()) % 5 == 0 || CWorld::GetFrame() - last_frame > 6) {
                pos = GetCombatManager().GetPreferredPos(GetCreature());
                last_frame = CWorld::GetFrame();
            }
            GetCreature().GetTC(TCI_NAVIGATION, &ptc_navigation);
            EAIActionReturn result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, pos, 0.5f, reached, AI_MOVEMENT_RUNNING, true, false, true, PEnemy.Get(), false, 0.0f);
            if (result == 3) {
                if (GetCreature().IsInMeleeAsAttacker())
                    GetCombatManager().SetAttackerProngAsInvalid(GetCreature());
            } else if (result != 4 && result != 2)
                return false;
        } while (IsStillRunnable(true));
    }
    return true;
}
''')
T['009357f0']=('''// CAIStateGroup_MinionFaceHero::Update() -- for up to six seconds while the hero lives: look at the hero and stop once the hero is in the line of sight and within 2.2 units
// Leaf: ?Update@CAIStateGroup_MinionFaceHero@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009357F0, 384 bytes, virtual slot 12; both ways out jump to Terminate.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CWorld::GetFrame 0x0049D870, CBaseIntelligentPointer's constructor 0x00A01B10, GetPItem 0x00A01B50 and SetPItem 0x00A01B90, CAIStateGroupBase::AIAction_LookAtThing
// 0x0097D6F0, CTCPerceiveThing::IsPlayerLineOfSight 0x00744830, CThing::GetPos 0x004C73D0, AIAction_DoNothing 0x0097E200, Terminate 0x008FCF40.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020).
// Every class comes from the shared headers.
'''+COMMON+'''#define FABLE_RETAIL_CTHINGPLAYERCREATURE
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
''')
h='rebuild/include/engine/CCombatManager.h'; x=open(S+'/lanes/ED2/snap/'+h,encoding='latin1').read(); m='#ifdef FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT\n'; assert x.count(m)==1
wr(h,x.replace(m,'''#ifdef FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERPRONGASINVALID
 // Opt-in (row 0x0093E090): Ego_r.pdb + FableWin.pdb ?SetAttackerProngAsInvalid@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z. Declaration only.
 void SetAttackerProngAsInvalid(CThingCreatureBase& attacker);                                                        // 0x006E9D10
#endif
'''+m))
for a,t in T.items(): wr(rd(a)[0],t)
open(D+'rows','w').write('\n'.join(T)+'\n')
