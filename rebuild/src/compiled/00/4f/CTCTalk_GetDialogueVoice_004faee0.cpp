// CTCTalk::GetDialogueVoice() const -- return this talker's reference-counted dialogue voice.
// Retail: Fable.exe 0x004FAEE0, 22 bytes. PDB places DialogueVoice at +0x38; the vtable slot
// and caller identify CTCTalk. The shared CTCTalk view is local because no generated header exists.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The shared header predates the retail user copy constructor. This ABI view adds that
//   real copy operation without changing the one-pointer CCharString lifetime/layout.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004faee0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
