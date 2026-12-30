// Behaviour test for 0x004D805C: CChestDef::Alloc() -- a new object of 0x3c bytes
// Without memory the answer is 0 and nothing is constructed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?Alloc@CChestDef@@SIPAVCDefClassBase@@XZ")
static long g_memory[4], g_thing; static void* g_block;
void* operator new(unsigned int size) { CHECK(size == 0x3c); Log("new"); return g_block; }
extern "C" void* __fastcall Construct(void* self) { CHECK(self == g_memory); Log("construct"); return self; }
#pragma comment(linker, "/alternatename:??0CChestDef@@QAE@XZ=@Construct@4")
int main()
{
    char* const level = Here();
    g_block = g_memory; CHECK((Dirty(), Function()) == g_memory); EXPECT("new construct "); g_block = 0; CHECK(!(Dirty(), Function())); EXPECT("new ");
    CHECK(Here() == level);
    printf(g_fails ? "004d805c_TEST FAIL\n" : "004d805c_TEST PASS\n");
    return g_fails ? 1 : 0;
}
