// CTCSoundPlayer::GetPotentialCriteriaStrings(const CCharString& criteria, vector<CCharString>& criteria_strings) -- the candidate sound-event names for a criteria: "<entity sound identifier>;CS_<criteria>" when the owner's def has an entity sound sub-def, then "CS_<criteria>"
// Leaf: ?GetPotentialCriteriaStrings@CTCSoundPlayer@@AAEXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066BC10, 232 bytes (+8 int3 pad), private __fastcall, `ret 8`.
// Name: Ego_r.pdb ?GetPotentialCriteriaStrings@CTCSoundPlayer@@AAEXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
//   (the landed callers PlayAttachedCriteria 0x0066BD00 / PlayUnattachedCriteria 0x0066BDF0 call this address by that name; the
//   catalog's "Sound_AppendAbilityNameToDescription" is a propagated label).
// Callees: CDefClassBase::GetSubDef<CEntitySoundDef> 0x0065F604 (??$GetSubDef@VCEntitySoundDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCEntitySoundDef@@@@@Z),
//   the __fastcall CCharString operator+ overloads (const CCharString&, const char*) 0x0099F600 / (const CCharString&, const
//   CCharString&) 0x0099F570 / (const char*, const CCharString&) 0x0099F690, CCharString(const CCharString&) 0x0099EC30 /
//   ~CCharString 0x0099EAE0, vector<CCharString>::_M_insert_overflow 0x00433530; literals ";CS_" 0x0125B238, "CS_" 0x0125B234;
//   the sub-def's virtual slot 1 (Delete) on the last release.
// Shape: the first name is a named local built in one full-expression (its `SoundIdentifier + ";CS_"` temporary dies before the
//   push_back, 0x0066BC5B), which also keeps that push_back expanded like the second one; the second name is a temporary.
// TU: this file is the unit of three functions that Ego_r.pdb and FableWin.pdb both place in tc_sound_player.obj: this one, PlayAttachedCriteria 0x0066BD00 and
//   PlayUnattachedCriteria 0x0066BDF0 (thin rows that include it). VC7.1 must see this body when it compiles the two callers: they keep the vector destructor out of line on one exit only.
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
