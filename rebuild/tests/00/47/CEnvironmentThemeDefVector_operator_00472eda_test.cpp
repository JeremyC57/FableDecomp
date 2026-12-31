// Behaviour test for 0x00472EDA vector<CEnvironmentThemeDef>::operator=(const vector&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??4CEnvironmentThemeDef@@QAEAAV0@ABV0@@Z=@assign@12")
#pragma comment(linker, "/alternatename:??0CEnvironmentThemeDef@@QAE@ABV0@@Z=@copy@12")
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@IAEXXZ=@clear@4")
#pragma comment(linker, "/alternatename:@row@12=??4?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEAAV01@ABV01@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
class CEnvironmentThemeDef { public: long w[49]; };                    // 0xC4 bytes
typedef CEnvironmentThemeDef E; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < 49; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
static char g_log[64]; static int g_l; static void Log(char c) { if (g_l < 63) g_log[g_l++] = c; g_log[g_l] = 0; }
static E g_to[8], g_from[8], g_new[8]; static E *g_d1, *g_d2; static unsigned g_n; static const E *g_f1, *g_f2; static Vec* g_vec; static int g_bad;
extern "C" E* __fastcall assign(E* t, void*, const E* from) { Log('a'); *t = *from; return t; }
extern "C" E* __fastcall copy(E* t, void*, const E* from) { Log('c'); *t = *from; return t; }
extern "C" void __fastcall clear(Vec* t) { Log('x'); if (t != g_vec || t->first != g_to) ++g_bad; }
namespace std {
struct __false_type {};
template<class F> void __fastcall __destroy_aux(F first, F last, const __false_type& tag) { Log('d'); g_d1 = first; g_d2 = last; if (!&tag) ++g_bad; }
template void __fastcall __destroy_aux<E*>(E*, E*, const __false_type&);
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned n, I first, I last)
    { Log('n'); if ((void*)this != g_vec) ++g_bad; g_n = n; g_f1 = first; g_f2 = last; for (int i = 0; first != last; ++first, ++i) g_new[i] = *first; return g_new; } };
template E* vector<E>::_M_allocate_and_copy<const E*>(unsigned, const E*, const E*);
}
extern "C" Vec* __fastcall row(Vec* t, void*, const Vec* from);

int main()
{
    for (int a = 0; a <= 4; ++a) for (int cap = a; cap <= 6; ++cap) for (int b = 0; b <= 6; ++b) {
        ++g_case; for (int i = 0; i < 8; ++i) { g_to[i] = Make(i + 1); g_from[i] = Make(i + 101); g_new[i] = Make(-1); }
        Vec v = { g_to, g_to + a, g_to + cap }; const Vec x = { g_from, g_from + b, g_from + 7 }; g_vec = &v; g_l = g_bad = 0; g_log[0] = 0;
        Vec* r = row(&v, 0, &x);
        CHECK(r == &v && g_bad == 0 && x.first == g_from && x.last == g_from + b && x.end == g_from + 7);
        char want[16]; int w = 0;
        if (b > cap) { want[w++] = 'n'; want[w++] = 'x'; CHECK(g_n == (unsigned)b && g_f1 == g_from && g_f2 == g_from + b && v.first == g_new && v.last == g_new + b && v.end == g_new + b); }
        else {
            for (int k = 0; k < b && k < a; ++k) want[w++] = 'a';
            if (a >= b) { want[w++] = 'd'; } else for (int k2 = a; k2 < b; ++k2) want[w++] = 'c';
            CHECK(v.first == g_to && v.last == g_to + b && v.end == g_to + cap);
        }
        want[w] = 0; CHECK(strcmp(want, g_log) == 0); if (b <= cap && a >= b) CHECK(g_d1 == g_to + b && g_d2 == g_to + a);
        for (int m = 0; m < 8; ++m) { CHECK(Same(v.first[m], m < b ? Make(m + 101) : b > cap ? Make(-1) : Make(m + 1))); CHECK(Same(g_from[m], Make(m + 101))); }
    }
    Vec s = { g_to, g_to + 3, g_to + 4 }; g_vec = &s; g_l = 0; g_log[0] = 0; CHECK(row(&s, 0, &s) == &s && g_l == 0 && s.first == g_to && s.last == g_to + 3 && s.end == g_to + 4);   // to itself: nothing happens
    puts("00472eda_TEST PASS");
    return 0;
}
