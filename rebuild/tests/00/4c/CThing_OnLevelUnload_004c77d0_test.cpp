// Behaviour test for 0x004C77D0 CThing::OnLevelUnload (linked with the row object): sets LevelIsUnloading (+0x93 bit 4), notifies every
// live component (vftable slot 15) while AddingTCsPermitted (+0x93 bit 6) is clear, skips ToBeRemoved (+0x08) ones, then sets bit 6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include <stdio.h>
#include "fable_string.h"
#include "engine/CThing.h"
static long thingStorage[0x98 / 4];
static unsigned char FlagByte() { return ((unsigned char*)thingStorage)[0x93]; }
struct FakeTC {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {} virtual void v05() {}
    virtual void v06() {} virtual void v07() {} virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {}
    virtual void OnLevelUnload() { ++calls; flagsSeen = FlagByte(); }   // slot 15 (+0x3C)
    void* parent; bool toBeRemoved; int calls; unsigned char flagsSeen;
    FakeTC(bool removed) : parent(0), toBeRemoved(removed), calls(0), flagsSeen(0) {}
};
struct Pair { long type; FakeTC* tc; };
int main(void)
{
    FakeTC a(false), b(true), c(false);
    Pair v[3] = { { 1, &a }, { 2, &b }, { 3, &c } };
    CThing* thing = (CThing*)thingStorage;
    thingStorage[0x44 / 4] = (long)v; thingStorage[0x48 / 4] = (long)(v + 3);
    ((unsigned char*)thingStorage)[0x93] = 0x41;                 // bit 0 kept, bit 6 set before the call
    thing->CThing::OnLevelUnload();
    bool ok = a.calls == 1 && b.calls == 0 && c.calls == 1 && a.flagsSeen == 0x11 && c.flagsSeen == 0x11 && FlagByte() == 0x51;
    thingStorage[0x48 / 4] = (long)v; ((unsigned char*)thingStorage)[0x93] = 0;
    thing->CThing::OnLevelUnload();
    ok = ok && a.calls == 1 && FlagByte() == 0x50;
    printf(ok ? "004c77d0_TEST PASS\n" : "004c77d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
