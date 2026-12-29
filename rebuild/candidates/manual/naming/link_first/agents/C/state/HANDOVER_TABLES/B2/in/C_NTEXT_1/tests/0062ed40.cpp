// Behaviour test for 0x0062ED40: std::vector<CIntelligentPointer<CThing> >::vector(const vector&) -- room for as many pointers, each made from its original
// 0 to 5 pointers of 8 bytes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$_Construct@V?$CIntelligentPointer@VCThing@@@@V1@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@ABV1@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void* const* other);
#pragma comment(linker, "/alternatename:@Function@12=??0?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@ABV01@@Z")
static long g_block[12]; static long* g_self[4]; static long g_from[12]; static int g_next; static unsigned int g_n;
extern "C" void* __fastcall Base(long** self, void*, unsigned int n, const void* allocator) { CHECK(self == g_self && n == g_n && allocator); self[0] = self[1] = g_block; self[2] = g_block + n * 2; Log("base"); return self; }
class CThing; template<class T> class CIntelligentPointer;
namespace std {
template<class T, class V> void __fastcall _Construct(T* at, const V& from);
template<> void __fastcall _Construct(CIntelligentPointer<CThing>* at, const CIntelligentPointer<CThing>& from) { CHECK((long*)at == g_block + g_next * 2 && (const long*)&from == g_from + g_next * 2); ++g_next; }
}
#pragma comment(linker, "/alternatename:??0?$_Vector_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@IABV?$allocator@V?$CIntelligentPointer@VCThing@@@@@1@@Z=@Base@16")
int main()
{
    char* const level = Here();
    for (g_n = 0; g_n < 6; ++g_n) { void* other[3] = { g_from, g_from + g_n * 2, g_from + 12 }; g_next = 0; g_self[1] = 0; g_self[3] = (long*)0x5A5A5A5A; CHECK((Dirty(), Function(g_self, 0, other)) == g_self); EXPECT("base "); CHECK(g_next == (int)g_n && g_self[0] == g_block && g_self[1] == g_block + g_n * 2 && g_self[2] == g_self[1] && g_self[3] == (long*)0x5A5A5A5A); }
    CHECK(Here() == level);
    printf(g_fails ? "0062ed40_TEST FAIL\n" : "0062ed40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
