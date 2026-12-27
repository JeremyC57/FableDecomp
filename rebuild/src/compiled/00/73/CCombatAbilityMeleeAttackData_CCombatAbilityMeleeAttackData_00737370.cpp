// CCombatAbilityMeleeAttackData::CCombatAbilityMeleeAttackData(const CCombatAbilityMeleeAttackData&) -- the memberwise copy
// Leaf: ??0CCombatAbilityMeleeAttackData@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737370, 69 bytes, thiscall, `ret 4`, returns this.
// Name: FableWin.pdb and Ego_d.pdb. It stores the class tables 0x01232484 (CCombatAbilityData) and 0x01232498 (CCombatAbilityMeleeAttackData), RTTI.
// The class records of Ego_r.pdb and FableWin.pdb mark the copy constructor compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Shape: the class table of the base is stored too: the words that are read after it may lie in this object.
// Settings: this function is compiled for speed. The deleting destructors 0x0044C45E and 0x0044FC80 have 29 bytes made for size, and VC7.1 compiles them under the setting
//   where the class is defined, so the size setting covers the header only.
// Model: the shared engine/CCombatAbilityMeleeAttackData.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA_IMPLICIT_COPY
#pragma optimize("s", on)
#include "engine/CCombatAbilityMeleeAttackData.h"
#pragma optimize("", on)

inline void* __cdecl operator new(unsigned int, void* where) { return where; }

void CopyMeleeAttackDataInto_00737370(void* where, const CCombatAbilityMeleeAttackData& other)
{
    new (where) CCombatAbilityMeleeAttackData(other);
}
