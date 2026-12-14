// Leaf: ?Create@CTCDRumble@@SIPAVCThing@@ABVC3DVector@@W4EQuakeStrength@@W4EQuakeLength@@_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDRumble.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
class CRumbleDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CRumbleDef"); }
    std::map<EQuakeStrength,float> QuakeIntensities;
    std::map<EQuakeLength,float> QuakeDurations;
};
FABLE_STATIC_ASSERT(sizeof(CRumbleDef)==0x40);


CThing* CTCDRumble::Create(const C3DVector& targetpos, EQuakeStrength strength,
                           EQuakeLength length, bool global)
{
    CGameDefinitionManager& manager = CGameDefinitionManager::Get();
    CDefPointer<const CThingBaseDef> thing;
    manager.GetDef("THING_RUMBLE", &thing);
    CDefPointer<const CRumbleDef> rumble;
    thing->GetSubDef(&rumble);
    typedef std::map<EQuakeStrength,float> StrengthMap;
    typedef std::map<EQuakeLength,float> DurationMap;
    StrengthMap::const_iterator power = rumble->QuakeIntensities.find(strength);
    if (power != rumble->QuakeIntensities.end()) {
        float intensity = power->second;
        DurationMap::const_iterator time = rumble->QuakeDurations.find(length);
        if (time != rumble->QuakeDurations.end()) {
            float duration = time->second;
            return Create(targetpos, intensity, duration, global);
        }
    }
    return 0;
}
