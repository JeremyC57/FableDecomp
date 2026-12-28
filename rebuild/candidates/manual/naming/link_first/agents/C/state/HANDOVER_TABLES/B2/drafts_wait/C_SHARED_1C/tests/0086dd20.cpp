// Behaviour test for 0x0086DD20: std::sort over pairs of 12 bytes
// It links the row's own object. Expected from the code of Fable.exe: an empty range is left alone; else __introsort_loop gets the whole range and twice the binary logarithm of its length as depth, then __final_insertion_sort gets the whole range.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 12 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
static void Loop(char* first, char* last, void* type, int depth, int compare) { CHECK(!type && compare == 0x1234); sprintf(g_log + strlen(g_log), "loop %d-%d depth %d ", At(first), At(last), depth); }
static void Final(char* first, char* last, int compare) { CHECK(compare == 0x1234); sprintf(g_log + strlen(g_log), "final %d-%d ", At(first), At(last)); }
extern "C" void __fastcall Function(char* first, char* last, int compare);
#pragma comment(linker, "/alternatename:@Function@12=??$sort@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
class CRandomAppearanceMorph { public: class CTextureMorph; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[3]; }; }
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph > TElement; typedef CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph > TCompare;
namespace std {
template<class I, class T, class S, class C> void __fastcall __introsort_loop(I first, I last, T* type, S depth, C compare) { Loop((char*)first, (char*)last, type, depth, (int&)compare); }
template<class I, class C> void __fastcall __final_insertion_sort(I first, I last, C compare) { Final((char*)first, (char*)last, (int&)compare); }
}
template void __fastcall std::__introsort_loop(TElement*, TElement*, TElement*, int, TCompare);
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, TCompare);
int main()
{
    for (int n = 0; n < 70; ++n) {
        Function(g_first, g_first + n * SIZE, 0x1234); int depth = 0; for (int i = n; i > 1; i /= 2) depth += 2;
        if (n) { sprintf(g_want, "loop 0-%d depth %d ", n, depth); sprintf(g_want + strlen(g_want), "final 0-%d ", n); }
        SAME();
    }
    printf(g_fails ? "0086dd20_TEST FAIL\n" : "0086dd20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
