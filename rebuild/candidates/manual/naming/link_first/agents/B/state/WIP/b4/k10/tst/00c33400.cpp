#include <cstdio>
// Behaviour test for 0x00C33400 CODA_GetCaps: the whole 160-byte record is copied. Same model as before, on the row's own shape.
struct Caps { unsigned long w[40]; };
Caps g_caps;
void __stdcall GetCaps(Caps* p) { *p = g_caps; }
int main()
{
    int i;
    for (i = 0; i < 40; ++i) g_caps.w[i] = 1000 + i;
    Caps b[2]; b[1].w[0] = 7;
    GetCaps(b);
    for (i = 0; i < 40; ++i) if (b[0].w[i] != 1000UL + i) { std::printf("00c33400_TEST FAIL\n"); return 1; }
    if (b[1].w[0] != 7) { std::printf("00c33400_TEST FAIL\n"); return 1; }
    std::printf("00c33400_TEST PASS\n");
    return 0;
}
