// Behaviour test for 0x007040E0 CThingObject::IsFrameUpdated() const (linked with the row object; called qualified): true when the CThing
// slot-44 base says so, when the TCI_CARRYABLE (71) component is present (UsingComponents dword +0x28 bit 7) and carried (PCarryingTC +0x10),
// or when PhysicsTC (+0x60) is Moving (+0x3c bit 0). The object is raw storage; the component map (+0x44 start / +0x48 finish) holds one pair.
// The test supplies the base ?IsFrameUpdated@CThing@@UBE_NXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarryable.h"
#include "engine/CThingObject.h"
#include <stdio.h>
static bool g_base = false;
bool CThing::IsFrameUpdated() const { return g_base; }
int main(void)
{
    static long obj[0xe0 / 4]; static unsigned char carry[0x20]; static unsigned char phys[0x40]; static long pairs[4]; static unsigned char past[0x20];   // pairs[2..3]: the slot past the end (retail reads end()->second when the key is absent)
    pairs[0] = 71; pairs[1] = (long)carry; pairs[3] = (long)past;
    obj[0x28 / 4] = 0x80; obj[0x44 / 4] = (long)pairs; obj[0x48 / 4] = (long)(pairs + 2); obj[0x60 / 4] = (long)phys;
    const CThingObject* o = (const CThingObject*)obj;
    bool ok = !o->CThingObject::IsFrameUpdated();
    g_base = true; ok = ok && o->CThingObject::IsFrameUpdated(); g_base = false;
    *(long*)(carry + 0x10) = 1; ok = ok && o->CThingObject::IsFrameUpdated();
    obj[0x28 / 4] = 0; ok = ok && !o->CThingObject::IsFrameUpdated(); obj[0x28 / 4] = 0x80;
    pairs[0] = 70; ok = ok && !o->CThingObject::IsFrameUpdated(); pairs[0] = 71; *(long*)(carry + 0x10) = 0;
    phys[0x3c] = 1; ok = ok && o->CThingObject::IsFrameUpdated(); phys[0x3c] = 0xFE; ok = ok && !o->CThingObject::IsFrameUpdated();
    printf(ok ? "007040e0_TEST PASS\n" : "007040e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
