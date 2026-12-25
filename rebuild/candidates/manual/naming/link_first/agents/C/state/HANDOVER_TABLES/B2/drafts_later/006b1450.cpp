// CTCPhysicsBase::GetRHSet(float interpolation) const -- the base physics body has no orientation of its own: return a copy of the default right-handed set
// Leaf: ?GetRHSet@CTCPhysicsBase@@UBE?AVCRightHandedSet@@M@Z
// Name: slot 71 of the class table 0x0125D2C4 of CTCPhysicsBase, in the virtual function order of both PDBs; CTCPhysicsStandard 0x00723C80 and
//   CTCPhysicsRigidBody 0x00759B40 override it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B1450, 60 bytes, thiscall. Callees: none. Global: DummyRHSet 0x0137F9B4 (24 bytes: Up, Forward).
// Shape: C3DVector has a memberwise copy constructor of its own and CRightHandedSet copies implicitly: the first float goes
//   through the x87 (`fld ; fstp`), the remaining five dwords through ecx/edx.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_DUMMYRHSET
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;                           // +0x00
    C3DVector Forward;                      // +0x0c
    CRightHandedSet() { }
};
#include "engine/CTCPhysicsBase.h"

CRightHandedSet CTCPhysicsBase::GetRHSet(float) const
{
    return DummyRHSet;                      // 0x0137F9B4 (FableWin.pdb dynamic initializer)
}
