// Behaviour test of 0x00439AB0, run on the object of the row: without a swap 1, or the own alpha of the ability or item button; in a swap the scale or the rest; in a context the fade of the living character that has an inventory
#define ROW "00439ab0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void* g_thing;
class CPlayerGui;
class CTCInventory;
class CPlayer;
class CThing;
class CPlayerManager;
class CPlayerGui { public: float GetButtonAlpha(long a0, bool a1, bool a2, bool a3) const;  friend int __cdecl ::main(); };
class CTCInventory { public: float GetContextSensitiveFadeAlpha(long a0) const;  friend int __cdecl ::main(); };
class CPlayer { public: CThing * GetPPlayerCharacterThing() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
float CTCInventory::GetContextSensitiveFadeAlpha(long a0) const { Did('i', (long)this, a0); return 0.625f; }
CThing * CPlayer::GetPPlayerCharacterThing() const { Did('h', (long)this); return (CThing*)g_thing; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('m', (long)this); return *(CPlayer*)0x71; }
int main()
{
    static long gui[0x280 / 4], thing[0xa0 / 4]; static float ability[2] = { 0.25f, 0.5f }, item[2] = { 0.125f, 0.75f }; long entries[4][2] = { { 0x10, 0 }, { 0x11, 0x1234 }, { 0x13, 0x5678 }, { 0, 0x777 } }; const CPlayerGui* p = (const CPlayerGui*)gui; char* flags = (char*)gui;
    W(gui, 8) = 0x70; W(gui, 0x260) = (long)ability; W(gui, 0x26c) = (long)item; F(gui, 0x278) = -0.25f; thing[0x44 / 4] = (long)entries; thing[0x48 / 4] = (long)(entries + 3); thing[0x4c / 4] = (long)entries;   // no capacity that looks like the end
    CHECK(p->GetButtonAlpha(1, false, false, false) == 1.0f && p->GetButtonAlpha(0, false, true, false) == 1.0f); CHECK(p->GetButtonAlpha(1, true, true, false) == 0.5f && p->GetButtonAlpha(1, true, false, true) == 0.75f && p->GetButtonAlpha(0, true, true, true) == 0.25f); END;
    for (int i = 0x27c; i < 0x27e; ++i) { flags[i] = 1; CHECK(p->GetButtonAlpha(1, false, true, true) == 0.25f && p->GetButtonAlpha(1, false, false, true) == 0.75f); CHECK(p->GetButtonAlpha(1, true, true, false) == 0.125f && p->GetButtonAlpha(0, true, false, false) == 0.09375f); flags[i] = 0; } END;
#define FADE(want) CHECK(p->GetButtonAlpha(3, false, false, true) == want); WAS 'm', 0x70); WAS 'h', 0x71)
    FADE(1.0f); END; g_thing = thing; FADE(1.0f); END; thing[0x20 / 4] = 0x20000; FADE(0.625f); WAS 'i', 0x1234, 3); END;
    ((char*)thing)[0x91] = 1; FADE(1.0f); END; ((char*)thing)[0x91] = 2; FADE(0.625f); WAS 'i', 0x1234, 3); END; entries[1][0] = 0x12; FADE(0.625f); WAS 'i', 0x777, 3); END;   // not in the map: the entry at the end
    thing[0x20 / 4] = ~0x20000; FADE(1.0f); END;
    if (g_bad) { printf("00439ab0 FAIL\n"); return 1; }
    printf("00439ab0_TEST PASS\n");
    return 0;
}
