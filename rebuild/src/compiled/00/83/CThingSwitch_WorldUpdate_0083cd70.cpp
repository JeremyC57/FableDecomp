// CThingSwitch::WorldUpdate() -- after the game-object update, every fifth frame (staggered by UniqueID) run the trigger test the switch def's
//   TriggerType selects
// Leaf: ?WorldUpdate@CThingSwitch@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083CD70, 200 bytes of code + the 5-entry jump table at 0x0083CE38. ??_7CThingSwitch 0x012453FC slot 19.
//   Callees: CThingGameObject::WorldUpdate 0x00838BA0 (qualified), CThing::PeekWorld 0x004C7AB0, CWorld::GetFrame 0x0049D870 (static: the
//   PeekWorld result is unused), __aullrem 0x00BFEBB0, CThingSwitch::PeekDefinition 0x0083C1E0 (the def temporary released in the switch
//   condition: count dropped through a reference, Delete through vftable slot 1, the null store kept) and the five trigger handlers
//   0x0083CA90 / 0x0083C690 / 0x0083C800 / 0x0083C990 / 0x0083BE90.
// Respell (agent BEH26, 2026-12-06, the 0x00529B00 unit): was the made-up non-virtual ?WorldUpdate@CThingSwitch@@QAEEXZ over local models;
//   Ego_r.pdb (0x0082E3C0) + FableWin.pdb ?WorldUpdate@CThingSwitch@@UAE_NXZ (public virtual, engine/CThingSwitch.h _OVERRIDES) on the shared
//   headers. Callee spellings: Ego_r + FableWin ?PeekWorld@CThing@@IBEABVCWorld@@XZ, ?GetFrame@CWorld@@SIJXZ, the five
//   ?<name>@CThingSwitch@@IAEXXZ handlers (engine/CThingSwitch.h _TRIGGERS) and ?PeekDefinition@CThingSwitch@@IBE?AV?$CDefPointer@$$CBVCThingSwitchDef@@@@XZ.
//   CThingSwitchDef has no engine header (engine/_quarantine only): declared here on the shared CThingBaseDef (Ego_r.pdb: sole base
//   CThingBaseDef, TriggerType ESwitchTriggerType at PDB +0x74 = retail +0x70, after the 0x70-byte retail CThingBaseDef);
//   ESwitchTriggerType's enumerators from the Ego_r.pdb LF_ENUM (0x1513F).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGSWITCH_CTOR
#define FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION
#define FABLE_RETAIL_CTHINGSWITCH_TRIGGERS
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefPointer.h"
#include "engine/CWorld.h"
#include "engine/CThingSwitch.h"

enum ESwitchTriggerType {
    SWITCH_TRIGGER_PLAYER_ONLY_ONCE_IN_AREA = 1,
    SWITCH_TRIGGER_PLAYER_ONLY_MULTIPLE_TIMES_IN_AREA = 2,
    SWITCH_TRIGGER_PLAYER_ONLY_RESET_WHEN_LEAVES = 3,
    SWITCH_TRIGGER_PLAYER_SHOW_AREA_NAME = 4,
    SWITCH_TRIGGER_PLAYER_CHANGE_ENVIRONMENT_THEME = 5,
    SWITCH_TRIGGER_ONCE_ON_ITEM_APPLICATION = 6
};

class CThingSwitchDef : public CThingBaseDef {
public:
    ESwitchTriggerType TriggerType;                                      // +0x70 (Ego_r.pdb +0x74)
};

bool CThingSwitch::WorldUpdate()
{
    if (CThingGameObject::WorldUpdate() == true)
        return true;
    if ((PeekWorld().GetFrame() + GetUniqueID()) % 5 == 0) {
        switch (PeekDefinition()->TriggerType) {
        case SWITCH_TRIGGER_PLAYER_ONLY_ONCE_IN_AREA:
            SwitchTriggerPlayerOnlyOnceInArea();
            return false;
        case SWITCH_TRIGGER_PLAYER_ONLY_MULTIPLE_TIMES_IN_AREA:
            SwitchTriggerPlayerOnlyMultipleTimesInArea();
            return false;
        case SWITCH_TRIGGER_PLAYER_ONLY_RESET_WHEN_LEAVES:
            TriggerPlayerResetWhenLeaves();
            return false;
        case SWITCH_TRIGGER_PLAYER_SHOW_AREA_NAME:
            TriggerSetPlayerAreaName();
            return false;
        case SWITCH_TRIGGER_PLAYER_CHANGE_ENVIRONMENT_THEME:
            TriggerSetEnvironment();
            return false;
        }
    }
    return false;
}
