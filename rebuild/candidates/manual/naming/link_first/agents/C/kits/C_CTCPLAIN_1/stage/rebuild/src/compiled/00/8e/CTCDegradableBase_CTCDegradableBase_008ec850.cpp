// CTCDegradableBase::CTCDegradableBase(CThing& thing) -- the component base and no definition yet
// Leaf: ??0CTCDegradableBase@@IAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EC850, 32 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800.
// Class table: 0x01287F2C.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTCDEGRADABLEBASE_CTOR
#define FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCDegradableBase.h"

CTCDegradableBase::CTCDegradableBase(CThing& thing)
    : CTCBase(thing)
{
}
