// Links the row object: std::sort hands the range to __introsort_loop with twice its logarithm, then to __final_insertion_sort; both are recorded here.
#include <stdio.h>
#include <string.h>
enum EBodyLocation { NONE };
class CWoundMorphs { public: class CEntry { public: long words[10]; }; };
namespace std { template<class A, class B> struct pair { A first; B second; }; }
template<class K, class V> class CKeyPairCompareLess {};

typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> TEntry;
typedef CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> TLess;
namespace std {
template<class I, class C> void __fastcall sort(I first, I last, C comp);
template<class I, class T, class D, class C> void __fastcall __introsort_loop(I first, I last, T*, D depth, C comp);
template<class I, class C> void __fastcall __final_insertion_sort(I first, I last, C comp);
}
static int g_order; static const TEntry *g_f1, *g_l1, *g_f2, *g_l2, *g_type; static int g_depth;
template<> void __fastcall std::__introsort_loop(TEntry* f, TEntry* l, TEntry* t, int depth, TLess) { g_order = g_order * 10 + 1; g_f1 = f; g_l1 = l; g_type = t; g_depth = depth; }
template<> void __fastcall std::__final_insertion_sort(TEntry* f, TEntry* l, TLess) { g_order = g_order * 10 + 2; g_f2 = f; g_l2 = l; }
#define CHECK(x) if (!(x)) { printf("007597c0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static TEntry a[40]; TLess less;
    std::sort(a + 1, a + 1, less);
    CHECK(g_order == 0)
    std::sort(a, a + 20, less);
    CHECK(g_order == 12 && g_f1 == a && g_l1 == a + 20 && g_f2 == a && g_l2 == a + 20 && g_type == 0 && g_depth == 8)
    g_order = 0;
    std::sort(a + 2, a + 3, less);
    CHECK(g_order == 12 && g_f1 == a + 2 && g_l2 == a + 3 && g_depth == 0)
    std::sort(a, a + 3, less);  CHECK(g_depth == 2)
    std::sort(a, a + 32, less); CHECK(g_depth == 10)
    printf("007597c0_TEST PASS\n");
    return 0;
}
