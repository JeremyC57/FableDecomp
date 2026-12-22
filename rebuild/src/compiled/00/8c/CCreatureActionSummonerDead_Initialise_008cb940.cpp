// CCreatureAction_SummonerDead::Initialise() -- play FALL_TO_KNEES_OUT_OF, base Initialise, stop mode 0x5c and kill the summoner; when its CSummonerDef names a death object, create it at the summoner and (when it lives and the world is not loading) make the hero its owner; then spawn the summoner's MESH_EXPLODE effect at its position
// Leaf: ?Initialise@CCreatureAction_SummonerDead@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CB940, length 580 bytes, plain `ret` (virtual).
// Callees: CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation @ 0x008574D0 / Initialise
//          @ 0x00857520, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020,
//          CTCCreatureModeManager::RemoveMode @ 0x0073ABA0, CThing::Kill(bool) @ 0x004C9B80, CDefClassBase::GetSubDef
//          <CSummonerDef> @ 0x008CBFF0 (same TU) / <CSpecialEffectsDef> @ 0x00669580, CThing::GetPos @ 0x004C73D0,
//          CreateThing(long, const C3DVector&) @ 0x0080C460 (__fastcall), CCreatureActionBase::GetWorld @ 0x00692950,
//          CWorld::PeekMyPlayer @ 0x0049D9D0, CPlayer::GetPControlledCreature @ 0x00487DC0, the driver's SetOwner @ 0x0080CBF0,
//          CSpecialEffectsDef::GetEffectFromString @ 0x00669D30, CreateEffectThing @ 0x006E0880 (__fastcall).
// Layout: thing interface bitset +0x20, map +0x44, PTCDriver +0x5c, def +0x70, flags +0x91; CSummonerDef death object
//   +0x4c; the world's loading flag +0xe1 (name descriptive). Models: the landed CCreatureAction_JackFloatUp::PerformAction
//   0x008C0FB0 (effects lookup) and CCreatureAction_SummonerLightningOrbOutOf (CSummonerDef).
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_VIRTUAL_MODEL
#define FABLE_RETAIL_CSUMMONERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSUMMONERDEF_TYPENAME
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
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
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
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
