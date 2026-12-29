// Behaviour test for 0x00CBD670: CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, ..>::Insert(key, value) -- appends a pair and marks the map unsorted
// A value without a block, a shared one, and one whose last reference goes in the call; the pointer of the local pair is empty when its string ends.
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

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; }
static void __fastcall DestroyData(void* data) { CHECK(data != 0); LogF("destroy%d", *(int*)data); }

extern "C" void __fastcall EndPair(long* self) { CHECK(self[1] == 0 && self[2] == 0); EndString(self); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndPair@4")
extern "C" void __fastcall Function(void* self, void* edx, const long* key, void* const* value);
#pragma comment(linker, "/alternatename:@Function@16=?Insert@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEXABVCCharString@@ABV?$CCountedPointer@VCEntityScriptBindingBase@@@@@Z")
static char g_self[0x10]; static Block g_block; static int g_data = 3; static int g_mode;
extern "C" void __fastcall PushBack(void* vector, void*, void** pair) { CHECK(vector == g_self && g_live == 1 && (long)pair[0] == 7 && pair[1] == (void*)&g_data && pair[2] == (void*)(g_mode ? &g_block : 0) && g_self[0x0D] == 0); if (g_mode) CHECK(g_block.Count == 5); if (g_mode == 2) g_block.Count = 1; Log("push"); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@@Z=@PushBack@12")
int main()
{
    for (g_mode = 0; g_mode < 3; ++g_mode) {
        long key = 7; void* value[2] = { &g_data, g_mode ? &g_block : 0 }; g_block.Count = 4; g_block.Destroy = DestroyData; g_block.Data = &g_data; memset(g_self, 0, sizeof g_self); g_gone = 0; g_deleted = 0; (FillStack(), Function)(g_self, 0, &key, value);
        EXPECT(g_mode == 2 ? "push destroy3 " : "push "); CHECK(g_live == 0 && g_self[0x0D] == 1 && g_self[0x0C] == 0 && g_gone == (g_mode == 2) && (g_mode != 2 || g_deleted == &g_block) && g_block.Count == (g_mode == 2 ? 0u : 4u) && value[0] == &g_data);
    }
    printf(g_fails ? "00cbd670_TEST FAIL\n" : "00cbd670_TEST PASS\n");
    return g_fails ? 1 : 0;
}
