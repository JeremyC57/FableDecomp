// Behaviour test for 0x00720D30: std::sort_heap of the skeletal morphs
// Heaps of 0 to 20 entries come out in order; each step hands the part that is left, one shorter than before, to __adjust_heap.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned long g_seed; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7fff) % n; }
struct Entry { long Name; short Priority; short Flags; float Weight; };                                  // 12 bytes, ordered by the signed word at +4
static Entry Make(int priority, int name) { Entry e; e.Name = name; e.Priority = (short)priority; e.Flags = (short)(name & 1); e.Weight = name * 0.5f; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return memcmp(a, b, n * sizeof(Entry)) == 0; }
static void Put(Entry* a, int n, int spread) { for (int i = 0; i < n; ++i) a[i] = Make(Rnd(spread) - spread / 2, 100 + i); }
namespace std { template<class A, class B> struct pair { A first; B second; }; }
class CSkeletalMorphs { public: class CEntry { public: long MorphName; short Priority; bool SupressesLowerMorphs; }; };
class CIsSkeletalMorphLowerPriorityThan { public: char Value; };
typedef std::pair<CSkeletalMorphs::CEntry, float> CMorph; typedef CIsSkeletalMorphLowerPriorityThan CLess;
static long Comp(const CLess& c) { return (unsigned char)c.Value; }
static void Down(Entry* a, int hole, int count, Entry value)                                            // a plain heap step of the test
{
    for (;;) { int c = 2 * hole + 1; if (c >= count) break; if (c + 1 < count && a[c].Priority < a[c + 1].Priority) ++c; if (a[c].Priority <= value.Priority) break; a[hole] = a[c]; hole = c; }
    a[hole] = value;
}
static bool IsHeap(const Entry* a, int n) { for (int i = 1; i < n; ++i) if (a[(i - 1) / 2].Priority < a[i].Priority) return false; return true; }
static bool Ordered(const Entry* a, int n) { for (int i = 1; i < n; ++i) if (a[i].Priority < a[i - 1].Priority) return false; return true; }
static bool AllThere(const Entry* a, int n) { char seen[64]; memset(seen, 0, sizeof seen); for (int i = 0; i < n; ++i) { int k = a[i].Name - 100; if (k < 0 || k >= n || seen[k] || a[i].Weight != a[i].Name * 0.5f) return false; seen[k] = 1; } return true; }
static int g_sifts, g_hole, g_length; static const void* g_first; static long g_comp;
namespace std {
template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C comp);
template<> void __fastcall __adjust_heap(CMorph* first, int hole, int length, CMorph value, CLess comp) { ++g_sifts; g_first = first; g_hole = hole; g_length = length; g_comp = Comp(comp); Down((Entry*)first, hole, length, *(Entry*)&value); }
}

extern "C" void __fastcall Function(Entry* first, Entry* last, long comp);
#pragma comment(linker, "/alternatename:@Function@12=??$sort_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@0VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int k = 0; k < 105; ++k) {
        Entry a[24]; int n = k % 21, i; Put(a, n, 12); a[n] = Make(-99, 5); for (i = n / 2 - 1; i >= 0; --i) Down(a, i, n, a[i]); CHECK(IsHeap(a, n)); g_sifts = 0; g_comp = 0;
        Function(a, a + n, 0x345); CHECK(Ordered(a, n) && AllThere(a, n)); CHECK(a[n].Priority == -99 && a[n].Name == 5); CHECK(g_sifts == (n > 1 ? n - 1 : 0)); if (n > 1) CHECK(g_first == a && g_hole == 0 && g_length == 1 && g_comp == 0x45);
    }
    printf(g_fails ? "00720d30_TEST FAIL\n" : "00720d30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
