// Behaviour test for 00c5ca00 CSalSw2DVoice::MixChannel (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
#include <string.h>
static int mixed = 0;
static void MixChannel(short* dst, const short* src, unsigned int n, unsigned int ch, unsigned int sch, unsigned int nch)
{ memcpy(dst + ch * n, src + sch * n, 0x100); if (ch == nch - 1) ++mixed; }
int main(void)
{
    short src[256], dst[256]; for (int i = 0; i < 256; ++i) { src[i] = (short)i; dst[i] = 0; } MixChannel(dst, src, 128, 0, 1, 2); OK(dst[0] == 128 && dst[127] == 255 && mixed == 0); MixChannel(dst, src, 128, 1, 0, 2); OK(dst[128] == 0 && dst[255] == 127 && mixed == 1);
    if (bad) { printf("00c5ca00_TEST FAIL\n"); return 1; }
    printf("00c5ca00_TEST PASS\n");
    return 0;
}
