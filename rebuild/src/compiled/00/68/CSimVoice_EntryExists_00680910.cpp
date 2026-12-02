// CSimVoice::EntryExists tests for any sample under the specified speech category.
// Leaf: ?EntryExists@CSimVoice@@QBE_NW4EReactionSpeechType@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CSimVoice.h"

bool CSimVoice::EntryExists(EReactionSpeechType type) const {
    return Voices.Find(type) != Voices.end();
}
