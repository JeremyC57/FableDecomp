// Host model of 0x0052E710 NUISystem::CComponent::ChangeState(unsigned long): the base version ignores the new state.
#include <stdio.h>
struct Comp { unsigned long state; Comp() : state(3) { } virtual void ChangeState(unsigned long) { } };
int main(void) { Comp c; c.ChangeState(7); int ok = c.state == 3; printf(ok ? "PASS_0052e710\n" : "FAIL_0052e710\n"); return ok ? 0 : 1; }
