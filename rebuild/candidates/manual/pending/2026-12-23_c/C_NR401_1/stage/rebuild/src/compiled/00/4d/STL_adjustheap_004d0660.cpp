// void std::__adjust_heap<std::pair<float, CSubtitledMessage::CCameraTag> *, int, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>>(std::pair<float, CSubtitledMessage::CCameraTag> *, int, int, std::pair<float, CSubtitledMessage::CCameraTag>, CK
// Leaf: ??$__adjust_heap@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@HU12@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@std@@YIXPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@HHU10@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0660, 190 bytes, `ret 24h`.
// Callers: 0x004D0BBA and 0x004D0CFE (__make_heap and __pop_heap of the same element), 0x004D176A (sort_heap). Callee: __push_heap 0x004CFEB0.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CSubtitledMessage::CCameraTag> CTagPair;
template void __fastcall std::__adjust_heap(std::pair<float, CSubtitledMessage::CCameraTag>*, int, int, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>);
