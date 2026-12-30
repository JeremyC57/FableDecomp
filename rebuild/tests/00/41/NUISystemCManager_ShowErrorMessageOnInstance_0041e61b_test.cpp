// Behaviour test for 0x0041E61B: ShowErrorMessage(ERRORMESSAGE_TYPE) -- hands the type to the one user interface manager
// Both types and a third number.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(long type);
#pragma comment(linker, "/alternatename:@Function@4=?ShowErrorMessage@@YIXW4ERRORMESSAGE_TYPE@@@Z")
static long g_manager, g_type;
extern "C" void* __fastcall GetInstance() { Log("instance"); return &g_manager; }
extern "C" void __fastcall Show(void* self, void*, long type) { CHECK(self == &g_manager && type == g_type); Log("show"); }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@0")
#pragma comment(linker, "/alternatename:?ShowErrorMessage@CManager@NUISystem@@QAEXW4ERRORMESSAGE_TYPE@@@Z=@Show@12")
int main()
{
    char* const level = Here();
    for (g_type = 0; g_type < 3; ++g_type) { (Dirty(), Function(g_type)); EXPECT("instance show "); }
    CHECK(Here() == level);
    printf(g_fails ? "0041e61b_TEST FAIL\n" : "0041e61b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
