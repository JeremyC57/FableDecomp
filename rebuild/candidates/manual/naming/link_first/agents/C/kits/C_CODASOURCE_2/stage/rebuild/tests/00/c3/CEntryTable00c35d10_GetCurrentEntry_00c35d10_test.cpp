// Runs the function of the row 0x00C35D10 on a queue whose members are set by offset (they are private in the shared class).
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c3/CEntryTable00c35d10_GetCurrentEntry_00c35d10.cpp"

int main()
{
    CSalBuffer* buffers[3] = { (CSalBuffer*)0x1000, (CSalBuffer*)0x2000, (CSalBuffer*)0x3000 };
    unsigned int words[sizeof(CCodaBufferQueue) / 4];
    const CCodaBufferQueue* queue = (const CCodaBufferQueue*)words;
    GetPlayBufferFn get = EmitGetPlayBuffer();
    std::memset(words, 0, sizeof words);
    words[0] = (unsigned int)buffers;
    words[3] = 2;                                           // the add slot must not be read
    words[4] = 1;                                           // the play slot
    bool ok = (queue->*get)() == 0;                         // no slots: null
    words[2] = 3;
    ok = ok && (queue->*get)() == buffers[1];
    words[4] = 0;
    ok = ok && (queue->*get)() == buffers[0];
    words[4] = 2;
    ok = ok && (queue->*get)() == buffers[2];
    std::printf(ok ? "00c35d10_TEST PASS\n" : "00c35d10_TEST FAIL\n");
    return ok ? 0 : 1;
}
