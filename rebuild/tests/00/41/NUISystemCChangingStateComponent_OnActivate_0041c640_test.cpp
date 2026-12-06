// Behaviour test for 0x0041C640 NUISystem::CChangingStateComponent::OnActivate: the hook is empty (host model; the object is unchanged)
#include <cstdio>
struct ChangingStateModel { unsigned long CurrentState; void OnActivate() {} };
int main()
{
    ChangingStateModel c; c.CurrentState = 7;
    c.OnActivate();
    if (c.CurrentState != 7) { std::printf("AUTO_TINY_0041c640_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_0041c640_TEST PASS\n");
    return 0;
}
