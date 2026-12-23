// CSalReverb::Create(CSalPlatform*) -- marks the reverb inactive (byte +4) and returns 0 (no error); the platform is not read
// Leaf: ?Create@CSalReverb@@UAEHPAVCSalPlatform@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6ABF0, 9 bytes: mov byte ptr [ecx+4],0 ; xor eax,eax ; ret 4. Slot 1 of the vftables 0x012B95A8 (CSalReverb)
//   and 0x012B95C4 (CSalBaseReverb), inherited in the second.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj defines this symbol, and both base tables there hold it.
#include "engine/CSalOpenALReverb.h"

int CSalReverb::Create(CSalPlatform*)
{
    m_bActive = false;
    return 0;
}
