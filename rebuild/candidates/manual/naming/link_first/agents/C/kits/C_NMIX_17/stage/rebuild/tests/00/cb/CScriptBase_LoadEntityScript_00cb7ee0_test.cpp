// Behaviour test for 0x00CB7EE0: CScriptBase::LoadEntityScript(entityID, script) -- hands a copy of the entity's kept text to the persist loader
// Maps of 0 to 5 entries, every key in and between them, keys that differ in the upper half only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// a string of the test is one long, its number; the live ones are counted
static int g_live;
extern "C" void* __fastcall CopyString(long* self, void*, const long* other) { CHECK(*other > 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self > 0); *self = -1; --g_live; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")

extern "C" void __fastcall Function(void* self, void* edx, unsigned __int64 entity, void* script);
#pragma comment(linker, "/alternatename:@Function@20=?LoadEntityScript@CScriptBase@@IAEX_KAAVCActiveEntityScriptBase@@@Z")
struct Entry { unsigned __int64 Key; unsigned __int64 Uid; long Text; long Pad; };
static char g_self[0x40], g_script[4]; static Entry g_entries[5]; static long g_loaded; static int g_calls;
extern "C" void __fastcall Persist(void* self, void*, void* script, long* text, bool saving) { CHECK(self == g_self && script == g_script && !saving && g_live == 1); g_loaded = *text; CHECK(text < (long*)g_entries || text >= (long*)(g_entries + 5)); ++g_calls; }
#pragma comment(linker, "/alternatename:?DoEntityScriptPersist@CScriptBase@@IAEXAAVCActiveEntityScriptBase@@AAVCCharString@@_N@Z=@Persist@20")
int main()
{
    int i; for (i = 0; i < 5; ++i) { g_entries[i].Key = ((unsigned __int64)(i / 2) << 32) + 10 + 20 * i; g_entries[i].Uid = 1; g_entries[i].Text = 100 + i; }
    for (int n = 0; n <= 5; ++n) {
        At<void*>(g_self, 0x30) = g_entries; At<void*>(g_self, 0x34) = g_entries + n;
        for (int high = 0; high < 4; ++high) for (int low = 0; low < 110; low += 5) { unsigned __int64 key = ((unsigned __int64)high << 32) + low; long want = 0; for (i = 0; i < n; ++i) if (g_entries[i].Key == key) want = 100 + i; g_calls = 0; (FillStack(), Function)(g_self, 0, key, g_script); CHECK(g_calls == (want != 0) && (!want || g_loaded == want) && g_live == 0); }
    }
    printf(g_fails ? "00cb7ee0_TEST FAIL\n" : "00cb7ee0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
