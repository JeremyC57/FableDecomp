// Behaviour test for 0x00C49610: the count of the mailbox at +0x1c; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CCodaFrameStreamer00c49650_GetFreeFrameCount_00c49610.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static void* g_asked = 0; static long g_count = 0;
template<class T> long PKCMailbox<T>::GetCount() { g_asked = this; return g_count; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    g_count = 5;
    if (streamer->CCodaFrameStreamer::GetFreeFrameCount() != 5 || g_asked != (char*)streamer + 0x1c) ok = 0;
    g_count = 0;
    if (streamer->CCodaFrameStreamer::GetFreeFrameCount() != 0) ok = 0;
    std::printf(ok ? "00c49610_TEST PASS\n" : "00c49610_TEST FAIL\n");
    return ok ? 0 : 1;
}
