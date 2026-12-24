// CSalPlatform::IncPlayingVoices on the row's own source: one of the three counts goes up.
#include <stdio.h>
#include "../src/compiled/00/c3/CThingStateCounter00c3eaa0_Count_00c3eaa0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
static bool g_software, g_3D;
struct Voice { virtual void s00() { } virtual void s01() { } virtual void s02() { } virtual void s03() { } virtual bool s04() { return g_software; } virtual bool s05() { return g_3D; } };
int main()
{
    static double memory[80]; CSalPlatform* platform = (CSalPlatform*)memory; static Voice voice; const CSalVoice* pVoice = (const CSalVoice*)&voice;
    int &soft2D = At<int>(memory, 0x1c8), &soft3D = At<int>(memory, 0x1cc), &hard = At<int>(memory, 0x1d0);
    platform->IncPlayingVoices(pVoice); int ok = hard == 1 && soft3D == 0 && soft2D == 0;
    g_software = true; platform->IncPlayingVoices(pVoice); platform->IncPlayingVoices(pVoice); ok &= hard == 1 && soft3D == 0 && soft2D == 2;
    g_3D = true; platform->IncPlayingVoices(pVoice); ok &= hard == 1 && soft3D == 1 && soft2D == 2;
    if (!ok) { printf("00c3eaa0_TEST FAIL\n"); return 1; }
    printf("00c3eaa0_TEST PASS\n"); return 0;
}
