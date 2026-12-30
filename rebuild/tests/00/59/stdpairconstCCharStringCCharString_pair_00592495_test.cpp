// Behaviour test for 0x00592495 std::pair<CCharString, CCharString>::pair(const pair<const char*, const char*>&), linked with the row's object: both texts are taken, the first first, each with the length left open; the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static const char* g_texts[4]; static long g_lengths[4]; static void* g_at[4]; static int g_made = 0;
extern "C" void* __fastcall MakeText(void* self, int, const char* text, long length) { if (g_made < 4) { g_at[g_made] = self; g_texts[g_made] = text; g_lengths[g_made++] = length; } *(const char**)self = text; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void Unused() { puts("FAIL: another function was called"); exit(3); }
class CCharString;
namespace std { template<class P> void __fastcall _Destroy(P, P); }
namespace std { template<> void __fastcall _Destroy<CCharString*>(CCharString* first, CCharString* last) { Unused(); } }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?DeleteMenuComponents@CTCInventory@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OpenInGameMenuPC@CTCInGameMenu@@QAEXPAVCComponent@NUISystem@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Unused")
#pragma comment(linker, "/alternatename:?SetAcceptButton@CRedefinerList@NUISystem@@QAEXPAVCComponent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=_Unused")
#pragma comment(linker, "/alternatename:@Pair@12=??$?0PBDPBD@?$pair@VCCharString@@V1@@std@@QAE@ABU?$pair@PBDPBD@1@@Z")
struct Two { const void* First; const void* Second; };
extern "C" void* __fastcall Pair(Two* self, int, const Two& texts);
int main()
{
    static const char a[] = "SWORD", b[] = "TEXT_SWORD"; Two texts = { a, b }; Two pairs[2] = { { 0, 0 }, { &texts, &texts } };
    void* r = Pair(pairs, 0, texts); if (r != pairs) { puts("FAIL: does not give the object back"); return 1; }
    if (g_made != 2 || g_texts[0] != a || g_texts[1] != b) { puts("FAIL: the texts"); return 1; } if (g_at[0] != &pairs[0].First || g_at[1] != &pairs[0].Second) { puts("FAIL: their places"); return 1; }
    if (g_lengths[0] != -1 || g_lengths[1] != -1) { puts("FAIL: the lengths"); return 1; } if (pairs[0].First != a || pairs[0].Second != b || pairs[1].First != &texts || pairs[1].Second != &texts || texts.First != a || texts.Second != b) { puts("FAIL: something else was written"); return 1; }
    puts("00592495_TEST PASS"); return 0;
}
