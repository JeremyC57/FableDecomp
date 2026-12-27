// public: CThunderBattleDef & __thiscall CThunderBattleDef::operator=(CThunderBattleDef const &)
// Leaf: ??4CThunderBattleDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E45F7.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
// CBase_00431ed0_Derived_004e45f7::operator=(const CBase_00431ed0_Derived_004e45f7&) -- CBase_00431ed0::operator= @ 0x00431ED0, then 4 members copied in declaration order
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E45F7, oracle length 45 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call CBase_00431ed0::operator= ; mov eax,[edi+0x3c] ; mov [esi+0x3c],eax ; mov eax,[edi+0x40] ; mov [esi+0x40],eax ; mov eax,[edi+0x44] ; mov [esi+0x44],eax ; mov eax,[edi+0x48] ; mov [esi+0x48],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy-assignment of a class derived from CBase_00431ed0 (whose own operator= @ 0x00431ED0 is out of
// line): the base assignment runs first, then this class's 4 trailing members are copied in
// declaration order and `this` is returned. Member types are not recoverable beyond their sizes
// (`long` / `unsigned char`). The manifest label (`CThingBuildingDef::operator=`) is propagated;
// the class is named by its base. One of 14 bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThunderBattleDef.h"

CThunderBattleDef& CThunderBattleDef::operator=(const CThunderBattleDef& other)
{
    CParentDefClassBase::operator=(other);
    NumGetHitsBeforeStormAttack = other.NumGetHitsBeforeStormAttack;
    NumMissesBeforeStormAttack = other.NumMissesBeforeStormAttack;
    LightningDamage = other.LightningDamage;
    BattleChargeLevel = other.BattleChargeLevel;
    return *this;
}
