// Behaviour test for 0x00743EC0: std::__introsort_loop over pairs of 8 bytes with an unsigned key
// It links the row's own object. Expected from the code of Fable.exe: while the range has more than 16 elements it is parted by a copy of the median of its first, middle and last element, the right part goes to the function itself, the left part to the next turn; when the depth is used up __partial_sort gets the whole range.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 8 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
static unsigned int& Key(int i) { return *(unsigned int*)(g_first + i * SIZE); }
static int Cut(int first, int last, int mode) { return mode == 0 ? (first + last) / 2 : mode == 1 ? first + 1 : last - 1; } static int g_mode;           // where the stand-in parts a range
static char* Part(char* first, char* last, const int* v, int compare)
{
    CHECK(compare == 0x1234); int tag = v[1] & 0xFFFF; CHECK((unsigned int)v[0] == Key(tag)); sprintf(g_log + strlen(g_log), "part %d-%d by %d ", At(first), At(last), tag); return g_first + Cut(At(first), At(last), g_mode) * SIZE;
}
static void Heap(char* first, char* middle, char* last, void* type, int compare) { CHECK(!type && compare == 0x1234 && middle == last); sprintf(g_log + strlen(g_log), "heap %d-%d ", At(first), At(last)); }
static int Median(int a, int b, int c) { unsigned int x = Key(a), y = Key(b), z = Key(c); return x < y ? (y < z ? b : x < z ? c : a) : (x < z ? a : y < z ? c : b); }
static void Want(int first, int last, int depth)
{
    while (last - first > 16) {
        if (!depth) { sprintf(g_want + strlen(g_want), "heap %d-%d ", first, last); return; }
        --depth; int cut = Cut(first, last, g_mode); sprintf(g_want + strlen(g_want), "part %d-%d by %d ", first, last, Median(first, first + (last - first) / 2, last - 1)); Want(cut, last, depth); last = cut;
    }
}
extern "C" void __fastcall Function(char* first, char* last, void* type, int depth, int compare);
#pragma comment(linker, "/alternatename:@Function@20=??$__introsort_loop@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@00HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
class CTCCreatureModeManager { public: class CRegisteredModeInfo; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[2]; }; }
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement; typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
namespace std {
template<class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C compare) { return (I)Part((char*)first, (char*)last, pivot.Word, (int&)compare); }
template<class I, class T, class C> void __fastcall __partial_sort(I first, I middle, I last, T* type, C compare) { Heap((char*)first, (char*)middle, (char*)last, type, (int&)compare); }
}
template TElement* __fastcall std::__unguarded_partition(TElement*, TElement*, TElement, TCompare);
template void __fastcall std::__partial_sort(TElement*, TElement*, TElement*, TElement*, TCompare);
int main()
{
    unsigned int seed = 1;
    for (g_mode = 0; g_mode < 3; ++g_mode) for (int keys = 0; keys < 6; ++keys) for (int n = 0; n < 64; ++n) for (int depth = 0; depth < 5; ++depth) {
        for (int i = 0; i < n; ++i) { seed = seed * 1103515245 + 12345; Key(i) = keys == 0 ? (seed >> 16) % 5 : keys == 1 ? i : keys == 2 ? 100 - i : seed; for (int j = 1; j < 2; ++j) (&Key(i))[j] = i + (j - 1) * 0x10000; }
        Function(g_first, g_first + n * SIZE, 0, depth, 0x1234); Want(0, n, depth); SAME();
    }
    printf(g_fails ? "00743ec0_TEST FAIL\n" : "00743ec0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
