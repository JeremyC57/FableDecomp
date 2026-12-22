// Behaviour test for 0x00C493F0: an object that carries the base table is freed when bit 0 of the flags is set; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CVtable012b80ac_ScalarDeletingDestructor_00c493f0.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static int g_deletes = 0; static void* g_deleted = 0; static int g_gone = 0;
void __cdecl operator delete(void* block) { ++g_deletes; g_deleted = block; }
class CProbe : public CFrameStreamer {                  // a streamer that does nothing: its base part is the class under test
public:
    virtual void SubmitFrame(CCodaFrame*) { }
    virtual long GetFreeFrameCount() { return 1; }
    virtual long GetQueuedFrameCount() { return 2; }
    virtual CCodaFrame* GetFrame() { return 0; }
    virtual long GetSampleRate() { return 3; }
    virtual void SetSourceVolume(float) { }
    virtual ~CProbe() { }
};
inline void* operator new(size_t, void* p, int) { return p; }
int main()
{
    int ok = 1;
    void* raw = Zeroed(sizeof(CProbe));
    CFrameStreamer* p = new (raw, 0) CProbe;
    p->CFrameStreamer::~CFrameStreamer(); void* base = *(void**)raw;    // from here on slot 6 is the base class's own
    p->~CFrameStreamer();                                   // flag 0
    if (g_deletes != 0 || *(void**)raw != base) ok = 0;
    delete p;                                               // flag 1
    if (g_deletes != 1 || g_deleted != raw || *(void**)raw != base) ok = 0;
    std::printf(ok ? "00c493f0_TEST PASS\n" : "00c493f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
