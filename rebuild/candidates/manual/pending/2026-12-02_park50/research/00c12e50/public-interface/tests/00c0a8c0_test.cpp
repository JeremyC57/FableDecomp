#include <stdio.h>
#include <string.h>
#include <assert.h>
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

// The fixture constructs the public options record. The setter comes from a separate production object.
LHA::CEventPlayOptions::CEventPlayOptions() {}
static LHA::CEventPlayOptions* active;
static unsigned int expectedIndex, calls;
static bool expectedSet;

void __fastcall SetMaskBit8(unsigned long index, bool set, unsigned short* value, unsigned short* touched)
{
    assert(index == expectedIndex && set == expectedSet && active);
    assert(value == &active->Params.PitchSendFaders);
    assert(touched == &active->WhichPitchSendFaders);
    assert(*value == 0 && *touched == 0);
    *value = 0xabcd;
    *touched = 0x1439;
    ++calls;
}

int main()
{
    unsigned int cases = 0;
    for (unsigned int i = 0; i < 256; ++i) {
        for (int state = 0; state < 2; ++state) {
            LHA::CEventPlayOptions options;
            memset(&options, 0, sizeof(options));
            options.EmitterId = i + 17;
            options.WhichParams = static_cast<unsigned short>(0x4639 ^ i);
            LHA::CEventPlayOptions expected;
            memcpy(&expected, &options, sizeof(expected));
            expected.Params.PitchSendFaders = 0xabcd;
            expected.WhichPitchSendFaders = 0x1439;
            active = &options;
            expectedIndex = (i & 128) ? 0xffffff00u + i : i;
            expectedSet = state != 0;
            calls = 0;
            options.OverridePitchFaderSend(expectedIndex, expectedSet);
            assert(calls == 1 && !memcmp(&options, &expected, sizeof(options)));
            ++cases;
        }
    }
    printf("00c0a8c0_TEST PASS %u cases\n", cases);
    return 0;
}
