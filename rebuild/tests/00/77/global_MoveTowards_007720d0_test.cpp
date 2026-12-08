// Pass: 007720d0_TEST PASS
// Behaviour test for 0x007720D0 Drift(current, target, step): calls the row (?Drift@@YIMMMM@Z).
#include <cstdio>

float __fastcall Drift(float current, float target, float step);

int main()
{
    if (Drift(10.0f, 4.0f, 2.0f) != 8.0f) { std::printf("007720d0_TEST FAIL\n"); return 1; }    // down one step
    if (Drift(1.0f, 4.0f, 2.0f) != 3.0f) { std::printf("007720d0_TEST FAIL\n"); return 1; }     // up one step
    if (Drift(4.5f, 4.0f, 2.0f) != 4.0f) { std::printf("007720d0_TEST FAIL\n"); return 1; }     // snap
    if (Drift(6.0f, 4.0f, 2.0f) != 4.0f) { std::printf("007720d0_TEST FAIL\n"); return 1; }     // |diff| == step: step down
    if (Drift(4.0f, 4.0f, 0.0f) != 4.0f) { std::printf("007720d0_TEST FAIL\n"); return 1; }     // diff 0, step 0: +0
    std::printf("007720d0_TEST PASS\n");
    return 0;
}
