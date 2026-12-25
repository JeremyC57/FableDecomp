// CTCDegradableBase::CTCDegradableBase(CThing& thing) -- CTCBase(thing), then this class's vtable and a null PDefinition
// Leaf: ??0CTCDegradableBase@@IAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EC850, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x01287F2C (RTTI .?AVCTCDegradableBase@@ : CTCBase); FableWin.pdb ??0CTCDegradableBase@@IAE@AAVCThing@@@Z (protected); caller the CTCDegradableBarrier ctor 0x007710D0 (landed); Ego_r.pdb PDefinition (CDefPointer<const CDegradableDef>) at +0x10.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family K017, representative 0x00702AA0): the base call, the vtable store, then the one zero store at 0x10
//   (an init-list zero or an embedded CDefPointer's inline default ctor) -- agent952 H073's TC ctor shape in a speed TU.
//   CTCBase is modelled locally as the landed G056/H073 rows do (engine/CTCBase.h has no constructor).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
class C3DVector;
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                 // the three hit handlers of the class
#define FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL
#define FABLE_RETAIL_CTCDEGRADABLEBASE_CTOR
#include "engine/CTCDegradableBase.h"
CTCDegradableBase::CTCDegradableBase(CThing& thing)
    : CTCBase(thing)
{
}
