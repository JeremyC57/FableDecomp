// CSalReverb::IsSoftware() const -- false: only the software reverb overrides it (0x00C54100 returns true)
// Leaf: ?IsSoftware@CSalReverb@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AC10, 3 bytes (xor al,al ; ret). Slot 3 of the vftables 0x012B95A8 (CSalReverb), 0x012B95C4 (CSalBaseReverb)
//   and 0x012BEDF4 (CSalOpenALReverb), inherited in the last two.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj and SalOpenALReverb.obj: same body, and all three tables there hold this one name.
#include "engine/CSalOpenALReverb.h"

bool CSalReverb::IsSoftware() const
{
    return false;
}
