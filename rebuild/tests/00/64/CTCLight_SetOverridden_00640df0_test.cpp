// Behaviour test for 0x00640DF0: CTCLight::SetOverridden(overridden) -- own light data are made with the flag and given up with it
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#include <new>
// Light: the counted pointer to the light's own data at +0x10 (data, count block { count, delete function, data }), a flag at +0x1D.
static void* g_block; void* __cdecl operator new(size_t size) { CHECK(size == 0x18); Log("new"); return calloc(1, size); } void __cdecl operator delete(void* block) { CHECK(block == g_block); Log("delete"); }
static char g_data[0x40]; static void __fastcall DeleteData(void* data) { CHECK(data == g_data); Log("data-gone"); }
struct Block { long Count; void* Delete; void* Data; };
extern "C" void __fastcall Reset(void** self, void*, void* data) { CHECK(self[0] == 0 && self[1] == 0); self[0] = data; Log("reset"); }
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCLightInfo@CTCLight@@@@QAEXPAVCLightInfo@CTCLight@@@Z=@Reset@12")

extern "C" void __fastcall Function(void* self, void*, bool overridden);
#pragma comment(linker, "/alternatename:@Function@12=?SetOverridden@CTCLight@@QAEX_N@Z")

int main()
{
    for (int k = 0; k < 16; ++k) {
        static char light[0x40]; Block block; int holders = k & 3; bool overridden = (k & 4) != 0; bool wanted = (k & 8) != 0;
        memset(light, 0x5A, sizeof light); light[0x1D] = overridden; block.Count = holders; block.Delete = (void*)DeleteData; block.Data = g_data; g_block = &block;
        bool held = overridden && holders; At<void*>(light, 0x10) = held ? g_data : 0; At<void*>(light, 0x14) = held ? &block : 0; if (held) memset(g_data, 0x11, sizeof g_data);
        char before[sizeof light]; memcpy(before, light, sizeof light);
        const char* want = overridden == wanted ? "" : wanted ? "new reset " : holders == 1 ? "data-gone delete " : "";
        Function(light, 0, wanted); EXPECT(want);
        CHECK(light[0x1D] == (char)wanted); if (overridden && !wanted) { CHECK(At<void*>(light, 0x10) == 0 && At<void*>(light, 0x14) == 0); if (holders) CHECK(block.Count == holders - 1); }
        else if (!overridden && wanted) CHECK(At<void*>(light, 0x10) != 0 && At<void*>(light, 0x10) != g_data); else CHECK(!memcmp(before, light, sizeof light));
        CHECK(!memcmp(before, light, 0x10) && !memcmp(before + 0x18, light + 0x18, 5) && !memcmp(before + 0x1E, light + 0x1E, sizeof light - 0x1E));
    }
    printf(g_fails ? "00640df0_TEST FAIL\n" : "00640df0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
