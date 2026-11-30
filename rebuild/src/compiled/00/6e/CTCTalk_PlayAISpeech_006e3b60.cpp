// CTCTalk::PlayAISpeech(unsigned long sampleID, bool force, EDialogueLayer layer, bool b1, bool b2) -- plays a sample on the AI layer in this talker's own voice, only for a pure-AI speaker or when forced
// Leaf: ?PlayAISpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@K_NW4EDialogueLayer@NSpeechGainManager@@00@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CTCTalk.h FABLE_RETAIL_CTCTALK declaration with its nested ESpeechPlaybackResult; EDialogueLayer
// from engine/NSpeechGainManager.h (FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO, R489-3). NF551 moved the body off the
// row-local class / typedef models onto the header class (IsPureAISpeaker +0x34, DialogueVoice +0x38) on the landed sibling
// 0x006E3B30 preamble; the callee is the header's PDB PlaySpeech (index + voice) overload, 0x006E3890's own spelling.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E3B60, length 43 bytes (ret 14h via the callee).
// Callee: CTCTalk::PlaySpeech(unsigned long, const CCharString&, EDialogueLayer, bool, bool) @ 0x006E3890 (ret 14h).
// Shape: the same gate as the named overload @ 0x006E3B30 (result 1 when nothing is played). The forward has the same argument count
// as this function, so VC7.1 tail-jumps: it overwrites the dead `force` slot with &DialogueVoice and the ignored `layer` slot with
// the constant layer 1, keeps sampleID/b1/b2 in place and `jmp`s to PlaySpeech.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_PLAYSPEECH_OVERLOADS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"                     // CActiveDialogueInfo's CIntelligentPointer<CThing> needs the complete CThing
#include "engine/NSpeechGainManager.h"
#include "engine/CTCTalk.h"

CTCTalk::ESpeechPlaybackResult CTCTalk::PlayAISpeech(unsigned long sampleID, bool force, NSpeechGainManager::EDialogueLayer layer, bool b1, bool b2)
{
    if (!IsPureAISpeaker && !force)
        return SPEECH_PLAYBACK_FAILED_FINAL;
    return PlaySpeech(sampleID, DialogueVoice, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND, b1, b2);
}
