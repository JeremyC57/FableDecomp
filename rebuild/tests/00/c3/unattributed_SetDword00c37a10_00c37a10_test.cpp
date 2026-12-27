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
    emitter->CSoundEmitter::SetUserGain(0, -1.25f);
    bool ok = emitter->m_gain == -1.25f;
    emitter->CSoundEmitter::SetUserGain(reinterpret_cast<CSoundEventManager*>(81), 0.375f);
    ok = ok && emitter->m_gain == 0.375f;
    reinterpret_cast<CSoundEmitter*>(before.bytes)->m_gain = 0.375f;
    ok = ok && std::memcmp(image.bytes, before.bytes, sizeof image.bytes) == 0;     // nothing else is written
    std::puts(ok ? "00c37a10_TEST PASS" : "00c37a10_TEST FAIL");
    return ok ? 0 : 1;
}
