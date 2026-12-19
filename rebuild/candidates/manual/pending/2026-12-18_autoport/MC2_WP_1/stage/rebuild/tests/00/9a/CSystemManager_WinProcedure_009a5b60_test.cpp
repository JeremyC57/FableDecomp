// Behaviour test for CSystemManager::WinProcedure (0x009A5B60): a model of the dispatch with the manager, display, sound,
// input and inkey callees stubbed. Checks: the IME hook's result is returned when it handles the message; WM_CREATE stores the
// create parameter as the procedure's manager and falls to DefWindowProc; WM_DESTROY clears WindowValid and sets WindowsQuit;
// WM_SIZE minimise saves the display gamma and sets 1.0, restore / maximise put the saved gamma back; WM_KILLFOCUS saves the
// gain and music offset (0 when there is none) and mutes, WM_SETFOCUS restores them once; WM_CHAR feeds the inkey buffer only
// while active, pressed = bit 31 of lParam clear; Alt / F10 system keys are eaten; screen save, monitor power and the two
// suspend broadcasts deactivate; mouse buttons set and clear their flags (X buttons return 1); the wheel adds HIWORD as signed.
#include <cstdio>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
struct Display { float Gamma; int swaps; float lastSet; };
struct Sound { float gain; bool musicOn; bool hasOffset; float offset; };
struct Input { int clears; };
struct Mgr {
    bool WindowsQuit, ApplicationActive, HasFocus, EverBeenActive, Restore, WindowValid, ForceMusicPlay;
    bool mb[5]; long MouseZMove; float ForceMusicPlayOffset;
    Display* display; Sound* sound; Input* input;
    bool (*ime)(unsigned, long&);
};
static Mgr* s_mgr; static float GSavedGamma = 1.0f; static float gInactive; static bool gSuspended;
static int g_def; static int g_chars; static unsigned g_lastChar; static bool g_lastPressed; static bool g_isActive;
static long Def() { ++g_def; return 77; }
static void ActivateWindow(Mgr* m, bool a) { m->ApplicationActive = a; m->EverBeenActive = true; }
static void SetAsActive(Mgr* m, bool a) { if (a && !m->ApplicationActive && m->EverBeenActive) m->Restore = true; m->ApplicationActive = a; m->EverBeenActive = true; }
static void SetGamma(Display* d, float g) { d->Gamma = g; d->lastSet = g; }
static long WinProc(unsigned msg, unsigned w, long l)
{
    if (s_mgr && s_mgr->ime) { long r = 0; if (s_mgr->ime(msg, r)) return r; }
    switch (msg) {
    case 0x112: if (w == 0xF140 || w == 0xF170) { s_mgr->ApplicationActive = false; s_mgr->EverBeenActive = true; return 0; } break;
    case 0x218: if (w == 0 || w == 4) { s_mgr->ApplicationActive = false; s_mgr->EverBeenActive = true; return 0; } break;
    case 0x001: s_mgr = (Mgr*)l; break;
    case 0x002: s_mgr->WindowValid = false; s_mgr->WindowsQuit = true; return 0;
    case 0x006: ActivateWindow(s_mgr, (unsigned short)w != 0); return 0;
    case 0x005:
        if (w == 0 || w == 2) { if (s_mgr->display) SetGamma(s_mgr->display, GSavedGamma); return 0; }
        if (w == 1) { ActivateWindow(s_mgr, false); if (s_mgr->display) { GSavedGamma = s_mgr->display->Gamma; SetGamma(s_mgr->display, 1.0f); } return 0; }
        break;
    case 0x007:
        s_mgr->HasFocus = true; if (s_mgr->input) s_mgr->input->clears++;
        if (s_mgr->sound && gSuspended) { s_mgr->sound->gain = gInactive; s_mgr->sound->musicOn = true; s_mgr->ForceMusicPlay = true; gSuspended = false; }
        return 0;
    case 0x008:
        s_mgr->HasFocus = false;
        if (s_mgr->sound && !gSuspended) {
            gInactive = s_mgr->sound->gain; s_mgr->sound->gain = 0;
            if (s_mgr->sound->hasOffset) s_mgr->ForceMusicPlayOffset = s_mgr->sound->offset; else s_mgr->ForceMusicPlayOffset = 0;
            s_mgr->sound->musicOn = false; gSuspended = true;
        }
        if (s_mgr->input) s_mgr->input->clears++;
        return 0;
    case 0x00F: if (s_mgr->display) s_mgr->display->swaps++; break;
    case 0x102: if (g_isActive) { ++g_chars; g_lastChar = (unsigned short)w; g_lastPressed = (l & 0x80000000) == 0; return 0; } break;
    case 0x01C: SetAsActive(s_mgr, w != 0); return 0;
    case 0x104: case 0x105: if (w == 0x12 || w == 0x79) return 0; break;
    case 0x201: s_mgr->mb[0] = true; return 0;
    case 0x202: s_mgr->mb[0] = false; return 0;
    case 0x207: s_mgr->mb[1] = true; return 0;
    case 0x208: s_mgr->mb[1] = false; return 0;
    case 0x204: s_mgr->mb[2] = true; return 0;
    case 0x205: s_mgr->mb[2] = false; return 0;
    case 0x20C: if ((unsigned short)(w >> 16) == 1) { s_mgr->mb[3] = false; return 1; } if ((unsigned short)(w >> 16) == 2) s_mgr->mb[4] = false; return 1;
    case 0x20B: if ((unsigned short)(w >> 16) == 1) { s_mgr->mb[3] = true; return 1; } if ((unsigned short)(w >> 16) == 2) s_mgr->mb[4] = true; return 1;
    case 0x20A: s_mgr->MouseZMove += (short)(w >> 16); return 0;
    }
    return Def();
}
static bool ImeEat(unsigned msg, long& r) { if (msg == 0x10) { r = 5; return true; } return false; }
int main()
{
    Display d = { 2.0f, 0, 0 }; Sound s = { 0.75f, true, false, 0 }; Input in = { 0 };
    Mgr m = {}; m.display = &d; m.sound = &s; m.input = &in; m.WindowValid = true;
    CHECK(WinProc(0x001, 0, (long)&m) == 77 && s_mgr == &m && g_def == 1);
    m.ime = ImeEat; CHECK(WinProc(0x10, 0, 0) == 5 && g_def == 1); CHECK(WinProc(0x11, 0, 0) == 77 && g_def == 2); m.ime = 0;
    CHECK(WinProc(0x005, 1, 0) == 0 && GSavedGamma == 2.0f && d.Gamma == 1.0f && !m.ApplicationActive);
    CHECK(WinProc(0x005, 2, 0) == 0 && d.Gamma == 2.0f);
    CHECK(WinProc(0x005, 3, 0) == 77);
    CHECK(WinProc(0x008, 0, 0) == 0 && gSuspended && s.gain == 0 && !s.musicOn && m.ForceMusicPlayOffset == 0 && in.clears == 1);
    CHECK(WinProc(0x008, 0, 0) == 0 && gInactive == 0.75f);
    CHECK(WinProc(0x007, 0, 0) == 0 && !gSuspended && s.gain == 0.75f && s.musicOn && m.ForceMusicPlay && in.clears == 3);
    g_isActive = false; CHECK(WinProc(0x102, 'a', 0) == 77 && g_chars == 0);
    g_isActive = true; CHECK(WinProc(0x102, 'b', (long)0x80000000) == 0 && g_lastChar == 'b' && !g_lastPressed);
    CHECK(WinProc(0x102, 'c', 1) == 0 && g_lastPressed && g_chars == 2);
    CHECK(WinProc(0x104, 0x12, 0) == 0 && WinProc(0x105, 0x79, 0) == 0 && WinProc(0x104, 0x41, 0) == 77);
    m.ApplicationActive = true; CHECK(WinProc(0x112, 0xF170, 0) == 0 && !m.ApplicationActive);
    m.ApplicationActive = true; CHECK(WinProc(0x112, 0xF060, 0) == 77 && m.ApplicationActive);
    CHECK(WinProc(0x218, 4, 0) == 0 && !m.ApplicationActive); CHECK(WinProc(0x218, 7, 0) == 77);
    CHECK(WinProc(0x01C, 1, 0) == 0 && m.ApplicationActive && m.Restore);
    CHECK(WinProc(0x201, 0, 0) == 0 && m.mb[0]); CHECK(WinProc(0x202, 0, 0) == 0 && !m.mb[0]);
    CHECK(WinProc(0x204, 0, 0) == 0 && m.mb[2]); CHECK(WinProc(0x207, 0, 0) == 0 && m.mb[1]);
    CHECK(WinProc(0x20B, 2u << 16, 0) == 1 && m.mb[4] && !m.mb[3]); CHECK(WinProc(0x20C, 2u << 16, 0) == 1 && !m.mb[4]);
    CHECK(WinProc(0x20B, 1u << 16, 0) == 1 && m.mb[3]);
    CHECK(WinProc(0x20A, 0xFF88u << 16, 0) == 0 && m.MouseZMove == -120);
    CHECK(WinProc(0x00F, 0, 0) == 77 && d.swaps == 1);
    CHECK(WinProc(0x006, 0x10000, 0) == 0 && !m.ApplicationActive);
    CHECK(WinProc(0x002, 0, 0) == 0 && m.WindowsQuit && !m.WindowValid);
    if (g_fail == 0) std::printf("009a5b60_TEST PASS\n");
    return g_fail != 0;
}
