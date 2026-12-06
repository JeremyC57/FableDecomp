// Behaviour test for the rs44 Option S unit (linked with the row object of 0x004C78F0): CThing::IsRenderedThisFrame() const (0x004C78F0) is
// true for a drawable thing whose appearance has update reasons pending (+0x58) or resends every frame (+0x59 bit 2); CThing::IsFrameUpdated()
// const (0x004C7BF0, called qualified) is true with no base def, AlwaysFrameUpdate (def +0x41 bit 1), rendered this frame, or ForceFrameUpdate
// (+0x92 bit 3). The thing is raw storage with a stand-in vptr whose slot 27 (+0x6c) answers DrawIsDrawable.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#include <stdio.h>
#include "fable_string.h"
#include "engine/CThing.h"
static bool g_drawable = true;
struct FakeVT {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {} virtual void v05() {}
    virtual void v06() {} virtual void v07() {} virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {} virtual void v17() {}
    virtual void v18() {} virtual void v19() {} virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {}
    virtual bool DrawIsDrawable() const { return g_drawable; }   // slot 27 (+0x6c)
};
int main(void)
{
    static long thing[0x98 / 4]; static unsigned char ga[0x5c]; static unsigned char def[0x70]; FakeVT vt;
    thing[0] = *(long*)&vt; thing[0x64 / 4] = (long)ga; thing[0x70 / 4] = (long)def;
    unsigned char* flags = (unsigned char*)thing + 0x92;
    const CThing* t = (const CThing*)thing;
    bool ok = !t->IsRenderedThisFrame() && !t->CThing::IsFrameUpdated();
    ga[0x58] = 2; ok = ok && t->IsRenderedThisFrame() && t->CThing::IsFrameUpdated();
    g_drawable = false; ok = ok && !t->IsRenderedThisFrame() && !t->CThing::IsFrameUpdated(); g_drawable = true;
    ga[0x58] = 0; ga[0x59] = 4; ok = ok && t->IsRenderedThisFrame();
    ga[0x59] = 3; ok = ok && !t->IsRenderedThisFrame();
    thing[0x64 / 4] = 0; ok = ok && !t->IsRenderedThisFrame(); thing[0x64 / 4] = (long)ga;
    *flags = 8; ok = ok && t->CThing::IsFrameUpdated(); *flags = 0xF7; ok = ok && !t->CThing::IsFrameUpdated(); *flags = 0;
    def[0x41] = 2; ok = ok && t->CThing::IsFrameUpdated(); def[0x41] = 0xFD; ok = ok && !t->CThing::IsFrameUpdated(); def[0x41] = 0;
    thing[0x70 / 4] = 0; ok = ok && t->CThing::IsFrameUpdated();
    printf(ok ? "004c78f0_TEST PASS\n" : "004c78f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
