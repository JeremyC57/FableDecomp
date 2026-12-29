// std::__uninitialized_fill_n(CSubtitledMessage::CCameraTag* first, unsigned int n, const CSubtitledMessage::CCameraTag& x, const __false_type&) -- copy-construct n camera tags into raw storage
// Leaf: ??$__uninitialized_fill_n@PAVCCameraTag@CSubtitledMessage@@IV12@@std@@YIPAVCCameraTag@CSubtitledMessage@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007183E0. Called by vector<CCameraTag>::_M_insert_overflow 0x007196D0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

template CSubtitledMessage::CCameraTag* __fastcall std::__uninitialized_fill_n<CSubtitledMessage::CCameraTag*, unsigned int, CSubtitledMessage::CCameraTag>(
    CSubtitledMessage::CCameraTag*, unsigned int, const CSubtitledMessage::CCameraTag&, const std::__false_type&);
