// Behaviour test for 0x00640E60: CTCLight::SetLightDef(def) -- own light data are made when there are none, then colour, radii, flicker and the inverted flag are taken from the definition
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

extern "C" void __fastcall Function(void* self, void*, void** def);
#pragma comment(linker, "/alternatename:@Function@12=?SetLightDef@CTCLight@@QAEXABV?$CDefPointer@$$CBVCLightDef@@@@@Z")

int main()
{
    for (int k = 0; k < 12; ++k) {
        static char light[0x40]; Block block; int holders = k & 3; bool overridden = (k & 4) != 0, odd = k >= 8; if (overridden && !holders) continue;        // odd: a flag that is neither 0 nor 1, the light then lets go of its data
        memset(light, 0x5A, sizeof light); light[0x1D] = (char)(odd ? 6 : overridden); block.Count = holders; block.Delete = (void*)DeleteData; block.Data = g_data; g_block = &block;
        bool held = (overridden || odd) && holders; At<void*>(light, 0x10) = held ? g_data : 0; At<void*>(light, 0x14) = held ? &block : 0; if (held) memset(g_data, 0x11, sizeof g_data);
        long def[0x18]; int i; for (i = 0; i < 0x18; ++i) def[i] = 0x01010101 * (i + 0x21 + k); void* handle = def;
        Function(light, 0, &handle); EXPECT(overridden ? "" : odd && holders == 1 ? "data-gone delete new reset " : "new reset "); if (odd && holders) CHECK(block.Count == holders - 1);
        CHECK(light[0x1D] == 1 && handle == def); long* data = (long*)At<void*>(light, 0x10); CHECK(overridden ? (void*)data == g_data : data != 0 && (void*)data != g_data);
        CHECK(data[0] == def[0x28 / 4] && data[1] == def[0x30 / 4] && data[2] == def[0x34 / 4] && data[3] == def[0x38 / 4]);
        CHECK(((char*)data)[0x14] == (char)def[0x58 / 4]); if (overridden) CHECK(block.Count == holders && ((char*)data)[0x15] == 0x11 && data[4] == 0x11111111);
        for (i = 0; i < 0x18; ++i) CHECK(def[i] == 0x01010101 * (i + 0x21 + k));
    }
    printf(g_fails ? "00640e60_TEST FAIL\n" : "00640e60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
