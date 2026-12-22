// Leaf: ?Initialise@CCreatureAction_SummonerDead@@UAEXXZ
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_VIRTUAL_MODEL
#define FABLE_RETAIL_CSUMMONERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSUMMONERDEF_TYPENAME
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CSPECIALEFFECTSDEF
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSummonerDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDExplosion.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CCreatureAction_SummonerDead.h"

void CCreatureAction_SummonerDead::Initialise()
{
    SetCombatAnimation("FALL_TO_KNEES_OUT_OF");
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* mode_manager;
    PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager);
    mode_manager->RemoveMode(0x5c);
    PCreature->Kill(true);
    CDefPointer<const CSummonerDef> summoner_def;
    if (PCreature->GetPBaseDef()->GetSubDef(&summoner_def) && summoner_def->SummonerDeathExplosion > 0) {
        CThing* explosion = CTCDExplosion::Create(summoner_def->SummonerDeathExplosion, PCreature->GetPos());
        if (IS_THING_ALIVE(explosion) && !PeekWorld().SummonerDeathExplosionAffectsHero) {
            CTCDExplosion* explosion_tcd;
            if (explosion->HasTC(TCI_EXPLOSION))
                explosion_tcd = static_cast<CTCDExplosion*>(&explosion->GetTCDriver());
            CThing* hero = PeekWorld().PeekMyPlayer()->GetPControlledCreature();
            if (IS_THING_ALIVE(hero))
                explosion_tcd->SetThingAsImmune(*PeekWorld().PeekMyPlayer()->GetPControlledCreature());
        }
    }
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    if (PCreature->GetPBaseDef()->GetSubDef(&effects) && effects->GetEffectFromString("MESH_EXPLODE", effect))
        CTCDParticleEmitter::Create(effect, PCreature->GetPos(), false);
}
