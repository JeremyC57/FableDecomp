// Leaf: ??0?$vector@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@V?$allocator@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@2@@std@@QAE@ABV01@@Z
// STLport vector copy construction for the subtitle camera tags.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float,CSubtitledMessage::CCameraTag> Value;
template std::vector<Value>::vector(const std::vector<Value>&);