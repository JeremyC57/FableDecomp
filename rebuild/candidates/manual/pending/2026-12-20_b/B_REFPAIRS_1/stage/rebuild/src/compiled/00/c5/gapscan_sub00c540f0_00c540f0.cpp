// CSalBaseReverb::GetFrame(short*) -- the base class has no frame to give; CSalOpenALReverb overrides it (0x00C71750)
// Leaf: ?GetFrame@CSalBaseReverb@@UAEXPAF@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C540F0, 3 bytes (ret 4). Slot 7 of the vftables 0x012B95C4 (CSalBaseReverb) and 0x012B89C8 (CSalSwReverb), inherited in the second.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj defines this symbol, in the last slot of the class's table; CSalSwReverb's table holds it too.
#include "engine/CSalOpenALReverb.h"

void CSalBaseReverb::GetFrame(short*)
{
}
