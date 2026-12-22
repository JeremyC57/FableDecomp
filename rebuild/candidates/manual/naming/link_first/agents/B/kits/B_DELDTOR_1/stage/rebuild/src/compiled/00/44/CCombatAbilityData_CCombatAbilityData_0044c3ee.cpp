// Leaf: ??0CCombatAbilityData@@QAE@W4ECombatAbilityInterfaceType@@@Z
// CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType) -- frameless: vtable, 100% chance, -1s duration, 0s repeat wait, empty anim def-string, the interface type
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044C3EE, length 41 bytes.
// Callees: none. Vtable 0x01232484 = CCombatAbilityData (rtti-vtables.tsv).
// Names (2026-12-22, kit B_DELDTOR_1): Ego_r.pdb + FableWin.pdb; was CCombatAbilityData_Retail(long), whose made-up virtual stood in slot 0 of the table.
// Model: the shared engine/CCombatAbilityData.h. The zero float goes through `fldz ; fstp` while -1.0f is an immediate store, and the def string's -1 is `or dword ptr,-1`:
//   both are the size optimiser's choices (`#pragma optimize("s", on)`).
// CDefString is included above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant. The data class itself is included
//   under it: its deleting destructor in this unit is then retail's 29-byte form (0x0044C45E).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityData.h"

CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType interfaceType)
    : PercentageChance(100)
    , SecondsDuration(-1.0f)
    , SecondsToWaitBeforeRepeat(0.0f)
    , Anim()
    , InterfaceType(interfaceType)
{
}
