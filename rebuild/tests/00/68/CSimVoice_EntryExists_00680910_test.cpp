#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/CSimVoice.h"
#include <stdio.h>
#include <stdlib.h>

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CInitBaseClass::CInitBaseClass() : Valid(false) {}
CInitBaseClass::~CInitBaseClass() {}
void CInitBaseClass::Validate() const { abort(); }

int main() {
    unsigned cases = 0;
    for (unsigned interval = 1; interval <= 5; ++interval) {
        for (unsigned repetitions = 1; repetitions <= 3; ++repetitions) {
            CSimVoice voice;
            bool expected[MAX_NO_REACTION_SPEECH_TYPES + 1] = {};
            for (unsigned group = 0; group <= 10; ++group) {
                for (unsigned key = 0; key <= MAX_NO_REACTION_SPEECH_TYPES; ++key) {
                    const CSimVoice& receiver = voice;
                    if (receiver.EntryExists(static_cast<EReactionSpeechType>(key)) != expected[key]) return 1;
                    ++cases;
                }
                unsigned insertedKey = 1 + interval * group;
                expected[insertedKey] = true;
                for (unsigned copy = 0; copy < repetitions; ++copy) {
                    voice.Voices.push_back(std::make_pair(static_cast<EReactionSpeechType>(insertedKey), long(9000 - group * 3 - copy)));
                }
            }
        }
    }
    if (cases != 9405) return 1;
    puts("00680910_TEST PASS");
    return 0;
}
