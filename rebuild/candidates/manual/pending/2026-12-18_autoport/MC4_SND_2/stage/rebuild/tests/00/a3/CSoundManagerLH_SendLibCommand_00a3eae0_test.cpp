// Behaviour test for 00a3eae0 CSoundManagerLH::SendLibCommand (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
#include <string.h>
static int present = 1; static char got[32];
static void f(const char* data) { if (present) strcpy(got, data ? data : ""); }
int main(void)
{
    f("reverb on"); OK(!strcmp(got, "reverb on")); f(0); OK(got[0] == 0); present = 0; f("x"); OK(got[0] == 0);
    if (bad) { printf("00a3eae0_TEST FAIL\n"); return 1; }
    printf("00a3eae0_TEST PASS\n");
    return 0;
}
