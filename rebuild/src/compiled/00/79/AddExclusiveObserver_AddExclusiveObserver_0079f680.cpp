// CTCWillLightning::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE)
// Leaf: ?SetWeaponState@CTCWillLightning@@QAEXW4EWEAPON_STATE@CTCSpecialAbilities@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F680.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_EWEAPON_STATE_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_SETAICASTING
#define FABLE_RETAIL_VT_CTCWILLLIGHTNING
#define FABLE_RETAIL_CTCWILLLIGHTNING_SETWEAPONSTATE_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCWillLightning.h"

void CTCWillLightning::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state)
{
    WeaponState = state;
}
