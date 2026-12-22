// Behaviour test for CWorld::StartAutoSaveProgress (0x0049E7C0): keeps the installed display in GOldAutoSaveProgressDisplay, installs a new CProgressDisplay, sets the shown flag and starts it with
// (true, true, true, false, false, false); a second call while the display is up does nothing. References are counted: each display ends with exactly one.
#include <stdio.h>
#include "../src/compiled/00/49/global_AutoSaveStartProgress_0049e7c0.cpp"

// The parts of CProgressDisplay and its strings that the row's callees supply in the game.
static int g_displaysAlive = 0;
CCharString::CCharString() { }
CCharString::~CCharString() { }
CWideString::CWideString() { }
CWideString::~CWideString() { }
void CTexture::Uninitialise() { }
CProgressDisplay::CProgressDisplay() { ++g_displaysAlive; }
CProgressDisplay::~CProgressDisplay() { --g_displaysAlive; }
void CProgressDisplay::StartProgress(bool, bool, bool, bool, bool, bool) { }
void CProgressDisplay::StopProgress(bool, bool) { }
void CProgressDisplay::DisplayProgress(const CCharString&, float, bool, bool) { }
void CProgressDisplay::InitialiseTextures(bool, bool) { }
void CProgressDisplay::SetToDisplayText(bool) { }
bool CProgressDisplay::IsActive() const { return true; }
static void FABLE_FASTCALL DeleteDisplay(void* data) { delete static_cast<CAProgressDisplay*>(data); }
template <> CCountedPointer<CAProgressDisplay>::CCountedPointer(CAProgressDisplay* data) : Data(data), Info(data ? new CCPPointerInfo(1, DeleteDisplay, data) : 0) { }

bool g_bAutoSaveProgressShown = false;
CCountedPointer<CAProgressDisplay> GOldAutoSaveProgressDisplay;
static CCountedPointer<CAProgressDisplay> g_installed;
static int g_starts = 0, g_sets = 0;
static bool g_argumentsRight = true, g_shownAtStart = false;
CCountedPointer<CAProgressDisplay> __fastcall NProgressDisplay::GetProgressDisplay() { return g_installed; }
void __fastcall NProgressDisplay::SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display) { ++g_sets; g_installed = display; }
void __fastcall NProgressDisplay::StartProgress(bool a, bool b, bool c, bool d, bool e, bool f)
{
    ++g_starts; g_shownAtStart = g_bAutoSaveProgressShown;
    if (!(a && b && c && !d && !e && !f)) g_argumentsRight = false;
}
struct CWorldAccess : public CWorld { static void Start(CWorld* world) { (world->*&CWorldAccess::StartAutoSaveProgress)(); } };

int main()
{
    CWorld* world = 0;                                                   // the function never reads this
    g_installed = CCountedPointer<CAProgressDisplay>(new CProgressDisplay);
    CAProgressDisplay* old = g_installed.Data;
    if (g_displaysAlive != 1 || g_installed.Info->RefCount != 1) return 1;

    CWorldAccess::Start(world);
    if (!g_bAutoSaveProgressShown || g_starts != 1 || g_sets != 1 || !g_argumentsRight || !g_shownAtStart) return 2;
    if (GOldAutoSaveProgressDisplay.Data != old || GOldAutoSaveProgressDisplay.Info->RefCount != 1) return 3;
    if (g_installed.Data == old || g_installed.Data == 0 || g_installed.Info->RefCount != 1 || g_displaysAlive != 2) return 4;

    CAProgressDisplay* installed = g_installed.Data;
    CWorldAccess::Start(world);                                          // already up
    if (g_starts != 1 || g_sets != 1 || g_installed.Data != installed || GOldAutoSaveProgressDisplay.Data != old || g_displaysAlive != 2) return 5;
    puts("0049e7c0_TEST PASS");
    return 0;
}
