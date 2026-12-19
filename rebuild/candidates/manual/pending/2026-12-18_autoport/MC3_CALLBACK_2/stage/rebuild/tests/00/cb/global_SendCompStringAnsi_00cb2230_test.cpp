// Behaviour test for 00cb2230 _global::SendCompString_Ansi (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int sent = 0, chars = 0; static void (*hook)(unsigned short) = 0; static void onchar(unsigned short) { ++chars; }
static void f(const unsigned short* s) { if (hook) { for (int i = 0; s[i]; i++) hook(s[i]); return; } char b[512]; int n = 0; while (s[n]) { b[n] = (char)s[n]; n++; } for (int i = 0; i < n; i++) if (b[i]) ++sent; }
int main(void)
{
    unsigned short s[4] = {65, 66, 67, 0}; f(s); OK(sent == 3 && chars == 0); hook = onchar; f(s); OK(sent == 3 && chars == 3);
    if (bad) { printf("00cb2230_TEST FAIL\n"); return 1; }
    printf("00cb2230_TEST PASS\n");
    return 0;
}
