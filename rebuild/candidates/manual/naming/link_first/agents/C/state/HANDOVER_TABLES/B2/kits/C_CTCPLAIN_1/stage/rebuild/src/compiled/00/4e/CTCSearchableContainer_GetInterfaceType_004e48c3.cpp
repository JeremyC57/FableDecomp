// CTCContainer::GetInterfaceType() const -- TCI_CONTAINER
// Leaf: ?GetInterfaceType@CTCContainer@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E48C3, 4 bytes.
// Name: FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCContainer.h"
#pragma optimize("s", on)

ETCInterfaceType CTCContainer::GetInterfaceType() const
{
    return TCI_CONTAINER;
}
