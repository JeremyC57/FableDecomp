// Behaviour test for CThingPhysical::PeekLastPos (0x006A4D10): the reference is the physics component's OldPosition (+0x18).
#include <stdio.h>
struct C3DVector { float X, Y, Z; };
class CTCPhysicsBase { public: void* vptr; void* Parent; long Pad; C3DVector Position; C3DVector OldPosition;
    const C3DVector& GetLastPosition() const { return OldPosition; } };
class CThingPhysical { public: CTCPhysicsBase* PhysicsTC;
    const CTCPhysicsBase* GetPhysicsTC() const { return PhysicsTC; }
    const C3DVector& PeekLastPos() const { return GetPhysicsTC()->GetLastPosition(); } };
int main()
{
    CTCPhysicsBase tc; tc.Position.X = 1.0f; tc.Position.Y = 2.0f; tc.Position.Z = 3.0f;
    tc.OldPosition.X = 4.0f; tc.OldPosition.Y = 5.0f; tc.OldPosition.Z = 6.0f;
    CThingPhysical thing; thing.PhysicsTC = &tc;
    const C3DVector& p = thing.PeekLastPos();
    if (&p != &tc.OldPosition || (char*)&p - (char*)&tc != 0x18 || p.Y != 5.0f) { printf("006a4d10_TEST FAIL\n"); return 1; }
    tc.OldPosition.Z = 9.0f;
    if (thing.PeekLastPos().Z != 9.0f) { printf("006a4d10_TEST FAIL\n"); return 1; }
    printf("OK_006a4d10\n");
    return 0;
}
