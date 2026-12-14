// Test for CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement (0x008E52F0): links the row object; long moves are split into
// 0.15-unit steps (count and scaled step vector), short moves count one step only when first and above 1e-4.
#include <stdio.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsStandard.h"
float g_fStepBasedMovementStepSize = 0.15f;
extern const float DELTA_NOTIONAL_ZERO = 1e-4f;
struct Access : CTCPhysicsStandard {
    using CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement;
};
static int fail(int n) { printf("008e52f0_TEST FAIL %d\n", n); return 1; }
int main()
{
    unsigned long storage[(sizeof(Access) + 3) / 4] = {0};
    const Access* subject = reinterpret_cast<const Access*>(storage);
    C3DVector s; s.X = 3.0f; s.Y = 0.0f; s.Z = -1.5f; long n = -1;
    subject->CalculateNoStepsForStepBasedMovement(3.0f, s, n, 0);
    if (n < 19 || n > 20 || s.X < 0.149f || s.X > 0.151f || s.Z > -0.074f || s.Z < -0.076f) return fail(1);
    n = -1; subject->CalculateNoStepsForStepBasedMovement(3.0f, s, n, 5); if (n < 14 || n > 15) return fail(2);
    subject->CalculateNoStepsForStepBasedMovement(0.1f, s, n, 0); if (n != 1) return fail(3);
    subject->CalculateNoStepsForStepBasedMovement(0.1f, s, n, 2); if (n != 0) return fail(4);
    subject->CalculateNoStepsForStepBasedMovement(0.0f, s, n, 0); if (n != 0) return fail(5);
    subject->CalculateNoStepsForStepBasedMovement(0.00005f, s, n, 0); if (n != 0) return fail(6);
    printf("008e52f0_TEST PASS\n");
    return 0;
}
