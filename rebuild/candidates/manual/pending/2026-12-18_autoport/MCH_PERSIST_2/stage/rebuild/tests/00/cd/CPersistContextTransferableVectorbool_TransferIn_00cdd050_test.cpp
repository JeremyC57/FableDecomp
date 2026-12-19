// Behaviour test for 00cdd050 CPersistContext_TransferableVector<bool>::TransferIn (plain C++98 model of the reconstructed logic).
#include <stdio.h>
#include <string.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int errors = 0;
static int ieq(const char* a, const char* b) { for (; *a && *b; ++a, ++b) { char x = *a, y = *b; if (x >= 'a' && x <= 'z') x -= 32; if (y >= 'a' && y <= 'z') y -= 32; if (x != y) return 0; } return *a == *b; }
static void traits_in(const char* token, bool& value)
{
    if (ieq(token, "TRUE") || ieq(token, "BTRUE")) value = true;
    else if (ieq(token, "FALSE") || ieq(token, "BFALSE")) value = false;
    else ++errors;
}
static void f(bool* first, const char* token, long index) { traits_in(token, first[index]); }
int main(void)
{
    bool v[3] = {false, true, false};
    f(v, "TRUE", 2); OK(v[2] && v[1] && !v[0]);
    f(v, "bfalse", 1); OK(!v[1] && v[2]);
    f(v, "maybe", 0); OK(errors == 1 && !v[0]);
    if (bad) { printf("00cdd050_TEST FAIL\n"); return 1; }
    printf("00cdd050_TEST PASS\n");
    return 0;
}
