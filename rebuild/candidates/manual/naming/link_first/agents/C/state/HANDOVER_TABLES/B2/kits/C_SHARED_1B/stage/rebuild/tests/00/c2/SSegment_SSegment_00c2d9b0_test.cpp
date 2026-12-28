// Behaviour test for 0x00C2D9B0: CSegment::~CSegment()
// It links the row's own object. Expected from the code of Fable.exe: the text at +8 is destroyed, nothing else is touched.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??1CSegment@@QAE@XZ")
extern "C" void __fastcall DestroyText(void* p) { Say("text", p); }
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@DestroyText@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCTypedListBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindByKey@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAUCSegment@@ABVCString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TransferAllFrom@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEXPAV?$PKCTRList@UCSegment@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetCount@?$PKCTRList@UCSegment@@@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?Reserve@?$PKCTRList@UCSegment@@@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetItemByIndex@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetLast@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFirst@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ForEach@?$PKCTRList@UCSegment@@@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?Add@?$PKCTRList@UCSegment@@@@UAEXPAUCSegment@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Remove@?$PKCTRList@UCSegment@@@@UAEXPAUCSegment@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Find@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@PBU2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MorphToTree@?$PKCTRList@UCSegment@@@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MorphToArray@?$PKCTRList@UCSegment@@@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCSegmentList@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsKeyLess@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsKeyEqual@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsLess@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsEqual@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z=_Unused")
#pragma comment(linker, "/alternatename:??1PKCTRRedblackTree@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBufferedRangeReader@@QAE@XZ=_Unused")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); Function(g_object); EXPECT("text@8 ");
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == (char)0xAB);
    g_on = false;
    printf(g_fails ? "00c2d9b0_TEST FAIL\n" : "00c2d9b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
