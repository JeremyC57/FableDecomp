// Behaviour test for 0x00CB8230: CScriptBase::AddEntityScriptBinding(binding) -- files the binding under its name in the map, which takes a reference
// The map keeps the pair or not; no memory for the count block.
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

extern "C" void __fastcall Function(void* self, void* edx, void* binding);
#pragma comment(linker, "/alternatename:@Function@12=?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z")
struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };
static long g_blocks[4]; static bool g_noMemory, g_keep; static long g_name = 7; static char g_self[0x40]; static void* g_table[2]; static struct { void* Table; long Fill; } g_binding; static struct { long Name; void* Data; Block* Info; } g_pair;
void* __cdecl operator new(unsigned int size) { CHECK(size == 12); Log("new"); return g_noMemory ? 0 : g_blocks; }
void __cdecl operator delete(void* memory) { Log(memory == g_blocks ? "free-block" : memory == &g_binding ? "free-binding" : "free-other"); }
static const void* __fastcall GetName(void* self) { CHECK(self == &g_binding); return &g_name; }
static void __fastcall Wrong(void*) { CHECK(!"slot"); }
extern "C" void __fastcall PushBack(void* vector, void*, void* pair)
{
    CHECK(vector == g_self + 0x18 && g_live == 1 && g_self[0x25] == 0); memcpy(&g_pair, pair, sizeof g_pair); CHECK(g_pair.Name == 7 && g_pair.Data == &g_binding && g_pair.Info == (g_noMemory ? 0 : (Block*)g_blocks)); if (g_pair.Info) CHECK(g_pair.Info->Count == 2 && g_pair.Info->Data == &g_binding);
    if (g_keep && g_pair.Info) ++g_pair.Info->Count; Log("push");
}
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@@Z=@PushBack@12")
int main()
{
    g_table[0] = (void*)GetName; g_table[1] = (void*)Wrong; g_binding.Table = g_table;
    for (int k = 0; k < 4; ++k) { g_noMemory = k & 1; g_keep = k & 2 ? true : false; g_self[0x25] = 0; memset(g_blocks, 0x5A, sizeof g_blocks); (FillStack(), Function)(g_self, 0, &g_binding); EXPECT(g_noMemory || g_keep ? "new push " : "new push free-binding free-block "); CHECK(g_live == 0 && g_self[0x25] == 1 && g_self[0x24] == 0 && g_blocks[3] == 0x5A5A5A5A); if (g_keep && !g_noMemory) CHECK(g_blocks[0] == 1); }
    printf(g_fails ? "00cb8230_TEST FAIL\n" : "00cb8230_TEST PASS\n");
    return g_fails ? 1 : 0;
}
