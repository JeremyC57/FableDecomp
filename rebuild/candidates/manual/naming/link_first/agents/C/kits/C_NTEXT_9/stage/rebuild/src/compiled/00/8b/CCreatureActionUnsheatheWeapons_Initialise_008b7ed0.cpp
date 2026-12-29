// CCreatureAction_UnsheatheWeapons::Initialise() -- ask whether the creature should play the unsheathe action for its weapon type (and whether it is really a sheathe), name the animation STANDARD_SHEATHE or STANDARD_UNSHEATHE, tell the creature's combat component which weapon type is being drawn, then the combat-action Initialise
// Leaf: ?Initialise@CCreatureAction_UnsheatheWeapons@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B7ED0, length 174 bytes (plain `ret`, virtual; also called directly by
// CCreatureAction_SummonerUnsheatheStrike::Initialise @ 0x008CB620).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +8, twice), the static __fastcall ShouldPlayUnsheatheWeaponAction(
// const CThingCreatureBase&, EUnsheatheWeaponType, bool&, bool&) 0x008B7CF0 (result dropped), CCharString(const char*, long)
// 0x0099EBF0 / ~CCharString 0x0099EAE0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0,
// CVectorMap::LowerBound 0x0040F020 (inline GetInterface 0x30: bit 16 of the present-bits dword +0x24),
// CCombatActionBase::Initialise 0x00857520 (direct base call, last).
// Layout: engine/CCreatureAction_UnsheatheWeapons.h (retail WeaponType +0x114; the debug build has it at +0x12C). The
// combat component, a local model here, keeps the weapon type being drawn at +0x6C.
// Shape: the creature goes through the intelligent pointer's inline Get(), so GetPItem runs before the
// plain arguments are pushed; only the sheathe flag is initialised (false); the literal is a ternary selected into eax before the string is
// built; the string is block-scoped, so the interface lookup key reuses its frame word; the absent-interface path skips
// the store.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_SHOULDPLAY_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"

class CTCCombat { public:
    unsigned char        _pad0[0x6c];
    EUnsheatheWeaponType UnsheathingWeaponType; // +0x6c
};

void CCreatureAction_UnsheatheWeapons::Initialise()
{
    bool sheathe = false;
    bool canUnsheathe;
    ShouldPlayUnsheatheWeaponAction(*PCreature.Get(), WeaponType, canUnsheathe, sheathe);
    {
        CCharString name(sheathe ? "STANDARD_SHEATHE" : "STANDARD_UNSHEATHE", -1);
        SetCombatAnimation(name);
    }
    CTCCombat* combat;
    if (PCreature.Get()->GetTC(TCI_COMBAT, &combat))
        combat->UnsheathingWeaponType = WeaponType;
    CCombatActionBase::Initialise();
}
