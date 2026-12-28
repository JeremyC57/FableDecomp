// Behaviour test for 0x006AF290, CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&). It links the row's object.
// The filter takes both halves of the thing's id (+0x18), writes nothing else, reads nothing of the filter, and gives back its own address.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z")

extern "C" void* __fastcall Construct(void* filter, int, const void* thing);

int main()
{
    static unsigned long thing[0x40 / 4], was[0x40 / 4], filter[4]; int i, turn;
    for (turn = 0; turn < 2; ++turn) {
        for (i = 0; i < 0x40 / 4; ++i) was[i] = thing[i] = (turn ? 0x9A000000ul : 0x01000000ul) + i;
        std::memset(filter, 0xCD, sizeof filter);
        void* back = Construct(filter + 1, 0, thing);
        if (back != filter + 1 || filter[0] != 0xCDCDCDCD || filter[1] != was[6] || filter[2] != was[7] || filter[3] != 0xCDCDCDCD || std::memcmp(thing, was, sizeof was) != 0) {
            std::printf("006af290_TEST FAIL turn %d\n", turn); return 1;
        }
    }
    std::printf("006af290_TEST PASS\n");
    return 0;
}
