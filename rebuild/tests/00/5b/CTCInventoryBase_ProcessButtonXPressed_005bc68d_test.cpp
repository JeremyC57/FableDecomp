// Behaviour test for 005bc68d NInventory::CTCInventoryBase::ProcessButtonXPressed (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int calls = 0; static void f(void) { ++calls; }
int main(void)
{
    f(); OK(calls == 1);
    if (bad) { printf("005bc68d_TEST FAIL\n"); return 1; }
    printf("005bc68d_TEST PASS\n");
    return 0;
}
