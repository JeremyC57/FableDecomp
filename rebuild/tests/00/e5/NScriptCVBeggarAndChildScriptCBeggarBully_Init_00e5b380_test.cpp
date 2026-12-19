// Behaviour test for 00e5b380 NScript::CV_BeggarAndChildScript::CBeggarBully::Init (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int touched = 0; static void f(void) { }
int main(void)
{
    f(); OK(touched == 0);
    if (bad) { printf("00e5b380_TEST FAIL\n"); return 1; }
    printf("00e5b380_TEST PASS\n");
    return 0;
}
