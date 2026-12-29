// std::__uninitialized_copy(CSubtitledMessage::CCameraTag* first, CSubtitledMessage::CCameraTag* last, CSubtitledMessage::CCameraTag* result, const __false_type&) -- copy-construct a run of 24-byte camera tags into raw storage
// Leaf: ??$__uninitialized_copy@PAVCCameraTag@CSubtitledMessage@@PAV12@@std@@YIPAVCCameraTag@CSubtitledMessage@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00718390, length 74 bytes (+ int3 padding). __fastcall (first ecx, last edx), `ret 8`.
// Called twice by vector<CCameraTag>::_M_insert_overflow 0x007196D0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

template CSubtitledMessage::CCameraTag* __fastcall std::__uninitialized_copy<CSubtitledMessage::CCameraTag*, CSubtitledMessage::CCameraTag*>(
    CSubtitledMessage::CCameraTag*, CSubtitledMessage::CCameraTag*, CSubtitledMessage::CCameraTag*, const std::__false_type&);
