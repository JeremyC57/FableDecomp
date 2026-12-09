// Test for row 0x007F2100 CTCLightningOrb::SetLifeTime: a local model (LifeTime +0x24) and a local ConstantFPS; the seconds convert to
// frames truncated toward zero.
#include <stdio.h>
#include <stddef.h>
static long g_constantFPS;
class CTCLightningOrb {
public:
    void SetLifeTime(float life_time);
    char _pad00[0x24];
    long LifeTime;                                       // +0x24
    long NumFramesForSplineTraversal;                    // +0x28
};
void CTCLightningOrb::SetLifeTime(float life_time) { LifeTime = (long)((float)g_constantFPS * life_time); }
int main(void)
{
    if (offsetof(CTCLightningOrb, LifeTime) != 0x24) return 1;
    CTCLightningOrb orb;
    orb.NumFramesForSplineTraversal = 77;
    g_constantFPS = 30; orb.SetLifeTime(2.0f);  if (orb.LifeTime != 60 || orb.NumFramesForSplineTraversal != 77) return 1;
    g_constantFPS = 30; orb.SetLifeTime(1.25f); if (orb.LifeTime != 37) return 1;
    g_constantFPS = 30; orb.SetLifeTime(0.0f);  if (orb.LifeTime != 0) return 1;
    printf("PASS_007f2100\n");
    return 0;
}
