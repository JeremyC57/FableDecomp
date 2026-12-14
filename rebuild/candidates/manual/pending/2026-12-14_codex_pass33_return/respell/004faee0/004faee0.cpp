// Leaf: ?GetDialogueVoice@CTCTalk@@QBE?AVCCharString@@XZ
// Flags: /O2 /Oy /W3
// FableWin 01C9F740 returns CCharString by value from the field at +38.
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTalk.h"

// Fidelity: scaffolding, not retail. Retain the inline getter from the shared header.
namespace {
typedef CCharString (CTCTalk::*VoiceGetter)() const;
VoiceGetter KeepVoiceGetter() { return &CTCTalk::GetDialogueVoice; }
}
