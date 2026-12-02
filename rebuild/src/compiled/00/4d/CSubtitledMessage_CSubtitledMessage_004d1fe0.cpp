// CSubtitledMessage::CSubtitledMessage(const CSubtitledMessage& other) -- memberwise copy: bank, index, 3D flag, text, narrator and the three tag vector maps
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D1FE0, 119 bytes. Callees: CWideString(const CWideString&) @ 0x0099B720,
//          CCharString(const CCharString&) @ 0x0099EC30, the three STLport tag-vector copy constructors
//          @ 0x004D07A0 (attitude), 0x004D0830 (animation), 0x004D08A0 (camera).
// Shape: the compiler-generated memberwise copy; each CVectorMap copies its vector, nothing for the empty comparator, then the Dirty byte (+0x0d).
// Leaf: ??0CSubtitledMessage@@QAE@ABV0@@Z
// Names (wfr3 C08): moved off the row-local CSubtitledMessage / CVectorMap / CTagVector / CWideString / CCharString models onto
//   engine/CSubtitledMessage.h (FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30 declares this copy constructor; the 0x44-byte retail members),
//   engine/CVectorMap.h (CArray<pair<K,V> > over the STLport vector) and fable_string.h, with the STLport vector copy constructor
//   declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: retail calls each tag vector's out of line), so the three tag copies bind
//   ??0?$vector@U?$pair@MW4EConversationAttitude@@@std@@V?$allocator@U?$pair@MW4EConversationAttitude@@@std@@@2@@std@@QAE@ABV01@@Z and
//   its CCharString / CCameraTag twins (were ??0?$CTagVector@...@@QAE@ABU0@@Z).
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "fable_string.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

CSubtitledMessage::CSubtitledMessage(const CSubtitledMessage& other)
    : PSpeechBank(other.PSpeechBank), SpeechIndex(other.SpeechIndex), Speech3D(other.Speech3D),
      Text(other.Text), Narrator(other.Narrator), AttitudeTags(other.AttitudeTags),
      AnimationTags(other.AnimationTags), CameraTags(other.CameraTags)
{
}