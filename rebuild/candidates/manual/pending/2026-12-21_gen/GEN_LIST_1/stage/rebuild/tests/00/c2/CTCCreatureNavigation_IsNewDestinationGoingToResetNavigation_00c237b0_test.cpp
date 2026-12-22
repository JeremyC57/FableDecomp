// Behaviour of PKCTRList<CSoundEvent>::Remove 0x00C237B0: hands the list and the item to its container implementation's Remove (slot 6), once per call.
#include <cstdio>
#include "libpk/PKCTRList.h"
struct CSoundEvent;
static int g_calls = 0; static void* g_seenOwner = 0; static void* g_seenItem = 0;
struct Container {   // the container's class table, slots 0 to 6
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void Remove(void* owner, void* item) { g_calls++; g_seenOwner = owner; g_seenItem = item; }
};
int main()
{
    Container container;
    void* list[4] = { 0, &container, 0, 0 };   // raw storage: no constructor, so no class table is needed; the implementation pointer is at +4
    int first = 1, second = 2;
    PKCTRList<CSoundEvent>* target = (PKCTRList<CSoundEvent>*)list;
    target->PKCTRList<CSoundEvent>::Remove((CSoundEvent*)&first);
    if (g_calls != 1) { printf("FAIL calls\n"); return 1; }
    if (g_seenOwner != (void*)list) { printf("FAIL owner\n"); return 1; }
    if (g_seenItem != (void*)&first) { printf("FAIL item\n"); return 1; }
    target->PKCTRList<CSoundEvent>::Remove((CSoundEvent*)&second);
    if (g_calls != 2 || g_seenOwner != (void*)list || g_seenItem != (void*)&second) { printf("FAIL second call\n"); return 1; }
    printf("OK_00c237b0\n");
    return 0;
}
