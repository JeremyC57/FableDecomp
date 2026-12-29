// Behaviour test for 0x00C888F0: the constructor of CNullAudioStream -- its class table and nothing else
// Each slot of the table is called; the words behind the object, the stack and the registers stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void* __fastcall Function(void* self, void* edx, void* source, const void* segment);
#pragma comment(linker, "/alternatename:@Function@16=??0CNullAudioStream@@QAE@PAXABUPKCBufferedReaderParams@@@Z")
static long g_self[3];

extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_self); Log("destroy"); }
#pragma comment(linker, "/alternatename:??1CNullAudioStream@@UAE@XZ=@Destroy@4")
extern "C" long __fastcall GetLength(void* self) { return 11; } extern "C" long __fastcall Seek(void* self, void*, unsigned long a, bool b) { return 12; } extern "C" long __fastcall Read(void* self, void*, void* a, unsigned long b) { return 13; } extern "C" long __fastcall GetRate(void* self) { return 14; } extern "C" long __fastcall GetState(void* self) { return 15; }
#pragma comment(linker, "/alternatename:?GetLength@CNullAudioStream@@UAEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:?Seek@CNullAudioStream@@UAEJK_N@Z=@Seek@16")
#pragma comment(linker, "/alternatename:?Read@CNullAudioStream@@UAEJPAUSAudioBuffer@@K@Z=@Read@16")
#pragma comment(linker, "/alternatename:?GetRate@CNullAudioStream@@UAEJXZ=@GetRate@4")
#pragma comment(linker, "/alternatename:?GetState@CNullAudioStream@@UAEJXZ=@GetState@4")

static void* g_answer;
// three values that the compiler holds in registers over the call: a function that does not give back the registers or the stack spoils them
extern "C" { long g_held[3] = { 0x1234567, 0x2345678, 0x3456789 }; }
#pragma optimize("gty", on)
static __declspec(noinline) bool Kept() { long x = g_held[0], y = g_held[1], z = g_held[2]; g_answer = (FillStack(), Function)(g_self, 0, 0, 0); return x == g_held[0] && y == g_held[1] && z == g_held[2]; }
#pragma optimize("", on)
int main()
{
    g_self[1] = g_self[2] = 0x5A5A5A5A; CHECK(Kept() && g_answer == g_self && g_self[1] == 0x5A5A5A5A && g_self[2] == 0x5A5A5A5A); void** t = (void**)g_self[0];
    CHECK(((long (__fastcall*)(void*))t[1])(g_self) == 11 && ((long (__fastcall*)(void*, void*, unsigned long, bool))t[2])(g_self, 0, 1, true) == 12 && ((long (__fastcall*)(void*, void*, void*, unsigned long))t[3])(g_self, 0, 0, 1) == 13);
    CHECK(((long (__fastcall*)(void*))t[4])(g_self) == 14 && ((long (__fastcall*)(void*))t[5])(g_self) == 15); CHECK(((void* (__fastcall*)(void*, void*, unsigned int))t[0])(g_self, 0, 0) == g_self); EXPECT("destroy ");
    printf(g_fails ? "00c888f0_TEST FAIL\n" : "00c888f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
