// Behaviour test for 0x00AD5B50 std::__insertion_sort over COptimisedVertex::CGroup with a compare function, linked with the row object.
#include <cstdio>
namespace QuadricOptimiserInternals { class COptimisedVertex { public: class CGroup { public: long A, B; }; }; }
typedef QuadricOptimiserInternals::COptimisedVertex::CGroup CGroup; typedef bool (__fastcall* TCompare)(const CGroup&, const CGroup&);
static CGroup g[6]; static int g_calls = 0; static bool g_ok = true; static bool __fastcall Less(const CGroup& a, const CGroup& b) { return a.A < b.A; }
namespace std {
template <class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C compare);
template <class I, class C> void __fastcall __insertion_sort(I first, I last, C compare);                        // the row
template <> void __fastcall __linear_insert(CGroup* first, CGroup* last, CGroup value, TCompare compare)         // stub: 0x00AD4880
{
    g_ok &= first == g + 1 && last == g + 2 + g_calls && value.A == last->A && value.B == last->B; ++g_calls;
    for (; last > first && compare(value, last[-1]); --last) *last = last[-1]; *last = value;
}
template void __fastcall __insertion_sort(CGroup*, CGroup*, TCompare);
}

int main()
{
    static const long key[6] = { 9, 5, 2, 7, 1, 0 }; int i; for (i = 0; i < 6; ++i) { g[i].A = key[i]; g[i].B = 10 * key[i]; }
    std::__insertion_sort(g + 1, g + 5, (TCompare)Less);
    static const long want[6] = { 9, 1, 2, 5, 7, 0 }; bool ok = g_calls == 3 && g_ok;
    for (i = 0; i < 6; ++i) ok &= g[i].A == want[i] && g[i].B == 10 * want[i];
    std::__insertion_sort(g, g, (TCompare)Less); ok &= g_calls == 3; std::__insertion_sort(g, g + 1, (TCompare)Less); ok &= g_calls == 3;
    std::printf(ok ? "00ad5b50_TEST PASS\n" : "00ad5b50_TEST FAIL\n");
    return ok ? 0 : 1;
}
