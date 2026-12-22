// Behaviour test for 0x00C49640: a frame is taken from the mailbox at +0x1c and counted as handed out; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CTCTrophy_OnShowTrophyInitialise_00c49640.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static void* g_asked = 0; static CCodaFrame* g_frame = 0;
template<class T> T PKCMailbox<T>::Receive() { g_asked = this; return g_frame; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    g_frame = (CCodaFrame*)&ok; streamer->m_framesOut = 5;
    if (streamer->CCodaFrameStreamer::GetFrame() != g_frame || g_asked != (char*)streamer + 0x1c || streamer->m_framesOut != 6) ok = 0;
    std::printf(ok ? "00c49640_TEST PASS\n" : "00c49640_TEST FAIL\n");
    return ok ? 0 : 1;
}
