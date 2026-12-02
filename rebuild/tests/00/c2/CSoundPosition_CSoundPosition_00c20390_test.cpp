#include <cassert>
#include <cstring>
#include <cstdio>
#include <new>
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

int main()
{
    union Storage { unsigned long words[6]; unsigned char bytes[24]; } storage;
    assert(sizeof(CSoundPosition) == 16);
    for (unsigned fill = 0; fill < 256; ++fill) {
        std::memset(storage.bytes, fill, sizeof(storage.bytes));
        CSoundPosition* position = new (storage.bytes + 4) CSoundPosition;
        assert(position->Position.X == 0 && position->Position.Y == 0 &&
               position->Position.Z == 0 && !position->Relative);
        for (unsigned i = 0; i < sizeof(storage.bytes); ++i)
            assert(storage.bytes[i] == (i >= 4 && i <= 16 ? 0 : fill));
        position->~CSoundPosition();
    }
    std::puts("00c20390_TEST PASS 256");
    return 0;
}
