// std::_Construct(CLipSyncPhoneme*, const CLipSyncPhoneme&) -- STLport 4.6 _construct.h
// Leaf: ??$_Construct@VCLipSyncPhoneme@@V1@@std@@YIXPAVCLipSyncPhoneme@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A48650; unreferenced in retail (no call, no data).
// Identity: the null test, one CCharString copy (0x0099EC30) and two words; the lip sync object's phoneme (Symbol, ID, Weight).
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CLipSyncPhoneme.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(CLipSyncPhoneme*, const CLipSyncPhoneme&);
