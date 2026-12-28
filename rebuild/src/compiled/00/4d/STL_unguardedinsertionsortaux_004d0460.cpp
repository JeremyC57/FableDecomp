// void std::__unguarded_insertion_sort_aux<std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>>(std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag> *
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@U12@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@std@@YIXPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@00V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0460, 132 bytes (+ int3 padding), `ret 8`.
// Callers: 0x004D0A50 (__unguarded_insertion_sort) and 0x004D1AE0 (__final_insertion_sort), both reached from Sort() of the vector map, 0x004D2640. No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CSubtitledMessage::CCameraTag> CTagPair;
template void __fastcall std::__unguarded_insertion_sort_aux(std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>);
