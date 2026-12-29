// Behaviour test for 0x00CBD310: std::vector<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > >::push_back(pair) -- constructs the pair at the end, growing when full
// Twenty pushes from the empty vector, with and without a count block; the counts, the strings and the order stay right over each growth.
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
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; }
static void __fastcall DestroyData(void* data) { CHECK(data != 0); LogF("destroy%d", *(int*)data); }

struct Pair { long Name; void* Data; Block* Info; };
extern "C" void __fastcall Function(void* self, void* edx, const Pair* pair);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@@Z")
int main()
{
    static Block blocks[20]; static int data[20]; Pair* self[4] = { 0, 0, 0, (Pair*)0x5A5A5A5A }; int grown = 0;
    for (int k = 0; k < 20; ++k) {
        blocks[k].Count = 1; blocks[k].Destroy = DestroyData; blocks[k].Data = &data[k]; Pair pair = { 100 + k, &data[k], k % 3 ? &blocks[k] : 0 }; Pair* before = self[0]; bool full = self[1] == self[2]; (FillStack(), Function)(self, 0, &pair); if (self[0] != before) ++grown; CHECK(full == (self[0] != before));
        CHECK(self[1] - self[0] == k + 1 && self[2] >= self[1] && g_live == k + 1 && g_gone == 0); for (int i = 0; i <= k; ++i) CHECK(self[0][i].Name == 100 + i && self[0][i].Data == &data[i] && self[0][i].Info == (i % 3 ? &blocks[i] : 0) && blocks[i].Count == (i % 3 ? 2u : 1u));
    }
    CHECK(grown == 6 && self[2] - self[0] == 32 && self[3] == (Pair*)0x5A5A5A5A);
    printf(g_fails ? "00cbd310_TEST FAIL\n" : "00cbd310_TEST PASS\n");
    return g_fails ? 1 : 0;
}
