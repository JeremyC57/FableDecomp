// Behaviour test for 0x00440650: the destructor of the base of std::list<CScreenMessage>
// It links the row's own object. Expected from the code of Fable.exe: clear, then the header node is freed if there is one.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??1?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAE@XZ")
extern "C" void __fastcall Clear(void* list) { Say("clear", list); }
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAEXXZ=@Clear@4")
static char g_freed[0x400];                                                                // a freed block as it was at that moment, at its place in the object
extern "C" void __cdecl free(void* p) { if (!g_on) return; Say("free", p); memcpy(g_freed + ((char*)p - g_object), p, 0x10); memset(p, 0xDD, 0x10); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScriptScreenText@NPlayerGui@@V?$allocator@VCScriptScreenText@NPlayerGui@@@std@@@std@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCEnginePrimitiveHandle@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCPlayerGui@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSubtitleRenderer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_Unused")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    At<void*>(g_object, 0) = g_object + 0x40; Function(g_object); EXPECT("clear@0 free@40 ");
    At<void*>(g_object, 0) = 0; Function(g_object); EXPECT("clear@0 ");
    g_on = false;
    printf(g_fails ? "00440650_TEST FAIL\n" : "00440650_TEST PASS\n");
    return g_fails ? 1 : 0;
}
