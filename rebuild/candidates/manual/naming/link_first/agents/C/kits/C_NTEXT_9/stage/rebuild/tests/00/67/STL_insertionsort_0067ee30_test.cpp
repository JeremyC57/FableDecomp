// Links the row object: std::__insertion_sort of 28-byte stages by falling health: a new first is moved in here, the others go to __unguarded_linear_insert, recorded here.
#include <stdio.h>
#include <string.h>
class CDegradableInfo { public: float health; long graphic[4]; long emitter; bool blocks; };
class CDegradableDef { public: class CIsHealth1GTHealth2 {}; };
static int g_calls, g_wrong; static CDegradableInfo* g_first;
namespace std { template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp); }
void __fastcall __unguarded_linear_insert(CDegradableInfo* last, CDegradableInfo value, CDegradableDef::CIsHealth1GTHealth2)
{
    ++g_calls;
    if (memcmp(&value, last, sizeof value) != 0 || value.health > g_first->health) ++g_wrong;
    CDegradableInfo* next = last; --next;
    while (value.health > next->health) { *last = *next; last = next; --next; }
    *last = value;
}
static void Fill(CDegradableInfo* a, const float* h, int n)
{
    memset(a, 0, n * sizeof *a);
    for (int i = 0; i < n; ++i) { a[i].health = h[i]; for (int k = 0; k < 4; ++k) a[i].graphic[k] = 100 * i + k; a[i].emitter = 1000 + i; a[i].blocks = (i & 1) != 0; }
}
#define CHECK(x) if (!(x)) { printf("0067ee30_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static const float h[6] = { 0.5f, 0.25f, 0.75f, 0.5f, 1.0f, 0.1f };
    static const int want[6] = { 4, 2, 0, 3, 1, 5 };                           // equal healths keep their order
    CDegradableInfo a[6], b[6]; CDegradableDef::CIsHealth1GTHealth2 comp;
    CHECK(sizeof a[0] == 28)
    Fill(a, h, 6); Fill(b, h, 6); g_first = a;
    std::__insertion_sort(a, a, comp);
    CHECK(memcmp(a, b, sizeof a) == 0 && g_calls == 0)
    std::__insertion_sort(a, a + 6, comp);
    for (int i = 0; i < 6; ++i) CHECK(memcmp(&a[i], &b[want[i]], sizeof a[0]) == 0)
    CHECK(g_calls == 3 && g_wrong == 0)                                        // 0.25, the second 0.5 and 0.1; 0.75 and 1.0 are new firsts
    printf("0067ee30_TEST PASS\n");
    return 0;
}
