// Behaviour test for 0x004C7540 CThing::DrawPreparePrimitivesForRendering (linked with the row object): false when in limbo (+0x91 bit 5)
// or not drawable (vftable slot 27); otherwise the driver at +0x5C (if any) gets slot 11 with the same info, and the result is true.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include <stdio.h>
#include <string.h>
#include "fable_string.h"
#include "engine/CThing.h"
struct FakeThing {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {} virtual void v05() {}
    virtual void v06() {} virtual void v07() {} virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {} virtual void v17() {}
    virtual void v18() {} virtual void v19() {} virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {}
    virtual bool DrawIsDrawable() const { ++drawQueries; return drawable; }   // slot 27 (+0x6C)
    unsigned char body[0x98 - 4];
    bool drawable; mutable int drawQueries;
};
struct FakeDriver {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {} virtual void v05() {}
    virtual void v06() {} virtual void v07() {} virtual void v08() {} virtual void v09() {} virtual void v10() {}
    virtual void Prepare(const CEnginePrimitivePrepareInfo& info) { ++calls; seen = &info; }   // slot 11 (+0x2C)
    int calls; const CEnginePrimitivePrepareInfo* seen;
};
static void Place(FakeThing& t, FakeDriver* d, bool limbo, bool drawable)
{
    memset(t.body, 0, sizeof(t.body)); t.drawable = drawable; t.drawQueries = 0;
    *(FakeDriver**)(t.body + 0x5C - 4) = d; if (limbo) t.body[0x91 - 4] = 0x20;
}
int main(void)
{
    static FakeThing t; FakeDriver d; d.calls = 0; d.seen = 0;
    long infoStorage[4]; const CEnginePrimitivePrepareInfo& info = *(const CEnginePrimitivePrepareInfo*)infoStorage;
    CThing* thing = (CThing*)&t;
    Place(t, &d, false, true);
    bool ok = thing->CThing::DrawPreparePrimitivesForRendering(info) && d.calls == 1 && d.seen == &info && t.drawQueries == 1;
    Place(t, &d, true, true);
    ok = ok && !thing->CThing::DrawPreparePrimitivesForRendering(info) && d.calls == 1 && t.drawQueries == 0;
    Place(t, &d, false, false);
    ok = ok && !thing->CThing::DrawPreparePrimitivesForRendering(info) && d.calls == 1 && t.drawQueries == 1;
    Place(t, 0, false, true);
    ok = ok && thing->CThing::DrawPreparePrimitivesForRendering(info) && d.calls == 1;
    printf(ok ? "004c7540_TEST PASS\n" : "004c7540_TEST FAIL\n");
    return ok ? 0 : 1;
}
