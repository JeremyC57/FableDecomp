// Behaviour test for CTCDParticleEmitter::Detach() @ 0x006E0DE0: one forward to ClearAttachments on the same object, nothing else.
#include <stdio.h>
static int g_calls = 0;
static const void* g_this = 0;
class CTCDParticleEmitter {
public:
    void Detach();
    int state;
protected:
    void ClearAttachments() { ++g_calls; g_this = this; state = 0; }
};
void CTCDParticleEmitter::Detach()
{
    ClearAttachments();
}
int main(void)
{
    CTCDParticleEmitter e; e.state = 7;
    e.Detach();
    if (g_calls != 1 || g_this != &e || e.state != 0) { printf("006e0de0_TEST FAIL\n"); return 1; }
    e.Detach();
    if (g_calls != 2) { printf("006e0de0_TEST FAIL\n"); return 1; }
    printf("PASS_006e0de0\n");
    return 0;
}
