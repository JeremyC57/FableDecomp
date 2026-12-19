// Behaviour test for 0x0097C740 ??_GCEventCreatureCharging (plain C++98 model): the inline empty destructors leave only the CEventBase vptr
// store; operator delete runs only when bit 0 of flags is set; the object pointer is returned.
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static const void* const CEVENTBASE_VTABLE = (const void*)0x124F2C4;
struct Event { const void* vptr; long WorldFrame; };
static int g_freed = 0;
static void* g_freed_ptr = 0;
static void op_delete(void* p) { g_freed++; g_freed_ptr = p; }
static void* scalar_deleting_destructor(Event* e, unsigned int flags)
{
    e->vptr = CEVENTBASE_VTABLE;          // ~CEventCreatureCharging() {} then ~CEventBase() {}
    if (flags & 1)
        op_delete(e);
    return e;
}
int main(void)
{
    Event a; a.vptr = 0; a.WorldFrame = 5;
    OK(scalar_deleting_destructor(&a, 0) == &a && a.vptr == CEVENTBASE_VTABLE && g_freed == 0 && a.WorldFrame == 5);
    Event b; b.vptr = 0; b.WorldFrame = 0;
    OK(scalar_deleting_destructor(&b, 1) == &b && b.vptr == CEVENTBASE_VTABLE && g_freed == 1 && g_freed_ptr == &b);
    OK(scalar_deleting_destructor(&b, 2) == &b && g_freed == 1);
    printf(bad ? "0097c740_TEST FAIL\n" : "0097c740_TEST PASS\n");
    return bad;
}
