// 0x0049D150 CTCPhysicsBase::GetPosition(float): the row's function on a real CTCPhysicsBase layout, at 0, 0.5 and 1
#include "../src/compiled/00/49/CTCPhysicsBase_GetPosition_0049d150.cpp"
#include <stdio.h>
int main()
{
    float body[0x400 / 4] = { 0 };
    body[0x0C / 4] = 3.0f; body[0x10 / 4] = 1.0f; body[0x14 / 4] = 6.0f;          // Position
    body[0x18 / 4] = 1.0f; body[0x1C / 4] = -3.0f; body[0x20 / 4] = 4.0f;         // OldPosition
    const CTCPhysicsBase* physics = (const CTCPhysicsBase*)body;
    TGetPosition get = EmitGetPosition();
    C3DVector a = (physics->*get)(0.5f), b = (physics->*get)(0.0f), c = (physics->*get)(1.0f);
    bool ok = a.X == 2.0f && a.Y == -1.0f && a.Z == 5.0f && b.X == 1.0f && b.Y == -3.0f && b.Z == 4.0f && c.X == 3.0f && c.Y == 1.0f && c.Z == 6.0f;
    printf(ok ? "0049d150_TEST PASS\n" : "0049d150_TEST FAIL\n");
    return ok ? 0 : 1;
}
