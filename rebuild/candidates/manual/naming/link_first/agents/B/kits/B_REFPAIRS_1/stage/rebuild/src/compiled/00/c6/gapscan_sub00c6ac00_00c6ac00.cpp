// CSalReverb::Release() -- nothing to release in the base class
// Leaf: ?Release@CSalReverb@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AC00, 1 byte (ret). Slot 2 of the vftables 0x012B95A8 (CSalReverb) and 0x012B95C4 (CSalBaseReverb), inherited in the second.
// Name: that of the derived classes' overrides in the same slot: slot 2 of 0x012B95C4 against slot 2 of 0x012B89C8 (0x00C54170 CSalSwReverb::Release)
//   and of 0x012BEDF4 (0x00C71820 CSalOpenALReverb::Release). The GameCODA 2.10 SDK has no body for the base class: there the slot is pure in both base tables.
#include "engine/CSalOpenALReverb.h"

void CSalReverb::Release()
{
}
