// Behaviour test for 0x00C628F0: CPKDecompressedStream::GetChannels()
// Without a decoder -1; with one its slot 5, unchanged.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetChannels@CPKDecompressedStream@@QAEJXZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_stream[0x14]; static void* g_decoder;
extern "C" long __fastcall Ask(void* self) { CHECK(self == &g_decoder); Log("ask"); return -77; }
int main()
{
    CHECK(Function(g_stream) == -1); EXPECT(""); g_decoder = TableWith(5, (void*)Ask); At<void*>(g_stream, 4) = &g_decoder; CHECK(Function(g_stream) == -77); EXPECT("ask ");
    printf(g_fails ? "00c628f0_TEST FAIL\n" : "00c628f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
