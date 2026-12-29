// CAIStateGroup_SummonerLightningAttack::IsRunnable() -- latch a live enemy as the lightning target when it is in line of sight and beyond the def's automatic range, or (once the frame of the last test is reached) on a random roll
// Leaf: ?IsRunnable@CAIStateGroup_SummonerLightningAttack@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F770, length 674 bytes. Class table 0x0128D2A0 slot 11.
// Callees: CVectorMap::LowerBound 0x0040F020 / const 0x004365B0 (the expanded GetTC and PeekTC), CTCTargetingBase::GetPBestEnemyCreatureForAttack (slot 29), CAIStateGroupBase::GetWorld 0x008FCFC0,
//          the const CAIGameCameraBase::GetCameraManager (slot 10), CThing::GetPos 0x004C73D0, NCameraModes::CTools::IsLineOfSight 0x00877C40, CWorld::GetFrame 0x0049D870 /
//          GetWorldSeed 0x0049D810, GFROR13 0x00497890, CIntelligentPointer<CThing> constructor 0x004A96F0 / operator= 0x004A9760 (called at the two later assignments,
//          expanded at the first one), CTCEntityEvents::GetEvent<CEventHitBy, CIsHitEventHitAndKnockedDownBy> 0x00970190.
// Shape: the statements, blocks and locals of FableWin.exe 0x02C6D4C0 and its block records in FableWin.pdb. The body of GetEvent is in sight, as in the original file (0x00970190 follows this
//          function): then VC7.1 knows that the event pointer does not escape and lays it into the word of the pointer temporaries (frame 0x44; only declared, the frame has 0x48 bytes).
//          PeekTC is called with the type, as in 0x00954C60: the debug build calls the form with one argument (FableWin.exe 0x02C6D85E), which VC7.1 also writes out here as an unused copy of
//          67 bytes that is not the one of its home 0x005D86E5 (75 bytes, size-mode code). The bytes of this function are the same with both.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CSUMMONERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_TYPED_MEMBERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY_TYPED
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS
#define FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITANDKNOCKEDDOWNBY
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CDefPointer.h"
#include "engine/GFRandom.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CMainGameComponent.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CTCEntityEvents.h"
#include "engine/ThingAlive.h"
#include "engine/GFSqr.h"
#include "engine/CAIStateGroup_SummonerLightningAttack.h"

bool CAIStateGroup_SummonerLightningAttack::IsRunnable()
{
    const float range = PDef->LightningRangeForAutomaticUse;
    CTCTargetingBase* targeting;
    if (GetCreature().GetTC(&targeting)) {
        CThing* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(enemy)) {
            const CGameCameraManager* cameras;
            if (GetWorld().GetGameCamera()->GetCameraManager(&cameras)) {
                C3DVector hitPos, hitNormal;
                float distance;
                const CThing* hitThing;
                if (!cameras->GetCameraTools().IsLineOfSight(GetCreature().GetPos() + C3DVector(0.0f, 0.0f, 2.0f), enemy->GetPos() + C3DVector(0.0f, 0.0f, 2.0f), hitPos, hitNormal, distance, &hitThing,
                        (NCameraModes::CTools::ELOSTest)(NCameraModes::CTools::TEST_THINGS | NCameraModes::CTools::TEST_LANDSCAPE), false))
                    return false;
            }
            if ((enemy->GetPos() - GetCreature().GetPos()).GetSquaredMagnitude2D() > GFSqr(range)) {
                PTarget = enemy;
                return true;
            }
            if (CWorld::GetFrame() > NextFrameForPreemptiveUse) {
                long random = GFRandom(1000, GetWorld().GetWorldSeed());
                float percent = random * 0.1f;
                const float randomUseChance = PDef->LightningPercentChanceForRandomUse;
                const float boastChance = PDef->LightningPercentChanceForBoastUse;
                if (percent < randomUseChance) {
                    PTarget = enemy;
                    return true;
                } else if (percent < boastChance) {
                    const CTCEntityEvents* events;
                    NEntityEvents::CEventHitBy* event;
                    if (enemy->PeekTC(TCI_ENTITY_EVENTS, &events) && events->GetEvent(&event, NEntityEvents::CIsHitEventHitAndKnockedDownBy(GetCreature()))) {
                        PTarget = enemy;
                        return true;
                    }
                }
                NextFrameForPreemptiveUse = (long)(CWorld::GetFrame() + CMainGameComponent::GetConstantFPS() * PDef->LightningRandomChanceTestSeconds);
            }
        }
    }
    return false;
}
