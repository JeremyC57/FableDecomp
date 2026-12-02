// Const lower bound on the sorted speech-type/sample entries in CSimVoice.
// Leaf: ?LowerBound@?$CVectorMap@W4EReactionSpeechType@@JV?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@@QBEPBU?$pair@W4EReactionSpeechType@@J@std@@ABW4EReactionSpeechType@@@Z
// Flags: /O2 /Oy /W3
#include "engine/EReactionSpeechType.h"
#include "engine/CVectorMap.h"

typedef CVectorMap<EReactionSpeechType, long> VoiceMap;
template VoiceMap::const_iterator VoiceMap::LowerBound(const EReactionSpeechType&) const;
