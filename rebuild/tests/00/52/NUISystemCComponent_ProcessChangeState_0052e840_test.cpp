// Host model of 0x0052E840 NUISystem::CComponent::ProcessChangeState(): the base version has no pending state work.
#include <stdio.h>
struct Comp { int pending; Comp() : pending(1) { } virtual void ProcessChangeState() { } };
int main(void) { Comp c; c.ProcessChangeState(); int ok = c.pending == 1; printf(ok ? "PASS_0052e840\n" : "FAIL_0052e840\n"); return ok ? 0 : 1; }
