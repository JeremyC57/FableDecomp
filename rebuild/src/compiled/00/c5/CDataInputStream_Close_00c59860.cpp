// CSalBaseVoice::InitPlay() -- slot 17 of the GameCODA voice base vtable (0x012B5C10): clear the stop / release times and the parameter
//   flags, and set the status word to "starting" (1)
// Leaf: ?InitPlay@CSalBaseVoice@@MAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59860, thiscall, plain `ret`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release: SalSwBaseVoice.obj's InitPlay calls ?InitPlay@CSalBaseVoice@@MAEXXZ as its qualified
//   base call, exactly as retail 0x00C5A2A0 calls this body first; protected virtual). One source: descriptive_names basis
//   one-source:gamecoda-sdk. Was the stand-in ?Reset@CCodaVoice@@UAEXXZ (NFB22 flipb, SalSw wave step 03, R-NFB2-2 closure).
// Identity: slot 17 (+0x44) of the base vtable 0x012B5C10 (data reference 0x012B5C54) and of the derived tables 0x012B8CC8 / 0x012B8D48 /
//   0x012BEE40; the one code reference is the derived InitPlay 0x00C5A2A0.
// Model: `this` is engine/CSalBaseVoice.h: m_rtStop +0x18, m_rtRelease +0x20 (64-bit times, stored as two words each), m_ffStatus +0x28,
//   m_ffParams +0x2C.
#include "engine/CSalBaseVoice.h"

void CSalBaseVoice::InitPlay()
{
    m_rtStop = 0;
    m_rtRelease = 0;
    m_ffParams = 0;
    m_ffStatus = 1;
}
