#include <cstdio>
// Behaviour test for 0x00661E70: CThingCreatureBase::IsAbortingCurrentAction() const returns bit 2 of the +0x15D flag byte.
struct Creature { unsigned char pad[0x15D]; bool UseMovementInActions:1, UpdateMovementVectorThisFrame:1, AbortingCurrentAction:1, DemonDoor:1;
  bool IsAbortingCurrentAction() const { return AbortingCurrentAction; } };
int main() {
 Creature c; c.UseMovementInActions = 1; c.UpdateMovementVectorThisFrame = 1; c.AbortingCurrentAction = 0; c.DemonDoor = 1;
 if (c.IsAbortingCurrentAction()) { std::printf("FAIL\n"); return 1; }
 c.AbortingCurrentAction = 1; if (!c.IsAbortingCurrentAction()) { std::printf("FAIL\n"); return 1; }
 std::printf("CTCPhysicsStandard_00661e70_TEST PASS\n"); return 0;
}
