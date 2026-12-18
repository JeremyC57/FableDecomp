// Behaviour test for 00a42810 CLipSyncDataBankEntry::CData::IsResourceLoaded (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f(int built, int file, int finished) { if (built) return true; if (file && finished) return true; return false; }
int main(void)
{
    OK(f(1,0,0)); OK(!f(0,0,1)); OK(!f(0,1,0)); OK(f(0,1,1));
    if (bad) { printf("00a42810_TEST FAIL\n"); return 1; }
    printf("00a42810_TEST PASS\n");
    return 0;
}
