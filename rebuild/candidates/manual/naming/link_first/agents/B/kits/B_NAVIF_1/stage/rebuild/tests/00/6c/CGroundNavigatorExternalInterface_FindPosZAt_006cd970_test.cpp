#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include <cstdio>

class CThingCreatureBase { public: float GetHeightZBelowAt(const C3DVector& pos, bool flag, bool b) const; };

static const C3DVector* g_expect_pos;
static bool g_expect_b;
static const float g_ret = 42.5f;

float CThingCreatureBase::GetHeightZBelowAt(const C3DVector& pos, bool flag, bool b) const
{
    if (this != (CThingCreatureBase*)0x12345678) { printf("BAD this "); return 0.0f; }
    if (&pos != g_expect_pos) { printf("BAD pos "); return 0.0f; }
    if (flag != 0) { printf("BAD flag "); return 0.0f; }
    if (b != g_expect_b) { printf("BAD b "); return 0.0f; }
    return g_ret;
}

int main()
{
    // The class has virtual members defined in other rows: the object is raw storage and the call is qualified, so no vtable is needed.
    unsigned long storage[3] = { 0, 0, 0 };
    CGroundNavigatorExternalInterface* self = (CGroundNavigatorExternalInterface*)storage;
    self->Creature = (CThingCreatureBase*)0x12345678;
    C3DVector pos; pos.X = 1.0f; pos.Y = 2.0f; pos.Z = 3.0f;
    g_expect_pos = &pos;
    g_expect_b = true;
    float r = self->CGroundNavigatorExternalInterface::FindPosZAt(pos, true);
    if (r != g_ret) { printf("BAD ret "); return 1; }
    g_expect_b = false;
    r = self->CGroundNavigatorExternalInterface::FindPosZAt(pos, false);
    if (r != g_ret) { printf("BAD ret2 "); return 1; }
    printf("OK_006cd970 ");
    return 0;
}
