// CTCPlot::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCPlot@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB44B, 6 bytes, slot 21 of the class table 0x012409B4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCPlot.h"
#pragma optimize("s", on)

ETCInterfaceType CTCPlot::GetInterfaceType() const
{
    return TCI_PLOT;
}
