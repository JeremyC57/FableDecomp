// CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const
// Leaf: ?IsPhysicsMeshTypeCylinder@CTCPhysicsBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B0170.
#define FABLE_RETAIL_CTCPHYSICSBASE_FLAT_ISPHYSICSMESHTYPE_ONE
#include "engine/CTCPhysicsBase.h"
class CThingPhysicsMeshInfo;
typedef const CThingPhysicsMeshInfo* (__fastcall* GetPhysicsMeshInfoFn)(const CTCPhysicsBase* physics);
struct CTCPhysicsBaseVTable {
    unsigned char        _pad_0x000[0x174];
    GetPhysicsMeshInfoFn GetPhysicsMeshInfo;       // slot 93
};
struct CPhysicsMeshTypeView {
    unsigned char _pad_0x00[0x6c];
    unsigned char Flags;
};

bool CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const
{
    if (((const CTCPhysicsBaseVTable*)__vftable)->GetPhysicsMeshInfo(this) == 0 &&
        (((const CPhysicsMeshTypeView*)sub)->Flags & 8))
        return true;
    return false;
}
