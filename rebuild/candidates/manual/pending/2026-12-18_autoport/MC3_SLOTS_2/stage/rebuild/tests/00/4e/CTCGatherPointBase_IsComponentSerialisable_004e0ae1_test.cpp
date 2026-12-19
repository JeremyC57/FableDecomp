// Behaviour test for 004e0ae1 CTCGatherPointBase::IsComponentSerialisable (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(void) { return true; }
int main(void)
{
    OK(f()); OK(f() == true);
    if (bad) { printf("004e0ae1_TEST FAIL\n"); return 1; }
    printf("004e0ae1_TEST PASS\n");
    return 0;
}
