// Behaviour test for 0x0041C650 NUISystem::CChangingStateComponent::OnDeactivate: the hook is empty (host model; the object is unchanged)
#include <stdio.h>
struct ChangingStateModel { unsigned long CurrentState; void OnDeactivate() {} };
int main(void)
{
    ChangingStateModel c; c.CurrentState = 3;
    c.OnDeactivate();
    if (c.CurrentState != 3) { printf("FAIL_0041c650\n"); return 1; }
    printf("PASS_0041c650\n");
    return 0;
}
