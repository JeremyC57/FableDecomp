// Behaviour test for 0x00BB1760 CEngineSubPrimitive2DSprite's deleting destructor, linked with the row's object: the destructor runs once, bit 0 of the flags frees the object, the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[512];                                               // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 500) strcat(g_words, s); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
extern "C" void UnusedSlot() { printf("FAIL: a function was called that the row does not use\n"); exit(3); }   // the other names in the object

#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedSlot")   // called by the constructor in the same object
static char g_object[0xa8];
extern "C" void __fastcall End(void* object) { Word(object == g_object ? "root; " : "root? "); }                          // 0x0099A300, the destructor of the root base: no class between has one of its own
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@End@4")
extern "C" void __fastcall Free(void* p) { Word(p == g_object ? "delete; " : "delete? "); }                               // 0x00BEB550, the class's own operator delete
#pragma comment(linker, "/alternatename:??3CEngineSubPrimitiveBase@@SIXPAX@Z=@Free@4")
void __cdecl operator delete(void*) { Word("global delete? "); }
extern "C" void* __fastcall Destroy(void* object, int, unsigned flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCEngineSubPrimitive2DSprite@@UAEPAXI@Z")

int main()
{
    CHECK(Destroy(g_object, 0, 0) == g_object && strcmp(g_words, "root; ") == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_object, 0, 1) == g_object && strcmp(g_words, "root; delete; ") == 0);
    g_words[0] = 0;
    CHECK(Destroy(g_object, 0, 6) == g_object && strcmp(g_words, "root; ") == 0);
    puts("VDD_OK");
    return 0;
}
