// Behaviour test for 0x00C309E0: CLoadMessage::~CLoadMessage()
// It links the row's own object. Expected from the code of Fable.exe: the text at +4 is destroyed, nothing else is touched.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??1CLoadMessage@@QAE@XZ")
extern "C" void __fastcall DestroyText(void* p) { Say("text", p); }
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@DestroyText@4")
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
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); Function(g_object); EXPECT("text@4 ");
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == (char)0xAB);
    g_on = false;
    printf(g_fails ? "00c309e0_TEST FAIL\n" : "00c309e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
