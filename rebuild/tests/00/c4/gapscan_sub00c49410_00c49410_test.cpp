// Behaviour test for 0x00C49410: the rate at +0x40; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/gapscan_sub00c49410_00c49410.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand

int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    streamer->m_rate = 44100;
    if (streamer->CCodaFrameStreamer::GetSampleRate() != 44100 || *(long*)((char*)streamer + 0x40) != 44100) ok = 0;
    std::printf(ok ? "PASS_00c49410\n" : "00c49410_TEST FAIL\n");
    return ok ? 0 : 1;
}
