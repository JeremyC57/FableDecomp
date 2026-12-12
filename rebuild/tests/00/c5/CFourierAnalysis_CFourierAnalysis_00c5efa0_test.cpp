// Test for 0x00C5EFA0 CImaAdpcmCodec::CImaAdpcmCodec() (C32X s2bi respell). FABLE_TEST_LINK_SUBJECT: the constructor is declared by
// the shared engine/CImaAdpcmCodec.h and runs from the row object (placement new on a patterned buffer): the empty constructor must
// leave every byte of the object and its surroundings as it was (placement new itself yields the pointer it was given).
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <new>
#include "engine/CImaAdpcmCodec.h"

int main()
{
    unsigned char storage[sizeof(CImaAdpcmCodec) + 16], before[sizeof(storage)];
    for (int offset = 0; offset < 4; ++offset) {
        for (unsigned i = 0; i < sizeof(storage); ++i) storage[i] = (unsigned char)(i * 37 + offset);
        memcpy(before, storage, sizeof(storage));
        CImaAdpcmCodec* made = new (storage + offset * 4) CImaAdpcmCodec;
        if ((unsigned char*)made != storage + offset * 4 || memcmp(before, storage, sizeof(storage)) != 0) {
            printf("FAIL at offset %d\n", offset);
            return 1;
        }
    }
    printf("OK_00c5efa0\n");
    return 0;
}
