// Behaviour test for 0x00C88900: the deleting destructor of CNullAudioStream -- the destructor, then operator delete when bit 0 of the flags is set
// Flags 0 to 3; the call returns the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void* __fastcall Function(void* self, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCNullAudioStream@@UAEPAXI@Z")
static long g_self[3];
void __cdecl operator delete(void* memory) { CHECK(memory == g_self); Log("free"); }

extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_self); Log("destroy"); }
#pragma comment(linker, "/alternatename:??1CNullAudioStream@@UAE@XZ=@Destroy@4")
extern "C" long __fastcall GetLength(void* self) { return 11; } extern "C" long __fastcall Seek(void* self, void*, unsigned long a, bool b) { return 12; } extern "C" long __fastcall Read(void* self, void*, void* a, unsigned long b) { return 13; } extern "C" long __fastcall GetRate(void* self) { return 14; } extern "C" long __fastcall GetState(void* self) { return 15; }
#pragma comment(linker, "/alternatename:?GetLength@CNullAudioStream@@UAEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:?Seek@CNullAudioStream@@UAEJK_N@Z=@Seek@16")
#pragma comment(linker, "/alternatename:?Read@CNullAudioStream@@UAEJPAUSAudioBuffer@@K@Z=@Read@16")
#pragma comment(linker, "/alternatename:?GetRate@CNullAudioStream@@UAEJXZ=@GetRate@4")
#pragma comment(linker, "/alternatename:?GetState@CNullAudioStream@@UAEJXZ=@GetState@4")

int main()
{
    for (unsigned int k = 0; k < 4; ++k) { CHECK((FillStack(), Function)(g_self, 0, k) == g_self); EXPECT(k & 1 ? "destroy free " : "destroy "); }
    printf(g_fails ? "00c88900_TEST FAIL\n" : "PASS_00c88900\n");
    return g_fails ? 1 : 0;
}
