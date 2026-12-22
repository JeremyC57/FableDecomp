// Behaviour of CTCActivationReceptorRelay::Activate 0x007F81C0: the base Activate runs once, first; then SetTriggerState(true), once.
#include <cstdio>
#include "engine/CTCActivationReceptorRelay.h"   // declarations only: the row's object defines Activate
static int g_base = 0, g_state = 0, g_value = -1, g_order = 0;
void CTCActivationReceptorBase::Activate() { ++g_base; if (g_state == 0) g_order = 1; }
void CTCActivationReceptorRelay::SetTriggerState(bool state) { ++g_state; g_value = state ? 1 : 0; }
int main()
{
    void* storage[32] = { 0 };   // the body reads no member, so no constructor (and no vtable) is needed
    ((CTCActivationReceptorRelay*)storage)->CTCActivationReceptorRelay::Activate();
    if (g_base != 1 || g_state != 1 || g_value != 1 || g_order != 1) { std::printf("BAD\n"); return 1; }
    std::printf("ENDCUT_007f81c0_OK\n");
    return 0;
}
