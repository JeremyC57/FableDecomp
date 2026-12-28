// CThingCreatureBase::OnHit(CHitParameters &) -- process the incoming hit and dispatch its component responses.
// Leaf: ?OnHit@CThingCreatureBase@@UAEXAAVCHitParameters@@@Z
// Grade: RELOCATION_MATCH (1210 bytes); typed component lookups with complete branch calls.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES   // the branch with StatGetTypeName
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815).
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERMANAGER
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CHitParameters.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCFlashOnHit.h"
#include "engine/CTCTalk.h"
#include "engine/CTCScriptedControl.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHaste.h"
#include "engine/CTCBulletTime.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCombat.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CDefinitionManager.h"
extern const float DELTA_NOTIONAL_ZERO;
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER   // the copy equals 0x0040DCE0
#include "engine/ThingAlive.h"
namespace {
void __fastcall CreateWeaponHitTargetEffect(const CThing*,const C3DVector&,const C3DVector&,bool,bool,bool);
}
void CThingCreatureBase::OnHit(CHitParameters& hit)
{
    CThing* weapon=0;
    CThingGameObject::OnHit(hit);
    if(hit.GetPHitLocation() && IsAlive()) {
        CTCPhysicsBase& physics=*GetPhysicsTC();
        CThing* hitter=hit.GetPThingHitting();
        weapon=hit.GetPWeapon();
        const C3DVector* position=hit.IsLocalised()?&hit.GetHitPosition():&physics.GetPosition();
        const C3DVector* direction=hit.IsDirectional()?&hit.GetHitDirection():&physics.GetRHSet().GetForward();
        if(!hit.IsBlocked() && !hit.IsHitNegated()) {
            CDefPointer<const CCreatureDef> creatureDef;
            bool flash=GetPBaseDef()->GetSubDef(&creatureDef) && creatureDef->FlashOnHit;
            if(flash) {
                CTCFlashOnHit* effect=static_cast<CTCFlashOnHit*>(AddTC("CTCFlashOnHit",true,0));
                effect->SetFadeInTime(0);
                effect->SetFadeOutTime(0);
                effect->SetLifeTime(2);
            }
            CTCTalk* talk;
            if(GetTC(&talk)) {
                const CTCScriptedControl* script;
                if(talk->IsTalking() && (!PeekTC(&script) || !script->IsActive()))
                    talk->StopCurrentSpeech();
            }
            if(IS_THING_ALIVE(hitter) && hitter->GetType()==2 && hit.IsMeleeStrike() && GetPlayerManager().IsThingMainPlayer(*hitter)) {
                if(hit.IsLocalised() && hit.IsDirectional())
                    CreateWeaponHitTargetEffect(weapon,*position,*direction,hit.IsFlourish(),hit.IsKnockDown(),hit.IsBlockCounter());
                CPlayerGui::Get().AddHitByMelee(*this,*hitter,*position);
                {
                const CTCHeroExperience* experience=0;
                hitter->PeekTC(&experience);
                const CHeroCombatDef& combat=experience->PeekHeroCombatDef();
                CTCHaste* haste;
                if(!GetTC(&haste)) haste=static_cast<CTCHaste*>(AddTC("CTCHaste",false,0));
                haste->SetOnHitPause(combat.MeleeStrikeNumFramesPauseOnHeroStrike);
                if(!hitter->GetTC(&haste)) haste=static_cast<CTCHaste*>(hitter->AddTC("CTCHaste",false,0));
                haste->SetOnHitPause(combat.MeleeStrikeNumFramesPauseOnHeroStrike);
            }
            }
            CTCBulletTime* bullet;
            if(IS_THING_ALIVE(hitter) && hitter->GetTC(&bullet))
                bullet->PlayCreatureOnHitEffect(this);
            else if(GetTC(&bullet))
                bullet->PlayCreatureOnHitEffect(this);
            const CTCCreatureModeManager* mode;
            if(PeekTC(&mode) && mode->GetCurrentMode().GetType()==NCreatureMode::MODE_DAZED && hit.IsKnockDown())
                hit.SetDecapitate(true);
            const CTCCombat* combatComponent;
            if(PeekTC(&combatComponent) && !combatComponent->IsAbleToBeKnockedDown())
                hit.SetKnockDown(false);
            PQueuedActions.clear();
            if(PeekTC(&mode) && mode->IsModeActive(NCreatureMode::MODE_SLEEP_BED)) {
                hit.SetKnockDown(false);
                hit.SetPlayHitResponse(false);
                hit.SetDecapitate(false);
                hit.SetMoveBackOnHit(false);
            }
            if(GetHealth()<DELTA_NOTIONAL_ZERO) {
                hit.SetKnockDown(true);
                hit.SetPlayHitResponse(true);
            }
            ReactToGenericStrike(hit);
        }
    }
}