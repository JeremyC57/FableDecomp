// Behaviour test for 0x007CBC20: the destructor of the base of std::list<pair<CIntelligentPointer<CThingObject>, bool> >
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
#pragma comment(linker, "/alternatename:@Function@4=??1?$_List_base@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@@2@@std@@QAE@XZ")
extern "C" void __fastcall Clear(void* list) { Say("clear", list); }
#pragma comment(linker, "/alternatename:?clear@?$_List_base@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@@2@@std@@QAEXXZ=@Clear@4")
static char g_freed[0x400];                                                                // a freed block as it was at that moment, at its place in the object
extern "C" void __cdecl free(void* p) { if (!g_on) return; Say("free", p); memcpy(g_freed + ((char*)p - g_object), p, 0x10); memset(p, 0xDD, 0x10); }
int main()
{
    g_on = true;
    At<void*>(g_object, 0) = g_object + 0x40; Function(g_object); EXPECT("clear@0 free@40 ");
    At<void*>(g_object, 0) = 0; Function(g_object); EXPECT("clear@0 ");
    g_on = false;
    printf(g_fails ? "007cbc20_TEST FAIL\n" : "007cbc20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
