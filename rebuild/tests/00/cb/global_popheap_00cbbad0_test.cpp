// Behaviour test for 0x00CBBAD0: std::__pop_heap over pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > -- puts the root at the result, then sifts the value down from the root
// Lengths 1 to 14; what is handed on; strings and counts stay in balance.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$__adjust_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@HU12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@HHU10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@Z=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

// a string of the test is one long, its number; the live ones are counted
static int g_live;
extern "C" void* __fastcall CopyString(long* self, void*, const long* other) { CHECK(*other > 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self > 0); *self = -1; --g_live; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
extern "C" const void* __fastcall AssignString(long* self, void*, const long* other) { CHECK(*self > 0 && *other > 0); *self = *other; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; }
static void __fastcall DestroyData(void* data) { CHECK(data != 0); LogF("destroy%d", *(int*)data); }

struct Pair { long Name; void* Data; Block* Info; };
static Block g_blocks[16]; static int g_data[16]; static Pair g_heap[17];
static Pair Make(int k) { Pair p = { 100 + k, &g_data[k], k % 4 == 3 ? 0 : &g_blocks[k] }; if (p.Info) ++p.Info->Count; ++g_live; return p; }
static void Prepare(const int* names, int n) { int i; g_live = 0; g_gone = 0; for (i = 0; i < 16; ++i) { g_data[i] = i; g_blocks[i].Count = 0; g_blocks[i].Destroy = DestroyData; g_blocks[i].Data = &g_data[i]; } for (i = 0; i < n; ++i) g_heap[i] = Make(names[i]); g_heap[n].Name = 0x5A5A5A5A; }
static void Release(Pair& p) { if (p.Info && !--p.Info->Count) { p.Info->Destroy(p.Info->Data); operator delete(p.Info); } --g_live; }
static bool Right(int n) { int i, j; for (i = 0; i < n; ++i) { int k = g_heap[i].Name - 100; if (k < 0 || k > 15 || g_heap[i].Info != (k % 4 == 3 ? 0 : &g_blocks[k]) || (g_heap[i].Info && g_heap[i].Data != &g_data[k])) return false; }   /* the assignment of two pointers without a block leaves the data word */ for (j = 0; j < 16; ++j) { unsigned long held = 0; for (i = 0; i < n; ++i) held += g_heap[i].Info == &g_blocks[j]; if (g_blocks[j].Count != held) return false; } return g_live == n && g_heap[n].Name == 0x5A5A5A5A; }
static bool Less(const Pair& a, const Pair& b) { return a.Name < b.Name; }
static void Shuffle(int* names, int n, int seed) { int i; for (i = 0; i < n; ++i) names[i] = i; for (i = n - 1; i > 0; --i) { seed = (seed * 1103 + 377) & 0x7FFF; int j = seed % (i + 1), t = names[i]; names[i] = names[j]; names[j] = t; } }

static int g_hole, g_top, g_value, g_pushes; static bool g_drop;
extern "C" void __fastcall AdjustHeap(Pair* first, int hole, int length, Pair value, long) { CHECK(first == g_heap); g_hole = hole; g_top = length; g_value = value.Name; ++g_pushes; if (g_drop) { Release(value); return; } Pair old = first[hole]; first[hole] = value; Release(old); }

class CCharString { public: long Name; }; class CEntityScriptBindingBase; template<class T> class CCountedPointer { public: void* Data; void* Info; }; template<class T> class CCompareString { };      // only the names and sizes count here
namespace std { template<class A, class B> struct pair { A first; B second; }; template<class I, class D, class T, class C> void __fastcall __push_heap(I, D, D, T, C); template<class I, class D, class T, class C> void __fastcall __adjust_heap(I, D, D, T, C); template<class I, class T, class C, class D> void __fastcall __pop_heap(I, I, I, T, C, D*); }
typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > P; typedef CCompareString<CCountedPointer<CEntityScriptBindingBase> > C;
template<> void __fastcall std::__adjust_heap<P*, int, P, C>(P* first, int hole, int length, P value, C) { AdjustHeap((Pair*)first, hole, length, *(Pair*)&value, 0); }
extern "C" void __fastcall Function(Pair* first, Pair* last, Pair* result, Pair value, long comp, int* distance);
#pragma comment(linker, "/alternatename:@Function@32=??$__pop_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@U12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@H@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@00U10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@PAH@Z")
static void ExpectLast(const char* want) { int a = strlen(g_log), b = strlen(want); CHECK(a >= b && !strcmp(g_log + a - b, want)); g_log[0] = 0; }          // before it may stand the ends of pairs that were overwritten
int main()
{
    int names[16];
    for (int n = 1; n <= 14; ++n) for (int place = n - 1; place <= n; ++place) for (int drop = 0; drop < 2; ++drop) {      // drop: the value is not kept, its last reference goes in the call
        Shuffle(names, 16, n * 13 + place); Prepare(names, 15); int v = names[15]; g_drop = drop != 0; g_pushes = 0; (FillStack(), Function)(g_heap, g_heap + n, g_heap + place, Make(v), 0, 0); char want[40]; want[0] = 0; if (v % 4 != 3 && drop) sprintf(want, "destroy%d ", v); ExpectLast(want);
        CHECK(g_pushes == 1 && g_hole == 0 && g_top == n && g_value == 100 + v && Right(15)); CHECK(g_heap[0].Name == 100 + (drop ? names[0] : v) && (place == 0 || g_heap[place].Name == 100 + names[0])); for (int i = 1; i < 15; ++i) if (i != place) CHECK(g_heap[i].Name == 100 + names[i]);
    }
    printf(g_fails ? "00cbbad0_TEST FAIL\n" : "00cbbad0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
