// public: enum EWeaponClass __thiscall CTCWeapon::GetWeaponClass(void) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA7F0.
// Leaf: ?GetWeaponClass@CTCWeapon@@QBE?AW4EWeaponClass@@XZ
// Shape: a CDefPointer<const CWeaponDef> copy of WeaponDef (+0x0C), Class (+0x2C) read, the copy released.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "engine/EWeaponClass.h"
#include "engine/CDefPointer.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"
struct CWeaponDefPointer {                                  // CDefPointer<const CWeaponDef>; the release has no null test here
    const CWeaponDef* Object;
    CWeaponDefPointer(const CWeaponDef* object) : Object(object) { if (Object) Object->AddRef(); }
    ~CWeaponDefPointer() { if (Object->Release() == 0) Object->Delete(); }
};
EWeaponClass CTCWeapon::GetWeaponClass() const
{
    CWeaponDefPointer def(WeaponDef.Get());
    return def.Object->Class;
}
