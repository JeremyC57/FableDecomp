// Test for row 0x007E5950 CTCLifeTimer::SetLifeTimeInSeconds: a local model (FramesLeft +0x0C) and a local ConstantFPS; the seconds
// convert to frames truncated toward zero.
#include <cstdio>
#include <cstddef>
static long g_constantFPS = 3;
class CTCLifeTimer {
public:
    char _pad00[0xc];
    long FramesLeft;                                     // +0x0c
    bool FadeOutBeforeKill;                              // +0x10
    bool PerformOnDie;                                   // +0x11
    void SetLifeTimeInSeconds(float seconds);
};
void CTCLifeTimer::SetLifeTimeInSeconds(float seconds) { FramesLeft = (long)((float)g_constantFPS * seconds); }
int main()
{
    if (offsetof(CTCLifeTimer, FramesLeft) != 0xc) { printf("FAIL layout\n"); return 1; }
    CTCLifeTimer t;
    t.FramesLeft = -999;
    g_constantFPS = 3;  t.SetLifeTimeInSeconds(4.0f);  if (t.FramesLeft != 12) { printf("FAIL a %ld\n", t.FramesLeft); return 1; }
    g_constantFPS = 10; t.SetLifeTimeInSeconds(2.5f);  if (t.FramesLeft != 25) { printf("FAIL b %ld\n", t.FramesLeft); return 1; }
    g_constantFPS = 30; t.SetLifeTimeInSeconds(0.05f); if (t.FramesLeft != 1)  { printf("FAIL c %ld\n", t.FramesLeft); return 1; }
    g_constantFPS = 7;  t.SetLifeTimeInSeconds(0.0f);  if (t.FramesLeft != 0)  { printf("FAIL d %ld\n", t.FramesLeft); return 1; }
    printf("BUYFROMSELLER_OK\n");
    return 0;
}
