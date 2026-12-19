// Behaviour test for 009a5260 CSystemManager::DefaultErrorFunc (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
enum ESystemCode { SYS_OK = 1, SYS_ERROR_INIT_GENERIC = 19 }; static bool f(ESystemCode) { return false; }
int main(void)
{
    OK(!f(SYS_OK)); OK(!f(SYS_ERROR_INIT_GENERIC));
    if (bad) { printf("009a5260_TEST FAIL\n"); return 1; }
    printf("009a5260_TEST PASS\n");
    return 0;
}
