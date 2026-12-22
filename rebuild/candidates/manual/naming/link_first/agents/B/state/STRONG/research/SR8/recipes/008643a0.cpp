// Leaf: ?Talk@NCreatureAI@@YIXAAVCThingAICreature@@AAVCThingCreatureBase@@ABVCCharString@@_N3@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYATTACHEDSAMPLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CThingAICreature.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHeroHasBeenSpokenToByVillagers.h"

namespace NCreatureAI {
void __fastcall Talk(CThingAICreature& creature, CThingCreatureBase& listener, const CCharString& sound_name, bool, bool tell_listener)
{
    CCharString name(sound_name);
    CDefPointer<const CEntitySoundDef> sound_def;
    CTCSoundPlayer* sound_player;
    CTCEntityEvents* events;
    if (creature.GetTC(&sound_player) && creature.PeekBaseDef().GetSubDef(&sound_def) && listener.GetTC(&events)) {
        if (!tell_listener || !events->HasEventOfType(NEntityEvents::EVENT_HERO_HAS_BEEN_SPOKEN_TO_BY_VILLAGERS)) {
            const CSoundPair* pair = sound_def->SoundMap.GetPSoundPair(name);
            if (pair) {
                sound_player->PlayAttachedSample(*pair, CSoundInit(), true, false, false);
                if (tell_listener)
                    events->AddEvent(new NEntityEvents::CEventHeroHasBeenSpokenToByVillagers);
            }
        }
    }
}
}
