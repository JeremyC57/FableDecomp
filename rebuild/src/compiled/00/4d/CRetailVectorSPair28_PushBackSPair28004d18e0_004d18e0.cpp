// CArray<std::pair<float, CSubtitledMessage::CCameraTag> >::push_back -- the inherited STLport 4.6 push_back expanded: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$CArray@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@@QAEXABU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D18E0, length 92 bytes.
// Callees: the reallocating insert @ 0x004D1360 (one element, `noTail` set) when the vector is full.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31   // vector::push_back expanded in place, as retail does
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
template void CArray<std::pair<float, CSubtitledMessage::CCameraTag> >::push_back(const std::pair<float, CSubtitledMessage::CCameraTag>&);
