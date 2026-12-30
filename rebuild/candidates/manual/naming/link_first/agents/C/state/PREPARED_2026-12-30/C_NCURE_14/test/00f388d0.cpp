// Behaviour test for 0x00F388D0 CGPUScratchBufferTextureManager's deleting destructor, linked with the row's object: the destructor runs once, bit 0 of the flags frees the object, the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[512];                                               // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 500) strcat(g_words, s); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
extern "C" void UnusedSlot() { printf("FAIL: a function was called that the row does not use\n"); exit(3); }   // the other names in the object

#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedSlot")   // called by the constructor in the same object
static char g_object[0x48];
extern "C" void __fastcall End(void* object) { Word(object == g_object ? "destructor; " : "destructor? "); }              // 0x00F37570
#pragma comment(linker, "/alternatename:??1CGPUScratchBufferTextureManager@@UAE@XZ=@End@4")
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete? "); }
extern "C" void* __fastcall Destroy(void* object, int, unsigned flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCGPUScratchBufferTextureManager@@UAEPAXI@Z")

int main()
{
    CHECK(Destroy(g_object, 0, 0) == g_object && strcmp(g_words, "destructor; ") == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_object, 0, 1) == g_object && strcmp(g_words, "destructor; delete; ") == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_object, 0, 6) == g_object && strcmp(g_words, "destructor; ") == 0);
    puts("PASS_00f388d0");
    return 0;
}
