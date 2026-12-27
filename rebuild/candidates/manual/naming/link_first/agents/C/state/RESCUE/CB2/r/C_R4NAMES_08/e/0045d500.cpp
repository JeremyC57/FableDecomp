// public: virtual void __thiscall CCameraManagerDef::Copy(CDefClassBase const *)
// Leaf: ?Copy@CCameraManagerDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045D500.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CCAMERAMANAGERDEF_DEF_OVERRIDES
#include "engine/CCameraManagerDef.h"

void CCameraManagerDef::Copy(const CDefClassBase* other)
{
    *this = *(const CCameraManagerDef*)other;
}
