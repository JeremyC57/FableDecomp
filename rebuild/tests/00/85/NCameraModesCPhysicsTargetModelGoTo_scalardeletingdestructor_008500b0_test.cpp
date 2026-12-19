// Behaviour test for 008500b0 NCameraModes::CPhysicsTargetModelGoTo scalar deleting destructor (plain C++98 model): bit 0 frees, the result is this.
#include <stdio.h>
static int freed = 0;
static void* Deleting(void* self, unsigned flags) { if (flags & 1) ++freed; return self; }
int main(void)
{
    int object[3];
    if (Deleting(object, 0) != object || freed != 0 || Deleting(object, 1) != object || freed != 1) { printf("008500b0_TEST FAIL\n"); return 1; }
    printf("008500b0_TEST PASS\n");
    return 0;
}
