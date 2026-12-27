// CMouse::SetHasInputFocus(bool) -- does nothing; CMouseDX has its own
// Leaf: ?SetHasInputFocus@CMouse@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A673A0, 3 bytes; slot 14 of CMouse's class table 0x0129DBC4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"

void CMouse::SetHasInputFocus(bool)
{
}
