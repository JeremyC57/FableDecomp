// Behaviour test for 0x0057F109: GFSerialiseVectorBinaryOut<CHeroMarriageInfo> -- the number of marriages, then each through the traits
// Vectors of 0 to 6 elements of 24 bytes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* stream, void* vector);
#pragma comment(linker, "/alternatename:@Function@8=??$GFSerialiseVectorBinaryOut@VCHeroMarriageInfo@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@Z")
static unsigned char g_values[7][24]; static long g_stream, g_length; static int g_next;
extern "C" void __fastcall Long(void* self, void*, long value) { CHECK(self == &g_stream && value == g_length && g_next == 0); Log("long"); }
extern "C" void __fastcall Element(void* self, void*, void* stream, const void* value) { CHECK(stream == &g_stream && g_next < g_length && value == g_values[g_next]); ++g_next; }
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@Long@12")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCDataOutputStream@@ABVCHeroMarriageInfo@@@Z=@Element@16")
int main()
{
    char* const level = Here();
    for (g_length = 0; g_length < 7; ++g_length) { void* vector[3] = { g_values, g_values + g_length, g_values + 7 }; g_next = 0; (Dirty(), Function(&g_stream, vector)); EXPECT("long "); CHECK(g_next == g_length); }
    CHECK(Here() == level);
    printf(g_fails ? "0057f109_TEST FAIL\n" : "0057f109_TEST PASS\n");
    return g_fails ? 1 : 0;
}
