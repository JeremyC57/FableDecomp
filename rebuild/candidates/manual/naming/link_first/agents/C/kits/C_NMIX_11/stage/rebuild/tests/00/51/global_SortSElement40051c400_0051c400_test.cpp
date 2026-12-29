// Behaviour test for 0x0051C400: std::sort of pointers to buildings with CIsHouseLargerThan
// An empty range does nothing; else the introsort loop with twice the binary logarithm as its depth, then the last insertion sort, in two parts above 16.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
class CThingBuilding; class CIsHouseLargerThan { public: char Value; }; typedef CThingBuilding* CMorph; typedef CIsHouseLargerThan CLess;
static long Comp(const CLess& c) { return (unsigned char)c.Value; }
static const char* g_a; static long g_comp;
static void Note(const char* what, const void* first, const void* last) { char b[60]; sprintf(b, "%s(%d,%d)", what, ((const char*)first - g_a) / 4, ((const char*)last - g_a) / 4); Log(b); CHECK(((const char*)first - g_a) % 4 == 0 && ((const char*)last - g_a) % 4 == 0); }
namespace std {
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp);
template<> void __fastcall __insertion_sort(CMorph* first, CMorph* last, CLess comp) { Note("sort", first, last); CHECK(Comp(comp) == g_comp); }
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C comp);
template<> void __fastcall __unguarded_insertion_sort_aux(CMorph* first, CMorph* last, CMorph* type, CLess comp) { Note("rest", first, last); CHECK(type == 0 && Comp(comp) == g_comp); }
}
namespace std {
template<class I, class T, class S, class C> void __fastcall __introsort_loop(I first, I last, T* type, S depth, C comp);
template<> void __fastcall __introsort_loop(CMorph* first, CMorph* last, CMorph* type, int depth, CLess comp) { Note("loop", first, last); char b[20]; sprintf(b, "depth=%d", depth); Log(b); CHECK(type == 0 && Comp(comp) == g_comp); }
}

extern "C" void __fastcall Function(void* first, void* last, long comp);
#pragma comment(linker, "/alternatename:@Function@12=??$sort@PAPAVCThingBuilding@@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@0VCIsHouseLargerThan@@@Z")
int main()
{
    static char a[4 * 70]; static const int n[] = { 1, 2, 3, 4, 15, 16, 17, 63, 64 }, lg[] = { 0, 1, 1, 2, 3, 4, 4, 5, 6 }; g_a = a; g_comp = 0x45; Function(a, a, 0x45); EXPECT("");
    for (int i = 0; i < 9; ++i) { char want[90]; Function(a, a + 4 * n[i], 0x45); int c = sprintf(want, "loop(0,%d) depth=%d ", n[i], 2 * lg[i]); if (n[i] > 16) sprintf(want + c, "sort(0,16) rest(16,%d) ", n[i]); else sprintf(want + c, "sort(0,%d) ", n[i]); EXPECT(want); }
    printf(g_fails ? "0051c400_TEST FAIL\n" : "0051c400_TEST PASS\n");
    return g_fails ? 1 : 0;
}
