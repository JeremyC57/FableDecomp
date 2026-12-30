// CTCStealth::IsAvailableToPerformStealthAttack(const CThing& target) const -- true when the thing in the primary slot is a live weapon that can stealth-attack the target
// Leaf: ?IsAvailableToPerformStealthAttack@CTCStealth@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00747790, 141 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x02593B70).
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_ISCAPABLEOFSTEALTHATTACKBY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCStealth.h"

bool CTCStealth::IsAvailableToPerformStealthAttack(const CThing& target) const
{
    const CTCCarrying* carrying;
    if (ParentThing->PeekTC(TCI_CARRYING, &carrying)) {
        CThing* weapon = carrying->GetThingInPrimarySlot();
        if (IS_THING_ALIVE(weapon)) {
            const CTCWeapon* weapon_tc;
            if (weapon->PeekTC(TCI_WEAPON, &weapon_tc))
                return weapon_tc->IsCapableOfStealthAttackBy(target);
        }
    }
    return false;
}
