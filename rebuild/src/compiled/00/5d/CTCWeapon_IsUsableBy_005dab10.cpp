// CTCWeapon::IsUsableBy(const CThing& thing) const: only creatures may use a weapon. Things of type 1, everything in the editor, things without hero experience and the weapon classes
// unarmed, light and projectile always may; a heavy weapon needs the berserk component or the stats of CHeroCombatDef::HeavyWeapons.
// Leaf: ?IsUsableBy@CTCWeapon@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DAB10, 179 bytes (`ret 4`), then a 4-entry jump table at 0x005DABC4. Name: all three PDBs.
// Callees: CTCBase::PeekComponent 0x00686D60 and CMainGameComponent::IsEditorActive (slot 9), CThingPlayerCreature::GetHeroCombatDef 0x006A98D0, the const LowerBound 0x004365B0
//   (PeekTC<const CTCHeroExperience> expanded), GetWeaponClass 0x005DA7F0, CHeroAbilityStatPackage::IsValid 0x00851B50 on CHeroCombatDef::HeavyWeapons +0x13C.
// Shape: the statements of FableWin.pdb's function (0x0239AF10); there the cast is GFDebugDynamicCast, a static cast in the release build. One `return false` for all.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_GETHEROCOMBATDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CHEROCOMBATDEF_HEAVYWEAPONS
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_GETWEAPONCLASS_DECL
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
// The unused instance of CThing::PeekTC<const CTCHeroExperience> has the bytes of its home 0x0058104F: size mode at the end of the file, the two functions it calls in the mode of their own homes.
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27    // 0x004365B0
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27               // 0x00410DE0
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EWeaponClass.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCWeapon.h"

bool CTCWeapon::IsUsableBy(const CThing& thing) const
{
    if (thing.GetTypeFlags() & 8) {
        if (thing.GetType() == 1 || PeekComponent().IsEditorActive())
            return true;
        const CHeroCombatDef& hero_combat_def = static_cast<const CThingPlayerCreature&>(thing).GetHeroCombatDef();
        const CTCHeroExperience* hero_experience;
        if (!thing.PeekTC(&hero_experience))
            return true;
        switch (GetWeaponClass()) {
        case WC_UNARMED:
        case WC_LIGHT:
        case WC_PROJECTILE:
            return true;
        case WC_HEAVY:
            return thing.HasTC(TCI_BERSERK) || hero_combat_def.HeavyWeapons.IsValid(*hero_experience);
        }
    }
    return false;
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // the template instances follow the mode at the end of the file
#endif
