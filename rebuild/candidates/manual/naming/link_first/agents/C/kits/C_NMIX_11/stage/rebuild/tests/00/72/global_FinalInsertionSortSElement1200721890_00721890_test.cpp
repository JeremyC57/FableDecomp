// Behaviour test for 0x00721890: std::__final_insertion_sort of the skeletal morphs
// Up to 16 entries go to one insertion sort; of more the first 16 do and the rest goes to the unguarded one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
namespace std { template<class A, class B> struct pair { A first; B second; }; }
class CSkeletalMorphs { public: class CEntry { public: long MorphName; short Priority; bool SupressesLowerMorphs; }; };
class CIsSkeletalMorphLowerPriorityThan { public: char Value; };
typedef std::pair<CSkeletalMorphs::CEntry, float> CMorph; typedef CIsSkeletalMorphLowerPriorityThan CLess;
static long Comp(const CLess& c) { return (unsigned char)c.Value; }
static const char* g_a; static long g_comp;
static void Note(const char* what, const void* first, const void* last) { char b[60]; sprintf(b, "%s(%d,%d)", what, ((const char*)first - g_a) / 12, ((const char*)last - g_a) / 12); Log(b); CHECK(((const char*)first - g_a) % 12 == 0 && ((const char*)last - g_a) % 12 == 0); }
namespace std {
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp);
template<> void __fastcall __insertion_sort(CMorph* first, CMorph* last, CLess comp) { Note("sort", first, last); CHECK(Comp(comp) == g_comp); }
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C comp);
template<> void __fastcall __unguarded_insertion_sort_aux(CMorph* first, CMorph* last, CMorph* type, CLess comp) { Note("rest", first, last); CHECK(type == 0 && Comp(comp) == g_comp); }
}

extern "C" void __fastcall Function(void* first, void* last, long comp);
#pragma comment(linker, "/alternatename:@Function@12=??$__final_insertion_sort@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@0VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    static char a[12 * 50]; static const int n[] = { 0, 1, 15, 16, 17, 40 }; g_a = a; g_comp = 0x45;
    for (int i = 0; i < 6; ++i) { char want[60]; Function(a, a + 12 * n[i], 0x45); if (n[i] > 16) sprintf(want, "sort(0,16) rest(16,%d) ", n[i]); else sprintf(want, "sort(0,%d) ", n[i]); EXPECT(want); }
    printf(g_fails ? "00721890_TEST FAIL\n" : "00721890_TEST PASS\n");
    return g_fails ? 1 : 0;
}
