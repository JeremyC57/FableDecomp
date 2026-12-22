// std::__uninitialized_fill_n for std::pair<float, CSubtitledMessage::CCameraTag> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@IU12@@std@@YIPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x004CFA70, 80 bytes, `ret 8`: __fastcall (first ecx -> eax, n edx; x and the empty tag by
// reference on the stack), returning the end pointer in eax. Only call site 0x004D1410.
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
template std::pair<float, CSubtitledMessage::CCameraTag>* __fastcall std::__uninitialized_fill_n(std::pair<float, CSubtitledMessage::CCameraTag>*, unsigned int, const std::pair<float, CSubtitledMessage::CCameraTag>&, const std::__false_type&);
