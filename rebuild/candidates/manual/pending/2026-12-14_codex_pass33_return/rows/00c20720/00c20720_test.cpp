#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"

// CheckState reads only the state word, with no virtual dispatch.
union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
int main() {
    EventImage image, before;
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(image.bytes);
    const long expectedStates[] = { -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 65535, -2147483647L, 2147483647L };
    unsigned int cases = 0;
    for (unsigned long state = 0; state <= 65535; ++state) {
        memset(&image, (unsigned char)(state * 37u + 11u), sizeof(image));
        event->State = (unsigned short)state;
        before = image;
        for (unsigned int j = 0; j < sizeof(expectedStates) / sizeof(*expectedStates); ++j) {
            event->CheckState(expectedStates[j]);
            if (memcmp(&image, &before, sizeof(image))) return 1;
            ++cases;
        }
    }
    printf("%u cases, all state words and complete images checked\n", cases);
    puts("00c20720_TEST PASS");
    return 0;
}
