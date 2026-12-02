#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/EReactionSpeechType.h"
#include "engine/CVectorMap.h"
#include <stdio.h>

typedef CVectorMap<EReactionSpeechType, long> VoiceMap;
extern template VoiceMap::const_iterator VoiceMap::LowerBound(const EReactionSpeechType&) const;

int main() {
    unsigned cases = 0;
    for (int length = 0; length <= 32; ++length) {
        for (int spacing = 1; spacing <= 3; ++spacing) {
            VoiceMap entries;
            for (int i = 0; i < length; ++i) {
                EReactionSpeechType key = static_cast<EReactionSpeechType>(2 + i / spacing);
                entries.push_back(VoiceMap::value_type(key, 2300 - i));
            }
            const VoiceMap& voice = entries;
            for (int n = 0; n <= 56; ++n) {
                EReactionSpeechType query = static_cast<EReactionSpeechType>(n);
                int expected = 0;
                while (expected < length && 2 + expected / spacing < n) ++expected;
                VoiceMap::const_iterator actual = voice.LowerBound(query);
                if (expected == length) {
                    if (actual != voice.end()) return 1;
                } else if (actual != voice.begin() + expected || actual->second != 2300 - expected) {
                    return 1;
                }
                ++cases;
            }
        }
    }
    if (cases != 5643) return 1;
    puts("006804c0_TEST PASS");
    return 0;
}
