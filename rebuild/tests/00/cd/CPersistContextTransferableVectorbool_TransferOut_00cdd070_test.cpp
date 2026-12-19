// Behaviour test for 00cdd070 CPersistContext_TransferableVector<bool>::TransferOut (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
#include <string.h>
static char buf[16]; static void f(const bool* v, long i) { strcpy(buf, v[i] ? "TRUE" : "FALSE"); }
int main(void)
{
    bool v[2] = {false, true}; f(v, 1); OK(!strcmp(buf, "TRUE")); f(v, 0); OK(!strcmp(buf, "FALSE"));
    if (bad) { printf("00cdd070_TEST FAIL\n"); return 1; }
    printf("00cdd070_TEST PASS\n");
    return 0;
}
