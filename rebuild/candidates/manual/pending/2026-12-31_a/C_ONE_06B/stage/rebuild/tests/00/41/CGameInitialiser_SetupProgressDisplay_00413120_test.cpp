// Behaviour test for CGame::Initialise (0x00413120): if CInitBaseClass::Initialise succeeds, clears the two start-up fields, installs a new CProgressDisplay through a temporary
// counted pointer (the installed pointer keeps the only reference) and returns true; otherwise nothing changes. Runs the row's own source.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/41/CGameInitialiser_SetupProgressDisplay_00413120.cpp"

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

static bool g_initResult = false; static int g_initCalls = 0, g_sets = 0; static CInitBaseClass* g_initThis = 0;
bool CInitBaseClass::Initialise() { ++g_initCalls; g_initThis = this; return g_initResult; }
static CCountedPointer<CAProgressDisplay> g_installed;
void __fastcall NProgressDisplay::SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display) { ++g_sets; g_installed = display; }

static int Fail(int step) { printf("00413120_TEST FAIL %d\n", step); return 1; }

int main()
{
    static double storage[(sizeof(CGame) + 7) / 8];
    CGame& init = *reinterpret_cast<CGame*>(storage);
    unsigned long& component = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(storage) + 8);         // CGame::CurrentGameComponent (private)
    unsigned char& quit = *(reinterpret_cast<unsigned char*>(storage) + 0x20C);                                   // CGame::Quit (private)
    component = 5;
    quit = 1;
    if (init.Initialise() || component != 5 || quit != 1 || g_sets != 0 || g_displaysAlive != 0 || g_initCalls != 1 || g_initThis != &init) return Fail(1);
    g_initResult = true;
    if (!init.Initialise() || component != 0 || quit != 0) return Fail(2);
    if (g_sets != 1 || g_installed.Data == 0 || g_installed.Info->RefCount != 1 || g_installed.Info->Data != g_installed.Data || g_displaysAlive != 1) return Fail(3);
    g_installed.Reset(0);                                                // drop the installed reference: the display goes away
    if (g_displaysAlive != 0 || g_installed.Data != 0) return Fail(4);
    printf("00413120_TEST PASS\n");
    return 0;
}
