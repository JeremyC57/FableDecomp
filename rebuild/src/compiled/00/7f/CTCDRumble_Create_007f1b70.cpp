// CTCDRumble::Create(const C3DVector&,EQuakeStrength,EQuakeLength,bool) -- look up the THING_RUMBLE rumble def, map the quake strength and length enums to its float values and create the rumble through the float overload (Ego_r.pdb 0x007EB500; was _global::Create in namespace NFactory007f1b70)
// Leaf: ?Create@CTCDRumble@@SIPAVCThing@@ABVC3DVector@@W4EQuakeStrength@@W4EQuakeLength@@_N@Z
// Flags: /O2 /Oy /W3 /Gr
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0044C6B0, 0x00528760, 0x007F1EE0, 0x0099EAE0, 0x0099EBF0 are called under the home rows' own names.
#define FABLE_RETAIL_CDEFPOINTER_CRUMBLEDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CRUMBLEDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CRUMBLEDEF_MAPS
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CRumbleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDRumble.h"

static FABLE_FORCEINLINE bool GetQuakeStrength(const CRumbleDef& def, const EQuakeStrength& strength, float& value)
{
    std::map<EQuakeStrength, float>::const_iterator it = def.QuakeIntensities.find(strength);
    if (it == def.QuakeIntensities.end())
        return false;
    value = it->second;
    return true;
}
static FABLE_FORCEINLINE bool GetQuakeLength(const CRumbleDef& def, const EQuakeLength& length, float& value)
{
    std::map<EQuakeLength, float>::const_iterator it = def.QuakeDurations.find(length);
    if (it == def.QuakeDurations.end())
        return false;
    value = it->second;
    return true;
}

CThing* FABLE_FASTCALL CTCDRumble::Create(const C3DVector& targetpos, EQuakeStrength strength, EQuakeLength length, bool global)
{
    const CGameDefinitionManager& definition_manager = CGameDefinitionManager::Get();
    CDefPointer<const CThingBaseDef> thing_def;
    definition_manager.GetDef("THING_RUMBLE", &thing_def);
    CDefPointer<const CRumbleDef> def;
    thing_def->GetSubDef(&def);
    float quake_strength;
    if (!GetQuakeStrength(*def, strength, quake_strength))
        return 0;
    float quake_length;
    if (!GetQuakeLength(*def, length, quake_length))
        return 0;
    return Create(targetpos, quake_strength, quake_length, global);
}
