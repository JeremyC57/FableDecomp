// Behaviour test for 0x00CBAC70: std::__push_heap over pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > -- moves the hole up to the place of the value
// Every hole and top of shuffled heaps of up to 15 pairs, values above, between and below; strings and counts stay in balance, and only the block of the pair that the hole held goes, once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

// a string of the test is one long, its number; the live ones are counted
static int g_live;
extern "C" void* __fastcall CopyString(long* self, void*, const long* other) { CHECK(*other > 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self > 0); *self = -1; --g_live; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
extern "C" const void* __fastcall AssignString(long* self, void*, const long* other) { CHECK(*self > 0 && *other > 0); *self = *other; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
extern "C" bool __fastcall FastCompare(const long* self, void*, const long* other) { CHECK(*self > 0 && *other > 0); return *self < *other; }
#pragma comment(linker, "/alternatename:?FastCompare@CCharString@@QBE_NABV1@@Z=@FastCompare@12")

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

extern "C" void __fastcall Function(Pair* first, int hole, int top, Pair value, long comp);
#pragma comment(linker, "/alternatename:@Function@28=??$__push_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@HU12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@HHU10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@Z")
int main()
{
    int names[16];
    for (int seed = 0; seed < 12; ++seed) for (int hole = 0; hole < 15; ++hole) for (int top = 0; top < 3; ++top) {
        if (top > hole) continue; Shuffle(names, 16, seed * 31 + hole); Prepare(names, 15); int want[15], i, h = hole; for (i = 0; i < 15; ++i) want[i] = names[i]; int v = names[15]; for (int p = (h - 1) / 2; h > top && want[p] < v; p = (h - 1) / 2) { want[h] = want[p]; h = p; } want[h] = v;
        char gone[40]; gone[0] = 0; if (names[hole] % 4 != 3) sprintf(gone, "destroy%d ", names[hole]); (FillStack(), Function)(g_heap, hole, top, Make(v), 0); CHECK(Right(15)); for (i = 0; i < 15; ++i) if (g_heap[i].Name != 100 + want[i]) { CHECK(!"order"); break; } EXPECT(gone); CHECK(g_gone == (gone[0] != 0) && (!g_gone || g_deleted == &g_blocks[names[hole]]));
    }
    printf(g_fails ? "00cbac70_TEST FAIL\n" : "00cbac70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
