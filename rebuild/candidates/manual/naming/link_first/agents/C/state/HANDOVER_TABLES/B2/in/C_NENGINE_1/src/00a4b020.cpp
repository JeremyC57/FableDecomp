// std::vector<CLipSyncFrameData>::_M_fill_insert(iterator position, size_type n, const CLipSyncFrameData& x) -- STLport 4.6: with room, shift the tail by n and assign or construct copies of x; without, grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCLipSyncFrameData@@V?$allocator@VCLipSyncFrameData@@@std@@@std@@QAEXPAVCLipSyncFrameData@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4B020, 300 bytes, thiscall, `ret 0Ch`.
// Callers: the two-argument resize 0x00A4B160 and CLipSyncSampleData::ReadFromFile 0x00A495F0 (CLipSyncSampleData::FrameData).
// Callees: vector<CLipSyncPhoneme>::vector(const vector&) 0x00A49C60 and CLipSyncFrameData::~CLipSyncFrameData 0x006E54D0 (the local copy of x),
//   __uninitialized_copy 0x00A4AA10, uninitialized_fill_n 0x00A4AA70, __copy_backward 0x00A4AAC0, fill 0x00A4AD80, _M_insert_overflow 0x00A4AF00.
// Shape: the shared header's _M_fill_insert on the shared element types. The unit is compiled with /Gr: without it the function differs.
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "fable_string.h"
#include "engine/CLipSyncFrameData.h"
template void std::vector<CLipSyncFrameData>::_M_fill_insert(CLipSyncFrameData*, unsigned int, const CLipSyncFrameData&);
