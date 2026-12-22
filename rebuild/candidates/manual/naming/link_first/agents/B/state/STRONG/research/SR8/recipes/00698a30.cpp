// Leaf: ?PlayCameraSoundThroughObservedThing@?A0x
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"

class CCameraManagerDef : public CDefClassBase { };

namespace {
void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound)
{
    CDefPointer<const CEntitySoundDef> sound_def;
    CTCSoundPlayer* player;
    if (thing && def.GetSubDef(&sound_def) && const_cast<CThing*>(thing)->GetTC(&player)) {
        const CSoundMap& map = sound_def->SoundMap;
        const CSoundPair* pair = map.GetPSoundPair(sound);
        if (pair)
            player->PlayAttachedSample(*pair, CSoundInit(), true, false, false);
        else {
            const CDefString* criteria = map.GetPCriteriaString(sound);
            if (criteria)
                player->PlayAttachedCriteria(*criteria, true, false, false, -1);
        }
    }
}
}

void __fastcall CallPlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound)
{
    PlayCameraSoundThroughObservedThing(thing, def, sound);
}
