// CTCFireballSpell::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state) -- store the weapon state and pick the hand the fireball attaches to
// Leaf: ?SetWeaponState@CTCFireballSpell@@QAEXW4EWEAPON_STATE@CTCSpecialAbilities@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C8660, length 82 bytes.
// Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0 on FireballAttachmentName; PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME 0x013BAC30 and
// SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME 0x013BAC34 (Ego_r.pdb + FableWin.pdb).
// Shape: a three-case `switch` lowered to `sub eax,0 ; je / dec eax ; je / dec eax ; jne`; every case ends in the assignment, which becomes a tail jump reusing the
// `state` argument slot for the string's address; case 0 selects the address with a ternary.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_EWEAPON_STATE_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCFIREBALLSPELL
#define FABLE_RETAIL_CTCFIREBALLSPELL_MEMBERS
#define FABLE_RETAIL_CTCFIREBALLSPELL_SETWEAPONSTATE_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCFireballSpell.h"

extern const CCharString PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;      // 0x013BAC30
extern const CCharString SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;    // 0x013BAC34

void CTCFireballSpell::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state)
{
    WeaponState = state;
    switch (state) {
    case CTCSpecialAbilities::EMPTY_HANDED:
        FireballAttachmentName = LeftHandAnim ? SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME : PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    case CTCSpecialAbilities::WEAPON_IN_HAND:
        FireballAttachmentName = SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    case CTCSpecialAbilities::BOW_IN_HAND:
        FireballAttachmentName = PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    }
}
