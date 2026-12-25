// LHA::CInitialiseMusicOptions: the constructor sets every member, also over old bytes.
#include "../src/compiled/00/c0/CSoundSystemConfig_CSoundSystemConfig_00c08800.cpp"
#include <cstdio>
#include <cstring>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c08800 FAIL: %s\n", #x); return 1; }
int main()
{
    unsigned long place[8]; std::memset(place, 0xCC, sizeof(place));
    LHA::CInitialiseMusicOptions* o = new (place) LHA::CInitialiseMusicOptions;
    CHECK(o->GainSendFaders == 0 && o->PitchSendFaders == 0);
    CHECK(o->OutputPCMBufferCount == 4 && o->OutputPCMBufferSampleSize == 0x1000 && o->OutputPCMPreloadBufferCount == 2);
    CHECK(o->DiskByteGranularity == 0x800 && o->DiskFrontBufferCount == 3 && o->DiskBackBufferCount == 1);
    CHECK(place[7] == 0xCCCCCCCC);
    std::printf("OK_00c08800\n");
    return 0;
}
