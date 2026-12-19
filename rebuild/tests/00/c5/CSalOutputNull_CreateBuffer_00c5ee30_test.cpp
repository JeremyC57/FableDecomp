// Behaviour test for 00c5ee30 CSalOutputNull::CreateBuffer (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { short frame[768]; unsigned int ready, count; bool flag; bool CreateBuffer(unsigned int, unsigned int n) { ready = n / 128; flag = false; count = 0; return true; } };
int main(void)
{
    C c; c.flag = true; c.count = 5; OK(c.CreateBuffer(44100, 1024) && c.ready == 8 && c.count == 0 && !c.flag);
    if (bad) { printf("00c5ee30_TEST FAIL\n"); return 1; }
    printf("00c5ee30_TEST PASS\n");
    return 0;
}
