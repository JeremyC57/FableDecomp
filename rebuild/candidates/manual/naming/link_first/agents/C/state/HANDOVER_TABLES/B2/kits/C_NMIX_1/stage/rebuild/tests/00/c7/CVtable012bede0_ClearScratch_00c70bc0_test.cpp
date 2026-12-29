// Behaviour test for 0x00C70BC0: CSalRenderHrtfSSE2::ClearFilterHistory() -- zeroes the 64 samples in front of the audio buffer
// The bytes before and behind keep their values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ClearFilterHistory@CSalRenderHrtfSSE2@@UAEXXZ")
static char g_memory[0x240], g_self[0x1BC];
int main()
{
    char* audio = (char*)(((unsigned long)g_memory + 0x10F) & ~15); memset(g_memory, 0x5A, sizeof g_memory); At<char*>(g_self, 0x1B8) = audio; Function(g_self);
    for (char* p = g_memory; p < g_memory + sizeof g_memory; ++p) CHECK(*p == (p >= audio - 128 && p < audio ? 0 : 0x5A)); CHECK(At<char*>(g_self, 0x1B8) == audio);
    printf(g_fails ? "00c70bc0_TEST FAIL\n" : "00c70bc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
