// Behaviour test for 0x00743430: std::__insertion_sort over pairs of 8 bytes
// It links the row's own object. Expected from the code of Fable.exe: each element from the second one on goes to __linear_insert, with its place and a copy of it.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 8 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
static int g_copies;
static void Linear(char* first, char* place, const int* v, int compare) { CHECK(first == g_first && compare == 0x1234); int i = At(place); CHECK(v[0] == i * 16 && v[1] == i * 16 + 1); sprintf(g_log + strlen(g_log), "%d ", i); }
extern "C" void __fastcall Function(char* first, char* last, int compare);
#pragma comment(linker, "/alternatename:@Function@12=??$__insertion_sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
class CTCCreatureModeManager { public: class CRegisteredModeInfo; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[2]; }; }
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement; typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
namespace std {
template<class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C compare) { Linear((char*)first, (char*)last, value.Word, (int&)compare); }
}
template void __fastcall std::__linear_insert(TElement*, TElement*, TElement, TCompare);
int main()
{
    for (int n = 0; n < 40; ++n) {
        for (int i = 0; i < 40; ++i) for (int j = 0; j < SIZE / 4; ++j) ((int*)(g_first + i * SIZE))[j] = i * 16 + j;
        Function(g_first, g_first + n * SIZE, 0x1234); for (int k = 1; k < n; ++k) sprintf(g_want + strlen(g_want), "%d ", k); SAME(); CHECK(g_copies == 0);
    }
    printf(g_fails ? "00743430_TEST FAIL\n" : "00743430_TEST PASS\n");
    return g_fails ? 1 : 0;
}
