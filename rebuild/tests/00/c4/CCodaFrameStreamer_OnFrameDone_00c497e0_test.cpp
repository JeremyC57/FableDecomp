// Behaviour test for 0x00C497E0: a frame in flight loses its buffer and goes to the free frames; none: nothing happens; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CCodaFrameStreamer_OnFrameDone_00c497e0.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static void* g_freed = 0; static int g_frees = 0;
void __stdcall StdcallForward_00c3cde0(void* block) { ++g_frees; g_freed = block; }
static CCodaFrame* g_next = 0; static void* g_ring = 0;
CCodaFrame* CLockedRingBuffer::Pop() { CCodaFrame* frame = g_next; g_next = 0; g_ring = this; return frame; }
static CCodaFrame* g_sent = 0; static int g_sends = 0; static void* g_box = 0;
template<class T> long PKCMailbox<T>::Send(const T* item) { g_sent = *item; ++g_sends; g_box = this; return 0; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    CCodaFrame frame; std::memset(&frame, 0, sizeof frame); frame.m_hBuffer = &ok; g_next = &frame;
    CCodaFrameStreamer::OnFrameDone(0, 0, streamer);
    if (g_frees != 1 || g_freed != &ok || frame.m_hBuffer != 0 || g_sends != 1 || g_sent != &frame) ok = 0;
    if (g_ring != (char*)streamer + 0x48 || g_box != (char*)streamer + 0x1c) ok = 0;
    CCodaFrameStreamer::OnFrameDone(0, 0, streamer);
    if (g_frees != 1 || g_sends != 1) ok = 0;
    std::printf(ok ? "00c497e0_TEST PASS\n" : "00c497e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
