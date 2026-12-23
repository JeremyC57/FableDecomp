// CSalReverb::AddSwInput(const int*) -- empty default: no reverb of this build takes a software input
// Leaf: ?AddSwInput@CSalReverb@@UAEXPBH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C540E0, 3 bytes (ret 4). Slot 4 of the vftables 0x012B95A8 (CSalReverb), 0x012B95C4 (CSalBaseReverb),
//   0x012B89C8 (CSalSwReverb) and 0x012BEDF4 (CSalOpenALReverb), inherited in the last three.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj, SalSwReverb.obj and SalOpenALReverb.obj: same body, and all four tables there hold this one name.
#include "engine/CSalOpenALReverb.h"

void CSalReverb::AddSwInput(const int*)
{
}
