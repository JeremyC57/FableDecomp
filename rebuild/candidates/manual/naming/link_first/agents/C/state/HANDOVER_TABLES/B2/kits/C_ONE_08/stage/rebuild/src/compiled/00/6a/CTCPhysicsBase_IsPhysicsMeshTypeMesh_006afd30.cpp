// CTCPhysicsBase::IsPhysicsMeshTypeMesh() const
// Leaf: ?IsPhysicsMeshTypeMesh@CTCPhysicsBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AFD30.
#define FABLE_RETAIL_CTCPHYSICSBASE_FLAT_ISPHYSICSMESHTYPE_ONE
#include "engine/CTCPhysicsBase.h"
class CThingPhysicsMeshInfo;
typedef const CThingPhysicsMeshInfo* (__fastcall* GetPhysicsMeshInfoFn)(const CTCPhysicsBase* physics);
struct CTCPhysicsBaseVTable {
    unsigned char        _pad_0x000[0x174];
    GetPhysicsMeshInfoFn GetPhysicsMeshInfo;       // slot 93
};

bool CTCPhysicsBase::IsPhysicsMeshTypeMesh() const
{
    return ((const CTCPhysicsBaseVTable*)__vftable)->GetPhysicsMeshInfo(this) != 0;
}
