// public: virtual bool __thiscall CThingCreatureBase::IsIndestructible(void) const
// Leaf: ?IsIndestructible@CThingCreatureBase@@UBE_NXZ
// Retail: Fable.exe @ 0x00661FC0, 16 bytes, thiscall plain `ret`, bool in al.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define CThingCreatureBase CThingCreatureBaseDonor
#include "engine/CThingCreatureBase.h"
#include <stddef.h>
#undef CThingCreatureBase

class CThingCreatureDef {                                   // partial view, retail offsets
public:
    unsigned char _pad000[0x148];
    bool LeaveDeadCreature : 1;                             // +0x148 bit 0
    bool AbleToStrafe : 1;
    bool CreateDummyOnDeath : 1;
    bool ImmuneToAttack : 1;
    bool UseMeleeWeaponAsDefault : 1;
    bool UnsheatheWeaponsAutomatically : 1;
    bool IsWillable : 1;                                    // bit 6
    bool IsIndestructible : 1;                              // bit 7
};

class CThingCreatureBase {
public:
    unsigned char _pad04[offsetof(CThingCreatureBaseDonor, PDef_Object) - 4];
    void* PDef_Object;
    const CThingCreatureDef* PeekDef() const { return (const CThingCreatureDef*)PDef_Object; }
    virtual bool IsIndestructible() const;                          // virtual slot 67 in retail
};

bool CThingCreatureBase::IsIndestructible() const
{
    return PeekDef()->IsIndestructible;
}
