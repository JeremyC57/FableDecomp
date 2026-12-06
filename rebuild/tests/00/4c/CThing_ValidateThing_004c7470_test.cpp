// Behaviour test for 0x004C7470 CThing::ValidateThing(CCharString&) const (linked with the row object): false on the first live
// component whose Validate (vftable slot 17) refuses, components marked ToBeRemoved (+0x08) skipped, true for an empty list.
// The components are stand-in objects laid out as CTCBase (vptr, parent +0x04, ToBeRemoved +0x08) with Validate at slot 17.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include <stdio.h>
#include "fable_string.h"
#include "engine/CThing.h"
struct FakeTC {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {} virtual void v05() {}
    virtual void v06() {} virtual void v07() {} virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual bool Validate(CCharString& message) const { ++calls; seen = &message; return ok; }   // slot 17 (+0x44)
    void* parent; bool toBeRemoved; bool ok; mutable int calls; mutable CCharString* seen;
    FakeTC(bool removed, bool okay) : parent(0), toBeRemoved(removed), ok(okay), calls(0), seen(0) {}
};
struct Pair { long type; FakeTC* tc; };
int main(void)
{
    static long thingStorage[0x98 / 4];
    FakeTC a(false, true), b(true, false), c(false, false), d(false, true);
    Pair v[4] = { { 1, &a }, { 2, &b }, { 3, &c }, { 4, &d } };
    long msg[4];
    CCharString& message = *(CCharString*)msg;
    const CThing* thing = (const CThing*)thingStorage;
    thingStorage[0x44 / 4] = (long)v; thingStorage[0x48 / 4] = (long)(v + 4);
    bool ok = !thing->CThing::ValidateThing(message) && a.calls == 1 && a.seen == &message && b.calls == 0 && c.calls == 1 && d.calls == 0;
    thingStorage[0x48 / 4] = (long)(v + 2);
    ok = ok && thing->CThing::ValidateThing(message) && a.calls == 2 && b.calls == 0;
    thingStorage[0x48 / 4] = (long)v;
    ok = ok && thing->CThing::ValidateThing(message) && a.calls == 2;
    printf(ok ? "004c7470_TEST PASS\n" : "004c7470_TEST FAIL\n");
    return ok ? 0 : 1;
}
