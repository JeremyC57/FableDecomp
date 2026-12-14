// Leaf: ??$_Destroy@VCLipSyncFrameData@@@std@@YIXPAVCLipSyncFrameData@@@Z
// Flags: /O2 /Oy /W3 /Gr
// FableWin 03116D00, lib_lipsync_data_bank.obj. The single-element
// destroy follows the deleting destructor and precedes __destroy_aux.
// See ORDER.tsv for the other equal 49-byte candidates.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "engine/CLipSyncFrameData.h"

template void FABLE_FASTCALL std::_Destroy(CLipSyncFrameData*);
