// Behaviour test for 0x00C30A90: the deleting destructor of CLoadMessage
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once on the part at +4; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCLoadMessage@@QAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { Say("text", p); }
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@Destroy@4")
void __cdecl operator delete(void* p) { Say("delete", p); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCTypedListBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindByKey@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UAEPAUCLoadMessage@@ABK@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferAllFrom@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCLoadMessage@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetCount@?$PKCTRList@UCLoadMessage@@@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?Reserve@?$PKCTRList@UCLoadMessage@@@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetItemByIndex@?$PKCTRList@UCLoadMessage@@@@UAEPAUCLoadMessage@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetLast@?$PKCTRList@UCLoadMessage@@@@UAEPAUCLoadMessage@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFirst@?$PKCTRList@UCLoadMessage@@@@UAEPAUCLoadMessage@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ForEach@?$PKCTRList@UCLoadMessage@@@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?Add@?$PKCTRList@UCLoadMessage@@@@UAEXPAUCLoadMessage@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Remove@?$PKCTRList@UCLoadMessage@@@@UAEXPAUCLoadMessage@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Find@?$PKCTRList@UCLoadMessage@@@@UAEPAUCLoadMessage@@PBU2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MorphToTree@?$PKCTRList@UCLoadMessage@@@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MorphToArray@?$PKCTRList@UCLoadMessage@@@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCLoadMessageList@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsKeyLess@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsKeyEqual@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsLess@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsEqual@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:??1PKCTRRedblackTree@@UAE@XZ=_Unused")
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "text@4 delete@0 " : "text@4 "); }
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(!g_object[i]);
    g_on = false;
    printf(g_fails ? "00c30a90_TEST FAIL\n" : "CLandscapeBackgroundPatch_00c30a90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
