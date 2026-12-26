#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#include "libpk/CSoundEmitter.h"

// Exercises the landed body on an image of the emitter: the call is direct, so the other slots of the class are not needed.
union EmitterImage { double align; unsigned char bytes[sizeof(CSoundEmitter)]; };

int main()
{
    EmitterImage image, before;
    std::memset(image.bytes, 0x5a, sizeof image.bytes);
    CSoundEmitter* emitter = reinterpret_cast<CSoundEmitter*>(image.bytes);
    before = image;
    long remaining = 123;
    bool ok = emitter->CSoundEmitter::GetPosition(0, &remaining) == 0.5f && remaining == -1;
    remaining = 789;
    ok = ok && emitter->CSoundEmitter::GetPosition(reinterpret_cast<CSoundEventManager*>(456), &remaining) == 0.5f && remaining == -1;
    ok = ok && std::memcmp(image.bytes, before.bytes, sizeof image.bytes) == 0;     // the emitter is only read
    std::puts(ok ? "00c37a90_TEST PASS" : "00c37a90_TEST FAIL");
    return ok ? 0 : 1;
}
