#include <stdio.h>
#include <string.h>
#include <assert.h>
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

// The fixture constructs the public options record. The setter comes from a separate production object.
LHA::CEventPlayOptions::CEventPlayOptions() {}
int main()
{
    unsigned int cases = 0;
    for (unsigned int i = 0; i < 256; ++i) {
        for (unsigned int j = 0; j < 2; ++j) {
            LHA::CEventPlayOptions options;
            memset(&options, 0, sizeof(options));
            options.EmitterId = i + 17;
            options.UserData = i * 397;
            options.WhichParams = static_cast<unsigned short>((253 * i) ^ 0x5a35);
            options.WhichCallbacks = static_cast<unsigned short>(~i);
            LHA::CEventPlayOptions expected;
            memcpy(&expected, &options, sizeof(expected));
            const bool value = (j & 1) != 0;
            expected.WhichParams |= 0x80;
            expected.Params.Interruptable = value;
            options.OverrideInterruptable(value);
            assert(!memcmp(&options, &expected, sizeof(options)));
            ++cases;
        }
    }
    printf("00c0a880_TEST PASS %u cases\n", cases);
    return 0;
}
