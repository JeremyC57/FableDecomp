// Behaviour test for 0048bc70 _global::IsThingScriptNamed (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct T { const char* s; }; static int lc(int c) { return c >= 65 && c <= 90 ? c + 32 : c; } static int eq(const char* a, const char* b) { while (*a && lc(*a) == lc(*b)) { a++; b++; } return lc(*a) == lc(*b); }
static bool f(T* t, const char* n) { return eq(t->s ? t->s : "", n ? n : "") != 0; }
int main(void)
{
    T t; t.s = "Shrine"; OK(f(&t, "Shrine")); OK(f(&t, "SHRINE")); OK(!f(&t, "Temple")); t.s = 0; OK(f(&t, "")); OK(!f(&t, "x"));
    if (bad) { printf("0048bc70_TEST FAIL\n"); return 1; }
    printf("0048bc70_TEST PASS\n");
    return 0;
}
