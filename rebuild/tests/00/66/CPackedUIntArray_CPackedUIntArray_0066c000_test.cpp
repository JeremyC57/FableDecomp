// Row 0x0066C000, release by the destructor: the event block is released, the pointer and the size are cleared; a second call on the empty vector does no harm.
#include <cstdio>
#include <new>
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
struct Probe : CSmallVector<NAnimationEvents::CEvent, 32> {
    void Fill(long n) { Allocate(n); }
    void CallClear() { Clear(); }
    bool Empty() const { return Start == 0 && Size == 0; }
    void Run() { typedef CSmallVector<NAnimationEvents::CEvent, 32> Base; ((Base*)this)->~CSmallVector(); }
};
int main()
{
    Probe* v = (Probe*)operator new(sizeof(Probe));
    new (v) Probe;
    v->Fill(4);
    bool ok = !v->Empty();
    v->Run();
    ok = ok && v->Empty();
    v->Run();
    ok = ok && v->Empty();
    operator delete(v);
    std::printf(ok ? "0066c000_TEST PASS\n" : "0066c000_TEST FAIL\n");
    return ok ? 0 : 1;
}
