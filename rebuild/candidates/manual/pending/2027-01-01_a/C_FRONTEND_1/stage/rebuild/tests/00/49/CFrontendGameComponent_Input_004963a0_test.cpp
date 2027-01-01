// Behaviour test of 0x004963A0, run on the object of the unit 0x004963A0: 200000 random screens and events, compared with a second statement of the rules: every byte of the component and every call in its order
#define ROW "004963a0"
#define PASS "004963a0_TEST PASS"
#include "../tests/00/49/CFrontendGameComponentInputFixture.h"

// One list screen: where its names are, the letters of its calls, and how the highlight wraps.
struct SScreen { int names, offset; const char* choose; const char* more; long lowest, highest, back; };
static const SScreen g_screens[3] = { { WORLDS, WORLDS_OFFSET, "world", "moreworlds", 0, 9, 9 }, { SAVES, SAVES_OFFSET, "save", "moresaves", 0, 9, 9 }, { PROFILES, PROFILES_OFFSET, "profile", "moreprofiles", 1, 12, 11 } };
static bool Quit() { Log("quit", 0); return true; }
// Returns true when the event is used up; then no further event is looked at.
static bool Start(char* c, const SEvent& e)
{
    long& h = At(c, HIGHLIGHT);
    if (e.type == 0x11) {
        int step = e.y > 0.5f ? 1 : e.y < -0.5f ? -1 : 0; if (!step) return false;
        Log("move", step > 0 ? 2 : 1); if (!g_mayMove) return false;
        h += step; if (h == 4 || h == 5) h = step > 0 ? 6 : 3;      // entries 4 and 5 are skipped
        if (h < 1) h = 7; else if (h > 7) h = 1;
        return false;
    }
    long entry = 0; bool button = e.type == 0x15 && (e.button == 1 || e.button == 2 || e.button == 4 || e.button == 5);
    if (button) entry = h;
    else if (e.type == 3) { static const long keys[5][3] = { { 1, 2, 0x4f }, { 2, 3, 0x50 }, { 3, 4, 0x51 }, { 6, 7, 0x4d }, { 7, 8, 0x47 } }; for (int i = 0; i < 5; ++i) if (e.key == keys[i][1] || e.key == keys[i][2]) entry = keys[i][0]; }
    if (entry >= 1 && entry <= 3) { c[CREATE_GAME] = 1; if (button) At(c, JOYSTICK) = e.device; }
    if (entry == 2 || entry == 3) { RefSetMode(c, entry + 8); return true; }
    if (entry == 7) c[CREATE_RELEASE] = 1;
    return entry == 1 || entry == 6 || entry == 7 ? Quit() : false;
}
static bool ListScreen(char* c, const SEvent& e, int which)
{
    const SScreen& s = g_screens[which]; long& h = At(c, HIGHLIGHT); long fits = Fits(c, s.names, s.offset); long number = -1;
    if (e.type == 0x11) {
        int step = e.y > 0.5f ? 1 : e.y < -0.5f ? -1 : 0; if (!step) return false;
        Log("move", step > 0 ? 2 : 1); if (!g_mayMove) return false;
        h += step;
        if (step > 0) h = h > s.highest ? s.lowest : h > fits ? s.back : h;
        else { if (h < s.lowest) h = s.highest; if (h < s.highest && h > fits) h = fits; }
        return false;
    }
    bool more = false, back = false;
    if (e.type == 0x15 && (e.button == 1 || e.button == 2 || e.button == 4 || e.button == 5)) { if (h >= 1 && h <= fits) number = h; else if (h == 0) more = true; else if (h == 9) back = true; }
    if (e.type == 3) {
        long n = g_KeyToNumber[e.key]; if (n >= 1 && n <= 8) number = n; else if (e.key == 0xb || e.key == 0x52) more = true; else if (e.key == 0xa || e.key == 0x49) back = true;
        else if (which == 2 && e.key == 0x1e) number = 12; else if (which == 2 && e.key == 0x30) number = 13;
    }
    if (number >= 0) Log(s.choose, number);
    if (more) Log(s.more, 0);
    if (back) { c[CREATE_EDITOR] = c[CREATE_GAME] = 0; Quit(); }
    return number >= 0 || more || back;
}
static void Reference(char* c)
{
    Log("update", 0); Log("start", 0); int n = 0; bool used = false;
    if (g_eventCount) for (;;) {
        if (used) break;
        const SEvent& e = g_events[n++]; long mode = At(c, MODE); if (mode == 1) used = Start(c, e); else if (mode >= 10 && mode <= 12) used = ListScreen(c, e, mode - 10);
        Log("next", 0); if (n >= g_eventCount) break;
    }
    Log("end", 0);
}
static void Test()
{
    static const long keys[] = { 2, 3, 4, 7, 8, 0x47, 0x4d, 0x4f, 0x50, 0x51, 0xa, 0xb, 0x49, 0x52, 0x1e, 0x30, 5, 0x60 }; static const long types[] = { 0x11, 0x15, 3, 0x11, 0x15, 3, 0x12, 0x13 };
    static const float ways[] = { 0.5f, -0.5f, 0.51f, -0.51f, 1.0f, -1.0f, 0.0f }; static const long modes[] = { 1, 10, 11, 12, 1, 10, 11, 12, 0, 2, 9, 13, -1 };
    for (int run = 0; run < 200000 && g_bad < 9; ++run) {
        Clear(); At(g_c, MODE) = modes[Random(13)]; At(g_c, HIGHLIGHT) = Random(15) - 1; g_mayMove = Random(4) != 0; g_c[CREATE_GAME] = run & 1; g_c[CREATE_RELEASE] = 0; g_c[CREATE_EDITOR] = 1;
        for (int k = 0; k < 256; ++k) g_KeyToNumber[k] = Random(3) ? -1 : Random(10); g_eventCount = Random(5);
        for (int i = 0; i < g_eventCount; ++i) { SEvent& e = g_events[i]; memset(&e, 0x33, sizeof e); e.type = types[Random(8)]; e.key = keys[Random(18)]; e.button = Random(7); e.device = Random(4); e.x = ways[Random(7)]; e.y = ways[Random(7)]; }
        memcpy(g_want, g_c, SIZE); Reference(g_want); strcpy(g_wantLog, g_log); g_log[0] = 0; RunInput(g_c); Compare();
    }
}
