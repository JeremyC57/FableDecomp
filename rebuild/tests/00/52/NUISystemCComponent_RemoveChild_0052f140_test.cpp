// Host model of 0x0052F140 NUISystem::CComponent::FakeChildDying: the base version does nothing (the child is left as it was).
#include <stdio.h>
struct Comp { int children; virtual void FakeChildDying(Comp*) { } };
int main(void) {
    Comp parent; parent.children = 2; Comp child; child.children = 0;
    parent.FakeChildDying(&child);
    int ok = parent.children == 2 && child.children == 0;
    printf(ok ? "PASS_0052f140\n" : "FAIL_0052f140\n");
    return ok ? 0 : 1;
}
