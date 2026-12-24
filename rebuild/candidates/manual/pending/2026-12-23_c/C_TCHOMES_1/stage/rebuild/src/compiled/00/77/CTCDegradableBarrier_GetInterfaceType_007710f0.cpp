// CTCDegradableBase::GetInterfaceType() const -- the component's interface type: 103 (0x67)
// Leaf: ?GetInterfaceType@CTCDegradableBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007710F0, 6 bytes (`mov eax,67h; ret`).
// Name: Ego_r.pdb and FableWin.pdb, which have this function for the base class only. Slot 21 of the class's own table 0x01287F2C (RTTI .?AVCTCDegradableBase@@);
//   CTCDegradableBarrier (0x0126A6A4) inherits it, and the row had the name of CTCDegradableBarrier before.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDegradableBase.h"

ETCInterfaceType CTCDegradableBase::GetInterfaceType() const
{
    return TCI_DEGRADABLE;
}
