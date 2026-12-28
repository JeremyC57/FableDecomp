#include <cstdio>
// Behaviour test for NTCScriptedControl::CActionTalkBase::GetText (0x00713290), linked with the row's object: the text of message number
// CurrentMessageIndex is copied once, straight into the caller's result, for several indices; nothing else of the file runs and neither the action nor the messages change.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static const void* g_from = 0;
static const void* g_to = 0;
static int g_copies = 0, g_other = 0;

class CWideString {
public:
    void* PStringData;
    CWideString();
    CWideString(const CWideString& other);
    ~CWideString();
    const CWideString& operator=(const CWideString& other);
    long GetLength() const;
    const wchar_t* GetAsCharArray() const;
    void SetAsSubString(const wchar_t* text, long length);
};
CWideString::CWideString() : PStringData(0) { ++g_other; }
CWideString::CWideString(const CWideString& other) : PStringData(other.PStringData) { g_from = &other; g_to = this; ++g_copies; }
CWideString::~CWideString() { }
const CWideString& CWideString::operator=(const CWideString&) { ++g_other; return *this; }
long CWideString::GetLength() const { ++g_other; return 0; }
const wchar_t* CWideString::GetAsCharArray() const { ++g_other; return 0; }
void CWideString::SetAsSubString(const wchar_t*, long) { ++g_other; }

class CTCEmoteIcon {
public:
    enum EEmotePriority { EMOTE_PRIORITY_DEBUG_LOW = 7 };
    void SetEmoteText(EEmotePriority priority, const CWideString& text, float seconds, float fade);
};
void CTCEmoteIcon::SetEmoteText(EEmotePriority, const CWideString&, float, float) { ++g_other; }
class CMainGameComponent { protected: static long ConstantFPS; };
long CMainGameComponent::ConstantFPS = 30;

namespace NTCScriptedControl {
class CActionTalkBase {
public:
    virtual void Update();
    CWideString Read() const { return GetText(); }
protected:
    CWideString GetText() const;                    // 0x00713290, from the row's object
};
void CActionTalkBase::Update() { ++g_other; }
}

int main()
{
    static unsigned char messages[4][0x44];
    static unsigned long action[0x24];
    for (int m = 0; m < 4; ++m) memset(messages[m], 0x10 + m, sizeof messages[m]);
    for (long index = 0; index < 4; ++index) {
        memset(action, 0x5a, sizeof action);
        action[0x30 / 4] = (unsigned long)messages; action[0x3c / 4] = index;
        unsigned long before[0x24]; memcpy(before, action, sizeof action);
        g_from = g_to = 0; g_copies = g_other = 0;
        CWideString text = ((const NTCScriptedControl::CActionTalkBase*)action)->Read();
        if (g_copies != 1 || g_other != 0) { printf("BAD_CALLS\n"); return 1; }
        if (g_from != messages[index] + 0x0c || g_to != &text) { printf("BAD_THIS\n"); return 1; }
        if (text.PStringData != *(void**)(messages[index] + 0x0c)) { printf("BAD_TEXT\n"); return 1; }
        if (memcmp(before, action, sizeof action) != 0) { printf("BAD_WRITE\n"); return 1; }
    }
    printf("CCategory_00713290_TEST PASS\n");
    return 0;
}

// The other functions of the unit, the two DisplayText and Update: none runs here. Their callees and data end the test.
extern "C" { long UnusedPlayerGui[2] = { 0, 0 }; }
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_UnusedPlayerGui")
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ?\?8?$CBasicString@D@@QBE_NPBD@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@1111KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@1111KM_N2@Z=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ?\?0CWideString@@QAE@PBG@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CWideString@@QAE@PBG@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ?Clear@CSubtitleRenderer@@QAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?ToWideString@CCharString@@QBE?AVCWideString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=_UnusedActionBoundary7")
