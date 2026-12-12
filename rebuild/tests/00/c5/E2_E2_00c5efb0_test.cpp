// Test for 0x00C5EFB0 CImaAdpcmCodec::~CImaAdpcmCodec() (C32X s2bi respell). FABLE_TEST_LINK_SUBJECT: the destructor is declared by
// the shared engine/CImaAdpcmCodec.h and runs from the row object (an explicit destructor call on a patterned buffer): it must leave
// every byte of the object and its surroundings as it was.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include "engine/CImaAdpcmCodec.h"

int main()
{
    unsigned char storage[sizeof(CImaAdpcmCodec) + 16], before[sizeof(storage)];
    for (int offset = 0; offset < 4; ++offset) {
        for (unsigned i = 0; i < sizeof(storage); ++i) storage[i] = (unsigned char)(i * 53 + offset);
        memcpy(before, storage, sizeof(storage));
        reinterpret_cast<CImaAdpcmCodec*>(storage + offset * 4)->~CImaAdpcmCodec();
        if (memcmp(before, storage, sizeof(storage)) != 0) { printf("FAIL at offset %d\n", offset); return 1; }
    }
    printf("OK_00c5efb0\n");
    return 0;
}
