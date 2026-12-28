// Behaviour test for 0x00743B70: std::__final_insertion_sort over pairs of 8 bytes
// It links the row's own object. Expected from the code of Fable.exe: with more than 16 elements the first 16 go to __insertion_sort and the others to __unguarded_insertion_sort_aux; a shorter range goes to __insertion_sort alone.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 8 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
static void Insert(char* first, char* last, int compare) { CHECK(compare == 0x1234); sprintf(g_log + strlen(g_log), "insert %d-%d ", At(first), At(last)); }
static void Rest(char* first, char* last, void* type, int compare) { CHECK(!type && compare == 0x1234); sprintf(g_log + strlen(g_log), "rest %d-%d ", At(first), At(last)); }
extern "C" void __fastcall Function(char* first, char* last, int compare);
#pragma comment(linker, "/alternatename:@Function@12=??$__final_insertion_sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
class CTCCreatureModeManager { public: class CRegisteredModeInfo; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[2]; }; }
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement; typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
namespace std {
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C compare) { Insert((char*)first, (char*)last, (int&)compare); }
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C compare) { Rest((char*)first, (char*)last, type, (int&)compare); }
}
template void __fastcall std::__insertion_sort(TElement*, TElement*, TCompare);
template void __fastcall std::__unguarded_insertion_sort_aux(TElement*, TElement*, TElement*, TCompare);
int main()
{
    for (int n = 0; n < 70; ++n) { Function(g_first, g_first + n * SIZE, 0x1234); if (n > 16) sprintf(g_want + strlen(g_want), "insert 0-16 rest 16-%d ", n); else sprintf(g_want + strlen(g_want), "insert 0-%d ", n); SAME(); }
    printf(g_fails ? "00743b70_TEST FAIL\n" : "00743b70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
