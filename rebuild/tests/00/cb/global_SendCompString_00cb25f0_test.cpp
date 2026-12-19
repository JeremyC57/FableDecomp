// Behaviour test for 00cb25f0 _global::SendCompString (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int sent = 0, chars = 0; static void (*hook)(unsigned short) = 0; static void onchar(unsigned short) { ++chars; }
static void f(const unsigned short* s) { int n = 0; while (s[n]) n++; if (hook) { for (int i = 0; i < n; i++) hook(s[i]); return; } for (int i = 0; i < n; i++) ++sent; }
int main(void)
{
    unsigned short s[3] = {65, 66, 0}; f(s); OK(sent == 2 && chars == 0); hook = onchar; f(s); OK(sent == 2 && chars == 2);
    if (bad) { printf("00cb25f0_TEST FAIL\n"); return 1; }
    printf("00cb25f0_TEST PASS\n");
    return 0;
}
