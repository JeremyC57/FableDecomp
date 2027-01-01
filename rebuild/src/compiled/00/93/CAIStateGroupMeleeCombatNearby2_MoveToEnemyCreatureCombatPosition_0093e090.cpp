// CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition() -- walk to the preferred combat position, which is asked for again every few frames; true once the creature stands there
// Leaf: ?MoveToEnemyCreatureCombatPosition@CAIStateGroup_MeleeCombatNearby2@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093E090, 428 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CAIStateGroupBase::GetWorld 0x008FCFC0, CCombatManager::GetPreferredPos 0x006EA770, CWorld::GetFrame 0x0049D870, IsStillRunnable (slot 14),
// IsEnemyCreatureInCombatPosition 0x0093DCD0, CThingCreatureBase::IsInMeleeAsAttacker 0x00662410, CBaseIntelligentPointer::GetPItem 0x00A01B50,
// AIAction_MoveToPosProximity 0x0097E890, CCombatManager::SetAttackerProngAsInvalid 0x006E9D10.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020); the navigation component it finds is not used.
// Every class comes from the shared headers.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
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
