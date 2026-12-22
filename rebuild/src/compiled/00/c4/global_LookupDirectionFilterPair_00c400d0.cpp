// filter3dGetFilterPair(int iConfig, float fAzimuth, float fElevation, const FirFilter** ppLeftFilter, const FirFilter** ppRightFilter) -- GameCODA: pick the HRTF filter library for the output configuration (1 headphones; 4 stereo; 8 quad and 64 5.1: the speaker library with the azimuth folded into -90..90 front/back), look up the direction's record and return it and the record after it, swapped for a negative azimuth; any other configuration returns nothing
// Leaf: _filter3dGetFilterPair
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C400D0, 175 bytes of code + a 4-entry jump table (0x00C40180) + a 64-entry byte index
//   table (0x00C40190): 256 bytes up to the next function 0x00C401D0 (SPLITS.tsv; the catalog's 528 runs over eight small
//   vector helpers 0x00C401D0..0x00C402C0). __cdecl, void.
// Name (one source): GameCODA SDK Filter3d.obj (C source Filter3d.c) _filter3dGetFilterPair with these parameters, 256 bytes with its
//   tables; the same switch, the same two globals and the same index call, over records of 116 bytes where retail has 52. No PDB has it.
//   The configuration is the audio master's (0x0143BC2C +0x1B8) or 4.
// Callees: filter3dGetIndex(float, float) 0x00C3FF90, the entry index of the 0x34-byte records.
// Data: g_pFilterLib 0x0143BC1C, g_pFilterLibHeadphones 0x0143BC20 (0x00C33770 sets both to the _PDATA table 0x01443000).
//   Float constants 90 / 180 / -90 / -180 / 0.
// Shape: a switch over the mode values (VC7.1 builds the byte index table over 1..64); `azimuth > 90` / `else if (azimuth < -90)`
//   fold the back hemisphere into the front; `azimuth >= 0.0f` lays the unswapped stores first.
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"

extern "C" void __cdecl filter3dGetFilterPair(int iConfig, float fAzimuth, float fElevation, const FirFilter** ppLeftFilter,
                                              const FirFilter** ppRightFilter)
{
    const FirFilter* pLib;
    switch (iConfig) {
    case 1:
        pLib = g_pFilterLibHeadphones;
        break;
    case 8:
    case 64:
        if (fAzimuth > 90.0f)
            fAzimuth = 180.0f - fAzimuth;
        else if (fAzimuth < -90.0f)
            fAzimuth = -180.0f - fAzimuth;
        // fall through
    case 4:
        pLib = g_pFilterLib;
        break;
    default:
        return;
    }
    unsigned int index = filter3dGetIndex(fAzimuth, fElevation);
    if (fAzimuth >= 0.0f) {
        *ppLeftFilter = &pLib[index];
        *ppRightFilter = &pLib[index + 1];
    } else {
        *ppRightFilter = &pLib[index];
        *ppLeftFilter = &pLib[index + 1];
    }
}
