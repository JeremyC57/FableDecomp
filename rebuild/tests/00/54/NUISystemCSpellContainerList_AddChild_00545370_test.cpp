// Behaviour test for 00545370 NUISystem::CSpellContainerList::AddChild (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int children = 0; static int containers[8]; static int ncont = 0; static void Base(int c) { (void)c; ++children; } static void f(int c) { Base(c); int component = c; containers[ncont++] = component; }
int main(void)
{
    f(7); f(9); OK(children == 2 && ncont == 2 && containers[0] == 7 && containers[1] == 9);
    if (bad) { printf("00545370_TEST FAIL\n"); return 1; }
    printf("00545370_TEST PASS\n");
    return 0;
}
