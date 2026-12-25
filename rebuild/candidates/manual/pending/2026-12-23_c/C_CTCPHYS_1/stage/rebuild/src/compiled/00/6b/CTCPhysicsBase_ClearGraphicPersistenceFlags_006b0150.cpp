// CTCPhysicsBase::OnDroppedFromUpdateList() -- if the parent thing has a graphic appearance, reset its active persistence flags (argument 0 = the def default)
// Leaf: ?OnDroppedFromUpdateList@CTCPhysicsBase@@UAEXXZ
// Name: slot 45 of the class table 0x0125D2C4 of CTCPhysicsBase, in the virtual function order of both PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B0150, 18 bytes, thiscall.
// Callees: NGraphicAppearance::CTCGraphicAppearance::SetActivePersistenceFlags @ 0x004BFFD0 (0 = take the value from the def).
// Shape: the pointer read into ecx, null-tested, then the call with the zero pushed; no tail call (a `push`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void SetActivePersistenceFlags(unsigned long flags);   // 0x004BFFD0
};
}

void CTCPhysicsBase::OnDroppedFromUpdateList()
{
    NGraphicAppearance::CTCGraphicAppearance* appearance = ParentThing->GetTCGraphicAppearance();
    if (appearance)
        appearance->SetActivePersistenceFlags(0);
}
