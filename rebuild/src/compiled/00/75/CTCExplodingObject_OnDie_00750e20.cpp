// CTCExplodingObject::OnDie() -- the object explodes when it dies
// Leaf: ?OnDie@CTCExplodingObject@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00750E20, 5 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCExplodingObject::Explode 0x00750DD0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCEXPLODINGOBJECT_PASS22
#define FABLE_RETAIL_VT_CTCEXPLODINGOBJECT
#include "engine/ETCInterfaceType.h"
#include "engine/CTCExplodingObject.h"

void CTCExplodingObject::OnDie()
{
    Explode();
}
