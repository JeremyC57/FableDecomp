#ifndef FABLE_CSALHRTF_H
#define FABLE_CSALHRTF_H
#if defined(FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23) || defined(FABLE_RETAIL_FILTER3D)
// Original SalPlatformDbg CodeView S_GDATA32 g_HRTFMode:type1950; native143bc18.
// Enum spellings and values from the original SDK, not inferred numeric aliases.
enum HrtfMode {HRTF_NONE,HRTF_FULL,HRTF_FULL_HQ,HRTF_HORIZONTAL,HRTF_HORIZONTAL_HQ};
extern "C" HrtfMode g_HRTFMode;
#endif
#ifdef FABLE_RETAIL_FILTER3D
// The HRTF filter selection of the GameCODA SDK (Filter3d.obj, C source .\Sal\Win32\Filter3d.c; ApiHrtfFullHQ.obj). Names, types and
// linkage from the SDK's CodeView and symbol tables. Filter3d.c is C: every function and global has a plain C symbol.
// Difference to SDK 2.10: its FirFilter has 57 coefficients (116 bytes), retail's has 25 (52 bytes): 0x00C400D0 scales by 0x34, and
//   0x00C6D150 reads timeDelay at +0x32. The first 25 coefficients of the records compared are the same in both tables.
struct FirFilter {
    unsigned short coeff[25];                                   // +0x00
    unsigned short timeDelay;                                   // +0x32
};
extern "C" const FirFilter* g_pFilterLib;                       // 0x0143BC1C (speaker outputs)
extern "C" const FirFilter* g_pFilterLibHeadphones;             // 0x0143BC20

// 0x01443000, the start of retail's section _PDATA: 1111 directions, a left and a right record each. A file static in the SDK
//   (ApiHrtfFullHQ.obj filter44, FirFilter[2222], also in _PDATA).
extern "C" const FirFilter filter44[2222];
// 0x012B5E10: record index per direction, 121 azimuths by 31 elevations. A file static in the SDK; bytes identical to retail's.
extern "C" const unsigned short filterIndexTable[121 * 31];

extern "C" int __cdecl filter3dGetIndex(float fAzimuth, float fElevation);          // 0x00C3FF90 (a file static in the SDK)
extern "C" void __cdecl filter3dGetFilterPair(int iConfig, float fAzimuth, float fElevation, const FirFilter** ppLeftFilter,
                                              const FirFilter** ppRightFilter);     // 0x00C400D0
#endif
#endif
