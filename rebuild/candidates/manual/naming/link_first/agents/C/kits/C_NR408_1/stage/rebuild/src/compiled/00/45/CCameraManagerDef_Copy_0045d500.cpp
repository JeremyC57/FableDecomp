// public: virtual void __thiscall CCameraManagerDef::Copy(CDefClassBase const *) -- assign the other definition to this one (a tail jump to operator= 0x0045D505)
// Leaf: ?Copy@CCameraManagerDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045D500.
// Name: both PDB name sets. operator= is only declared here, its own function is 0x0045D505.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CCAMERAMANAGERDEF_ASSIGN_DECL
#include "engine/CCameraManagerDef.h"

void CCameraManagerDef::Copy(const CDefClassBase* other)
{
    *this = *(const CCameraManagerDef*)other;
}
