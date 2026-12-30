// CTCInventoryWeapons::OnSerialise(CPersistContext& context, bool loading) -- persists the active weapons: on save, refreshes the active def indices, records whether each active weapon is carried in the primary slot and writes the confiscated / previously wielded weapon def names; on load, reads the carried flags and maps the def names back to global indices; both ways transfer the active def indices
// Leaf: ?OnSerialise@CTCInventoryWeapons@@MAEXAAVCPersistContext@@_N@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() called (0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C3A95, 1020 bytes, `ret 8`. Frame-pointer size TU: optimize("s", on).
// Callees: RefreshActiveWeaponData 0x005C30D3, CTCInventoryBase::OnSerialise 0x005BFD5E, CPersistContext saving test 0x004AEF50
//   (labelled IsBinary) / Transfer<bool>(name, value, default) 0x004045C0 / Transfer(name, bool*) 0x004107C0 / Transfer<CCharString>
//   0x00411010 / Transfer<CDefIndex>(name, CDefIndex&) 0x005CC300, IS_THING_ALIVE 0x004CC340, CBaseIntelligentPointer::GetPItem 0x00A01B50, bitset test
//   0x00410DE0, const LowerBound 0x004365B0 (carrying 0x46), CTCCarrying::IsCarryingThing 0x006A1060 / IsCarriedThingInPrimarySlot
//   0x006A1490, CGameDefinitionManager::Get 0x0044C6B0 / GetDefNameFromGlobalIndex 0x009ACCC0 / GetDefGlobalIndexFromName 0x009AD410,
//   CDefString::operator CCharString 0x00415DD0, CCharString 0x0099E4B0 / = 0x0099EFB0 / != 0x0099E960 / ~ 0x0099EAE0.
// Shape: VC7.1 homes the saved melee-carried bool in the dead `loading` slot and the load branch's two name strings in the dead
//   argument slots on its own; CDefString has a declared copy constructor so it comes back through a hidden pointer as retail.
// Layout: packed weapons block -- melee pointer +0x134 / def index +0x13C / carried +0x140, ranged pointer +0x141 / def index
//   +0x14C / carried +0x150; confiscated melee/ranged +0x160/+0x164, previously wielded +0x168/+0x16C; thing def index word +0x8C.
// NF188 (2026-11-20, q4510): the def-index members are CDefIndex (Ego_r.pdb CTCInventoryWeapons ActiveMeleeWeaponDefIndex /
//   ActiveRangedWeaponDefIndex) and the two transfers call the two-argument member template
//   ??$Transfer@VCDefIndex@@@CPersistContext@@QAEXPBDAAVCDefIndex@@@Z at 0x005CC300 (FableWin.pdb 0x0199627C; was the stand-in
//   ?Transfer@CPersistContext@@QAEXPBDPAJ@Z).
// NF196 (2026-11-20, q4492): the row-local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared
//   engine/CIntelligentPointer.h (members CIntelligentPointer<CThing>, the Ego_r.pdb member type) and the IS_THING_ALIVE template
//   declaration, as NF191 did for the sibling 0x005C30D3: the liveness tests bind the FableWin.pdb
//   ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z (was ?IS_THING_ALIVE@@YI_NABUCIntelligentPointer@@@Z).
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_REMOVEALLPRIMARY
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISSAVING_OUTOFLINE
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefIndex.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CTCCarrying.h"
#include "engine/CDefString.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPersistContext.h"
#include "engine/CTCInventoryWeapons.h"
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

void CTCInventoryWeapons::OnSerialise(CPersistContext& context, bool loading)
{
    RefreshActiveWeaponData();
    NInventory::CTCInventoryBase::OnSerialise(context, loading);
    if (context.IsSaving()) {
        if (IS_THING_ALIVE(PActiveMeleeWeapon))
            ActiveMeleeWeaponDefIndex = PActiveMeleeWeapon->GetDefGlobalIndex();
        else
            ActiveMeleeWeaponDefIndex = 0;
        if (IS_THING_ALIVE(PActiveRangedWeapon))
            ActiveRangedWeaponDefIndex = PActiveRangedWeapon->GetDefGlobalIndex();
        else
            ActiveRangedWeaponDefIndex = 0;
        bool meleeCarried = false;
        bool rangedCarried = false;
        const CTCCarrying* carrying;
        if (ParentThing->PeekTC(TCI_CARRYING, &carrying)) {
            if (PActiveMeleeWeapon.Get() && carrying->IsCarryingThing(*PActiveMeleeWeapon.Get()))
                meleeCarried = carrying->IsCarriedThingInPrimarySlot(*PActiveMeleeWeapon.Get());
            if (PActiveRangedWeapon.Get() && carrying->IsCarryingThing(*PActiveRangedWeapon.Get()))
                rangedCarried = carrying->IsCarriedThingInPrimarySlot(*PActiveRangedWeapon.Get());
        }
        context.Transfer("MeleeWeaponCarried", meleeCarried, false);
        context.Transfer("RangedWeaponCarried", rangedCarried, false);
        CCharString meleeName;
        if (ConfiscatedActiveMeleeWeaponDefIndex > 0)
            meleeName = CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(ConfiscatedActiveMeleeWeaponDefIndex);
        CCharString rangedName;
        if (ConfiscatedActiveRangedWeaponDefIndex > 0)
            rangedName = CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(ConfiscatedActiveRangedWeaponDefIndex);
        context.Transfer("ConfiscatedMeleeWeaponDefName", meleeName);
        context.Transfer("ConfiscatedRangedWeaponDefName", rangedName);
        if (PreviouslyWieldedMeleeWeaponDefIndex > 0)
            meleeName = CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(PreviouslyWieldedMeleeWeaponDefIndex);
        if (PreviouslyWieldedRangedWeaponDefIndex > 0)
            rangedName = CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(PreviouslyWieldedRangedWeaponDefIndex);
        context.Transfer("PreviouslyWieldedMeleeWeaponDefName", meleeName);
        context.Transfer("PreviouslyWieldedRangedWeaponDefName", rangedName);
    } else {
        context.Transfer("MeleeWeaponCarried", MeleeWeaponCarriedOnLoad);
        context.Transfer("RangedWeaponCarried", RangedWeaponCarriedOnLoad);
        CCharString meleeName;
        context.Transfer("ConfiscatedMeleeWeaponDefName", meleeName);
        if (meleeName != "")
            ConfiscatedActiveMeleeWeaponDefIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(meleeName);
        CCharString rangedName;
        context.Transfer("ConfiscatedRangedWeaponDefName", rangedName);
        if (rangedName != "")
            ConfiscatedActiveRangedWeaponDefIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(rangedName);
        context.Transfer("PreviouslyWieldedMeleeWeaponDefName", meleeName);
        if (meleeName != "")
            PreviouslyWieldedMeleeWeaponDefIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(meleeName);
        context.Transfer("PreviouslyWieldedRangedWeaponDefName", rangedName);
        if (rangedName != "")
            PreviouslyWieldedRangedWeaponDefIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(rangedName);
    }
    context.Transfer("ActiveMeleeWeaponDefIndex2", ActiveMeleeWeaponDefIndex);
    context.Transfer("ActiveRangedWeaponDefIndex2", ActiveRangedWeaponDefIndex);
}
// Template instances are compiled with the optimize mode at the end of the source. Their homes in Fable.exe (0x004365B0) are /O2 /Oy bodies,
// so the command-line mode is restored here.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
