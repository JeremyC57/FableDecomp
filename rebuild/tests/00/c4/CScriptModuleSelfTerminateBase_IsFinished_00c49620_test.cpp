// Behaviour test for 0x00C49620: all frames less those in the mailbox at +0x1c; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CScriptModuleSelfTerminateBase_IsFinished_00c49620.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static void* g_asked = 0; static long g_count = 0;
template<class T> long PKCMailbox<T>::GetCount() { g_asked = this; return g_count; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    g_count = 5; streamer->m_frames = 8;
    if (streamer->CCodaFrameStreamer::GetQueuedFrameCount() != 3 || g_asked != (char*)streamer + 0x1c) ok = 0;
    std::printf(ok ? "IF_c49620_OK\n" : "00c49620_TEST FAIL\n");
    return ok ? 0 : 1;
}
