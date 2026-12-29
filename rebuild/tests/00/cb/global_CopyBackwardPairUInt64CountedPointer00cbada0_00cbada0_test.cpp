// Behaviour test for 0x00CBADA0: std::__copy_backward over pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > -- copies the range from its end, returns the start of the copy
// Ranges of 0 to 5 moved up inside the same storage; elements without a block, with the same block and with a last reference.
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

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; }
static void __fastcall DestroyData(void* data) { CHECK(data != 0); LogF("destroy%d", *(int*)data); }

struct Entry { unsigned __int64 Key; void* Data; Block* Info; };
extern "C" Entry* __fastcall Function(Entry* first, Entry* last, Entry* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy_backward@PAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@PAU12@H@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z")
int main()
{
    static Block blocks[9]; static int data[9];
    for (int n = 0; n <= 5; ++n) for (int by = 1; by <= 2; ++by) for (int kind = 0; kind < 3; ++kind) {                    // kind 0: each its own block, 1: every third without, 2: two and two share one
        Entry e[9], want[9]; int i, w[9], gone = 0; char log[100]; log[0] = 0; for (i = 0; i < 9; ++i) { blocks[i].Count = 0; blocks[i].Destroy = DestroyData; blocks[i].Data = &data[i]; data[i] = i; }
        for (i = 0; i < 9; ++i) { int b = kind == 2 ? i / 2 : i; e[i].Key = 0x100000000ui64 * (i + 1) + i; e[i].Info = kind == 1 && i % 3 == 0 ? 0 : &blocks[b]; e[i].Data = e[i].Info ? &data[b] : &data[i]; if (e[i].Info) ++e[i].Info->Count; w[i] = i; }
        memcpy(want, e, sizeof e); for (i = n - 1; i >= 0; --i) { Block* old = want[1 + i + by].Info; bool same = old == want[1 + i].Info; if (!same && old) { int left = 0; for (int j = 0; j < 9; ++j) left += want[j].Info == old; if (left == 1) { ++gone; sprintf(log + strlen(log), "destroy%d ", old - blocks); } } void* keep = want[1 + i + by].Data; want[1 + i + by] = want[1 + i]; if (same) want[1 + i + by].Data = keep; }
        g_gone = 0; CHECK((FillStack(), Function)(e + 1, e + 1 + n, e + 1 + n + by, 0, 0) == e + 1 + by); CHECK(!memcmp(e, want, sizeof e)); EXPECT(log); CHECK(g_gone == gone); for (i = 0; i < 9; ++i) { unsigned long left = 0; for (int j = 0; j < 9; ++j) left += e[j].Info == &blocks[i]; CHECK(blocks[i].Count == left); }
    }
    printf(g_fails ? "00cbada0_TEST FAIL\n" : "00cbada0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
