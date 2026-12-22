// std::vector<std::pair<float, CSubtitledMessage::CCameraTag> >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@V?$allocator@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@2@@std@@QAEXABU?$pair@MVCCameraTag@CSubtitledMessage@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D18E0, length 92 bytes.
// Callees: the reallocating insert @ 0x004D1360 (one element, `noTail` set) when the vector is full.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
template void std::vector<std::pair<float, CSubtitledMessage::CCameraTag> >::push_back(const std::pair<float, CSubtitledMessage::CCameraTag>&);
