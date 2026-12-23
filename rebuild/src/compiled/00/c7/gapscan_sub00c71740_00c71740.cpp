// CSalOpenALReverb::Process() -- empty: the reverb runs in the EAX driver, nothing is mixed in software
// Leaf: ?Process@CSalOpenALReverb@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71740, 1 byte (ret). Slot 6 of the vftable 0x012BEDF4, its only reference; pure in both base tables.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenALReverb.obj has this body and name in the slot after Update.
#include "engine/CSalOpenALReverb.h"

void CSalOpenALReverb::Process()
{
}
