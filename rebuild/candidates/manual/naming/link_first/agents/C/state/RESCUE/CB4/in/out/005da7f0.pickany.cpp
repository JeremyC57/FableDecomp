// public: enum EWeaponClass __thiscall CTCWeapon::GetWeaponClass(void) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA7F0.
// Leaf: ?GetWeaponClass@CTCWeapon@@QBE?AW4EWeaponClass@@XZ
// Shape: a CDefPointer<const CWeaponDef> copy of WeaponDef (+0x0C), Class (+0x2C) read, the copy released (the release through the pointee: no second null test).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
// Home: retail expands the function in other units (0x005DAA40 carries the same inline copy), so this is its COMDAT copy.
#include "engine/EWeaponClass.h"
#include "engine/CDefPointer.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"
inline EWeaponClass CTCWeapon::GetWeaponClass() const
{
    CDefPointer<const CWeaponDef> def(WeaponDef);
    return def->Class;
}

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline function out. Internal to this TU, never called.
EWeaponClass (CTCWeapon::*EmitGetWeaponClass())() const { return &CTCWeapon::GetWeaponClass; }
}
