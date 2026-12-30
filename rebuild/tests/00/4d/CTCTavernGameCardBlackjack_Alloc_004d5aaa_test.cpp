// Behaviour test for 0x004D5AAA: CTCTavernGameCardBlackjack::Alloc(CThing&) -- a new object of 0x378 bytes, made for the thing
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
extern "C" void* __fastcall Function(void* thing);
#pragma comment(linker, "/alternatename:@Function@4=?Alloc@CTCTavernGameCardBlackjack@@SIPAVCTCBase@@AAVCThing@@@Z")
static long g_memory[4], g_thing; static void* g_block;
void* operator new(unsigned int size) { CHECK(size == 0x378); Log("new"); return g_block; }
extern "C" void* __fastcall Construct(void* self, void*, void* thing) { CHECK(self == g_memory && thing == &g_thing); Log("construct"); return self; }
#pragma comment(linker, "/alternatename:??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z=@Construct@12")
int main()
{
    char* const level = Here();
    g_block = g_memory; CHECK((Dirty(), Function(&g_thing)) == g_memory); EXPECT("new construct "); g_block = 0; CHECK(!(Dirty(), Function(&g_thing))); EXPECT("new ");
    CHECK(Here() == level);
    printf(g_fails ? "004d5aaa_TEST FAIL\n" : "004d5aaa_TEST PASS\n");
    return g_fails ? 1 : 0;
}
