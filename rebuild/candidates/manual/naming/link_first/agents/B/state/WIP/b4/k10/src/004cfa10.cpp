// std::__uninitialized_copy for std::pair<float, CSubtitledMessage::CCameraTag> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@PAU12@@std@@YIPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CFA10, length 83 bytes (+ int3 padding), `ret 8`.
// Callers: the vector's _M_insert_overflow @ 0x004D1360 (calls @ 0x004D13BB / 0x004D142C), which names
//   this callee "__uninitialized_copy 0x004CFA10".
// Callees: none.
// Layout (Ego_r.pdb, as in the landed __uninitialized_fill_n twin @ 0x004CFA70): pair<float first +0x0,
//   CSubtitledMessage::CCameraTag second +0x4> = 28 bytes; CCameraTag is six enums (24 bytes).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
template std::pair<float, CSubtitledMessage::CCameraTag>* __fastcall std::__uninitialized_copy(std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, const std::__false_type&);
