// CSalOpenALReverb::Create(CSalPlatform*) -- marks the reverb active (byte +4) and returns 0 (no error); the platform is not read
// Leaf: ?Create@CSalOpenALReverb@@UAEHPAVCSalPlatform@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71730, 9 bytes: mov byte ptr [ecx+4],1 ; xor eax,eax ; ret 4. Slot 1 of the vftable 0x012BEDF4, its only reference.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenALReverb.obj has this body under this name (its flag is at +0xC, behind the later CCodaObject list base).
#include "engine/CSalOpenALReverb.h"

int CSalOpenALReverb::Create(CSalPlatform*)
{
    m_bActive = true;
    return 0;
}
