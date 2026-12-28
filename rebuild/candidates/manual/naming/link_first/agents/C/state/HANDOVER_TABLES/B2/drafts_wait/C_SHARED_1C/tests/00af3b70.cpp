// Behaviour test for 0x00AF3B70: std::sort over pairs of 16 bytes
// It links the row's own object. Expected from the code of Fable.exe: an empty range is left alone; else __introsort_loop gets the whole range and twice the binary logarithm of its length as depth, then the first 16 elements go to __insertion_sort and the others to __unguarded_insertion_sort_aux.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 16 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
static void Loop(char* first, char* last, void* type, int depth, int compare) { CHECK(!type && compare == 0x1234); sprintf(g_log + strlen(g_log), "loop %d-%d depth %d ", At(first), At(last), depth); }
static void Insert(char* first, char* last, int compare) { CHECK(compare == 0x1234); sprintf(g_log + strlen(g_log), "insert %d-%d ", At(first), At(last)); }
static void Rest(char* first, char* last, void* type, int compare) { CHECK(!type && compare == 0x1234); sprintf(g_log + strlen(g_log), "rest %d-%d ", At(first), At(last)); }
extern "C" void __fastcall Function(char* first, char* last, int compare);
#pragma comment(linker, "/alternatename:@Function@12=??$sort@PAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@Z")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
class CCharString; namespace NParticleEngine { class CRegisteredPSCInfo; }
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[4]; }; }
typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo > TElement; typedef CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo > TCompare;
namespace std {
template<class I, class T, class S, class C> void __fastcall __introsort_loop(I first, I last, T* type, S depth, C compare) { Loop((char*)first, (char*)last, type, depth, (int&)compare); }
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C compare) { Insert((char*)first, (char*)last, (int&)compare); }
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C compare) { Rest((char*)first, (char*)last, type, (int&)compare); }
}
template void __fastcall std::__introsort_loop(TElement*, TElement*, TElement*, int, TCompare);
template void __fastcall std::__insertion_sort(TElement*, TElement*, TCompare);
template void __fastcall std::__unguarded_insertion_sort_aux(TElement*, TElement*, TElement*, TCompare);
int main()
{
    for (int n = 0; n < 70; ++n) {
        Function(g_first, g_first + n * SIZE, 0x1234); int depth = 0; for (int i = n; i > 1; i /= 2) depth += 2;
        if (n) { sprintf(g_want, "loop 0-%d depth %d ", n, depth); if (n > 16) sprintf(g_want + strlen(g_want), "insert 0-16 rest 16-%d ", n); else sprintf(g_want + strlen(g_want), "insert 0-%d ", n); }
        SAME();
    }
    printf(g_fails ? "00af3b70_TEST FAIL\n" : "00af3b70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
