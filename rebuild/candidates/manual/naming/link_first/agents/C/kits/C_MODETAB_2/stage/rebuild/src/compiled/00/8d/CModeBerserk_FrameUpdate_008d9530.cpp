// NCreatureMode::CModeBerserk::FrameUpdate() -- select berserk animation group, restart changed mode, then update base frame.
// Leaf: ?FrameUpdate@CModeBerserk@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D9530, 278 bytes; slot 3 of the class table 0x01267F00, which has OnActivate 0x008621A0 in slot 5 and OnDeactivate 0x008D6830 in slot 6.
// Name: Ego_r.pdb (0x0081AF00) + FableWin.pdb + Ego_d.pdb.
// Naming (NF209, 2026-11-20, q11692): the hash call is FableWin.pdb ?SetCurrentGroupName@CAnimFilterOfGroup@@QAEXABVCCharString@@@Z (0x01DD3450), retail's
//   out-of-line copy 0x0073DFF0. The saved copy of the old group is a CCharString built by the copy constructor 0x0099EC30.
// Name fix (NF185, 2026-11-20, q4457): the inequality is CCharString::operator!=(const CCharString&) const 0x0099E900 (Ego_r.pdb ??9CCharString@@QBE_NABV0@@Z).
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): 0x006A15A0 is Ego_r.pdb / FableWin.pdb ?IsThingCarryingMeleeWeapon@CTCCarrying@@SI_NABVCThing@@@Z.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeBerserk.h and the shared CThing, CTCCarrying and CTCWeapon in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_INLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON
#define FABLE_RETAIL_CTCWEAPON
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/EWeaponClass.h"
#include "engine/CTCCarrying.h"
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                              // after CThing.h: these two only give CTCWeapon::GetWeaponClass
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "engine/CTCWeapon.h"
#include "engine/NCreatureMode_CModeBerserk.h"
void NCreatureMode::CModeBerserk::FrameUpdate()
{
    CCharString group;
    if (CTCCarrying::IsThingCarryingMeleeWeapon(ParentThing)) {
        CTCCarrying* carrying;
        if (ParentThing.GetTC(TCI_CARRYING, &carrying)) {
            CThing* item = carrying->GetThingInPrimarySlot();
            if (item && !item->IsDead()) {
                CTCWeapon* weapon;
                if (item->GetTC(TCI_WEAPON, &weapon) && weapon->GetWeaponClass() == WC_HEAVY)
                    group = "BERSERK_WITH_HEAVY_SWORD";
                else
                    group = "BERSERK_WITH_SWORD";
            }
        }
        else
            group = "BERSERK_WITH_SWORD";
    }
    else
        group = "BERSERK_NO_WEAPON";
    bool changed;
    {
        CCharString previous(Filter.Group);
        changed = previous != group;
    }
    if (changed) {
        Filter.SetCurrentGroupName(group);
        OnDeactivate();
        OnActivate();
    }
    CModeStandBase::FrameUpdate();
}
