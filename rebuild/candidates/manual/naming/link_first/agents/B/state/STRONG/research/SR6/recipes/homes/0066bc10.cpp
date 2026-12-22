// Leaf: ?GetPotentialCriteriaStrings@CTCSoundPlayer@@AAEXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCSOUNDPLAYER_CRITERIA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY   // NF357: GetSubDef<CEntitySoundDef> pick-any copy = size-mode owner 0x0065F604 (scaffolding, not retail)
#include "engine/CDefClassBase_GetSubDef.h"
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYUNATTACHEDCRITERIA
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYALLSOUNDEVENTS
#define FABLE_RETAIL_CTCSOUNDPLAYER_INTERNALPLAYSOUNDEVENTATPOS
#include "engine/C3DVector.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CASoundManager.h"                  // PSoundManager 0x013B8394
extern bool          g_bSoundEnabled;                  // 0x0137E974
extern unsigned long g_InvalidSoundHandle;             // 0x0129D25C

void CTCSoundPlayer::GetPotentialCriteriaStrings(const CCharString& criteria, std::vector<CCharString>& criteria_strings)
{
    // The owner's entity sound sub-def, when its def has one (null-tested def: HasBaseDef, then the sub-def lookup).
    CDefPointer<const CEntitySoundDef> p_entity_sound_def;
    if (ParentThing->HasBaseDef() && ParentThing->PeekBaseDef().GetSubDef(&p_entity_sound_def)) {
        CCharString criteria_string = p_entity_sound_def->SoundIdentifier + ";CS_" + criteria;
        criteria_strings.push_back(criteria_string);
    }
    criteria_strings.push_back("CS_" + criteria);
}

unsigned long CTCSoundPlayer::PlayAttachedCriteria(const CCharString& criteria, bool a, bool b, bool c, long d)
{
    if (g_bSoundEnabled && PSoundManager) {
        CASoundBank& bank = ParentThing->GetSampleBank();
        std::vector<CCharString> names;
        GetPotentialCriteriaStrings(criteria, names);
        std::vector<CCharString>::iterator it = names.begin();
        if (it != names.end()) {
            for (; it != names.end(); ++it) {
                unsigned long handle = InternalPlaySoundEvent(bank, *it, a, b, c, d);
                if (handle != g_InvalidSoundHandle) {
                    return handle;
                }
            }
        }
    }
    return g_InvalidSoundHandle;
}

unsigned long CTCSoundPlayer::PlayUnattachedCriteria(const CCharString& criteria, const C3DVector& pos, bool loop, bool attached)
{
    if (g_bSoundEnabled && PSoundManager) {
        CASoundBank& bank = ParentThing->GetSampleBank();
        std::vector<CCharString> names;
        GetPotentialCriteriaStrings(criteria, names);
        std::vector<CCharString>::iterator it = names.begin();
        if (it != names.end()) {
            for (; it != names.end(); ++it) {
                unsigned long handle = InternalPlaySoundEventAtPos(bank, ParentThing->GetPos(), *it, loop, attached);
                if (handle != g_InvalidSoundHandle) {
                    return handle;
                }
            }
        }
    }
    return g_InvalidSoundHandle;
}