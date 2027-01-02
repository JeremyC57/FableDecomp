// CArray<CLipSyncPhoneme>::push_back(const CLipSyncPhoneme&) -- the push_back of the vector below it, expanded
// Leaf: ?push_back@?$CArray@VCLipSyncPhoneme@@@@QAEXABVCLipSyncPhoneme@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4AB10, 78 bytes, thiscall, `ret 4`; no caller and no stored address in Fable.exe.
// Name: Ego_r.pdb and FableWin.pdb, lib_speech_analyser.obj. engine/CArray.h has it as a call of vector::push_back 0x00A4A8C0, whose name this address had before; VC7.1 expands the
//   call, so the two have the same bytes, and writes the vector's first. Callees: the copy constructor of CCharString 0x0099EC30, vector::_M_insert_overflow 0x00A4A710.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "engine/CArray.h"
#include "fable_string.h"
#include "engine/CLipSyncPhoneme.h"
template void CArray<CLipSyncPhoneme>::push_back(const CLipSyncPhoneme&);
