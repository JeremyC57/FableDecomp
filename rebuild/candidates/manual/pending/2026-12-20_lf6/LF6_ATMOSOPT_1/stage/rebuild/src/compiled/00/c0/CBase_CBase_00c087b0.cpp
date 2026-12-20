// LHA::CInitialiseAtmosOptions::CInitialiseAtmosOptions() -- the atmos-system options start with no game map
// Leaf: ??0CInitialiseAtmosOptions@LHA@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C087B0, oracle length 9 bytes: mov eax,ecx ; mov dword ptr [eax],0 ; ret.
// Name (LF6 link-first, HOLDS line 00c087b0, MC4_SND_2 NAME_FIXES): FableWin TPI 0x70B76 / 0x70B7B declares the default constructor of
//   LHA::CInitialiseAtmosOptions (out of line); the landed callers CSoundManagerLH::InitAtmos 0x00A3E850 and StopAllAtmos 0x00A3E920 bind
//   ??0CInitialiseAtmosOptions@LHA@@QAE@XZ here. No public-symbol set lists it (descriptive line, basis one-source:fablewin-tpi-ctor).
//   Was a gap-scan `Init` member on a placeholder class, a spelling other rows also define (group 1 collision).
// Form: the out-of-line constructor the shared engine/LHA_CSystem.h declares (opt-in FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR): GameMap +0x00 = 0.
#define FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR
#include "engine/LHA_CSystem.h"
LHA::CInitialiseAtmosOptions::CInitialiseAtmosOptions()
    : GameMap(0)
{
}
