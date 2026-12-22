// Leaf: ?PlayCreatureContinuousSounds@CThingCreatureBase@@IAEXXZ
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
#define FABLE_RETAIL_CTCSOUNDPLAYER_VOICENAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CThingCreatureBase.h"

extern long g_CreatureContinuousSoundVoice;                              // 0x013BA874
CCharString __fastcall GFIntToCharString(long value);

void CThingCreatureBase::PlayCreatureContinuousSounds()
{
    CDefPointer<const CEntitySoundDef> def;
    CTCSoundPlayer* sound;
    if (PDef->GetSubDef(&def) && GetTC(&sound)) {
        CCharString voice = "VOICE" + GFIntToCharString(g_CreatureContinuousSoundVoice + 1);
        g_CreatureContinuousSoundVoice = (g_CreatureContinuousSoundVoice + 1) % 8;
        sound->SetVoiceName(voice);
        sound->PlayAttachedCriteria("SE_CREATURE_CONTINUOUS", false, false, false, -1);
    }
}
