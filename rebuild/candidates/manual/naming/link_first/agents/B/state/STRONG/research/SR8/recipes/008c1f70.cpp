// Leaf: ?Initialise@CCreatureAction_BriarRoseInvulnerableTeleport@@UAEXXZ
#define FABLE_RETAIL_BRIAR_ROSE_OLD_BINDER_PASS30
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYUNATTACHEDSAMPLE
#define FABLE_RETAIL_CSOUNDINIT
#define FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR_TYPE_LAST
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CSoundPair.h"
#include "engine/CEntitySoundDef.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h"
#include "engine/ThingAlive.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BriarRoseInvulnerableTeleport.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSoundInit.h"
#include "engine/CTCSoundPlayer.h"

void CCreatureAction_BriarRoseInvulnerableTeleport::Initialise()
{
    CTCSoundPlayer* sound_player;
    SetCombatAnimation("INVULNERABLE_OUT_OF");
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modes;
    if (PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes) && IS_THING_ALIVE(PEnemy))
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(
            new NCreatureMode::CModeBriarRoseTeleportIntangible(*PCreature, *PEnemy)));
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    if (PCreature->GetPBaseDef()->GetSubDef(&effects) && effects->GetEffectFromString("TELEPORT_POP", effect))
        CTCDParticleEmitter::Create(effect, PCreature->GetPos(), false);
    CDefPointer<const CEntitySoundDef> sounds;
    if (PCreature->GetTC(&sound_player) && PCreature->GetPBaseDef()->GetSubDef(&sounds)) {
        const CSoundPair* sound = sounds->SoundMap.GetPSoundPair("TELEPORT_AWAY_WANK");
        if (sound)
            sound_player->PlayUnattachedSample(sound->FirstSound, CSoundInit(), false, false);
    }
}
