// Behaviour test for 0x0047B330: CHeroLogBookEntry's scalar deleting destructor
// The three texts go last to first; the entry goes to operator delete only with bit 0 of the flags; the entry is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows

extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCHeroLogBookEntry@CHeroLogBook@@QAEPAXI@Z")
static char g_entry[0xC]; extern "C" void __fastcall Free(char* text) { char b[20]; sprintf(b, "text%d", (int)(text - g_entry)); Log(b); }
void __cdecl operator delete(void* p) { CHECK(p == g_entry); Log("delete"); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Free@4")
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) { Poison(); CHECK(Function(g_entry, 0, flags) == g_entry); EXPECT(flags & 1 ? "text8 text4 text0 delete " : "text8 text4 text0 "); }
    printf(g_fails ? "0047b330_TEST FAIL\n" : "AUTO_TINY_0047b330_TEST PASS\n");
    return g_fails ? 1 : 0;
}
