// Behaviour test of 0x00747660, run on the object of the row: with an active lamp the factor of the day, of the night or their middle; times the skill; times the clothes; each only with its component
#define ROW "00747660"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static long* g_world; static long g_w[0x20]; static bool g_day, g_night;
class CTCStealth;
class CTCHeroExperience;
class CGameTimeManager;
class CTCBase;
class CWorld;
class CTCBase { protected: CWorld const & PeekWorld() const;  friend int __cdecl ::main(); };
class CTCStealth : public CTCBase { public: float GetVisibilityMultiplier() const;  friend int __cdecl ::main(); };
class CTCHeroExperience { public: float GetVisibilityMultiplier() const;  friend int __cdecl ::main(); };
class CGameTimeManager { public: bool IsNightTime() const; public: bool IsDay() const;  friend int __cdecl ::main(); };
float CTCHeroExperience::GetVisibilityMultiplier() const { Did('s', (long)this); return 2.0f; }
bool CGameTimeManager::IsNightTime() const { Did('n', (long)this); return g_night; }
bool CGameTimeManager::IsDay() const { Did('d', (long)this); return g_day; }
CWorld const & CTCBase::PeekWorld() const { Did('w', (long)this); return *(const CWorld*)g_world; }
int main()
{
    g_read = g_did = 0;
    static long hero[0x80], def[0x20], stealth[8], stats[0x40]; long pairs[4][2] = { { 4, (long)stats }, { 0x27, 0 }, { 0x68, 0x6800 }, { 0, 0 } }, light[8]; int k; g_world = g_w; g_w[7] = 0x7700; pairs[1][1] = (long)light; F(def, 0x38) = 0.75f; F(def, 0x3c) = 0.25f; F(def, 0x34) = F(def, 0x40) = 9; F(stats, 0xac) = 3.0f; F(stats, 0xa8) = F(stats, 0xb0) = 11; stealth[1] = (long)hero; stealth[7] = (long)def;
    for (k = 0; k < 64; ++k) {
        bool lamp = (k & 1) != 0, on = (k & 2) != 0, skill = (k & 4) != 0, clothes = (k & 8) != 0; g_day = (k & 16) != 0; g_night = (k & 32) != 0; memset(hero, 0, sizeof hero); hero[0x11] = (long)pairs; hero[0x12] = (long)(pairs + 3); hero[8] = clothes ? 1 << 4 : ~(1 << 4); hero[9] = lamp ? 1 << 7 : ~(1 << 7); hero[11] = skill ? 1 << 8 : ~(1 << 8); memset(light, 0, sizeof light); ((char*)light)[0x1c] = on; ((char*)light)[0x1b] = ((char*)light)[0x1d] = !on;
        float want = lamp && on ? g_day ? 0.75f : g_night ? 0.25f : 0.5f : 1.0f; if (skill) want *= 2.0f; if (clothes) want *= 3.0f; CHECK(((const CTCStealth*)stealth)->GetVisibilityMultiplier() == want);
        if (lamp && on) { WAS 'w', (long)stealth); WAS 'd', 0x7700); if (!g_day) { WAS 'w', (long)stealth); WAS 'n', 0x7700); } } if (skill) WAS 's', 0x6800); END;
    }
    long high[2][2] = { { 0x69, 0x6900 }, { 0, 0x6901 } }; hero[8] = hero[9] = 0; hero[11] = 1 << 8; hero[0x11] = (long)high; hero[0x12] = (long)(high + 1); CHECK(((const CTCStealth*)stealth)->GetVisibilityMultiplier() == 2.0f); WAS 's', 0x6901); END;
    long a[2][2] = { { 0x28, 0 }, { 0, (long)light } }; hero[11] = 0; hero[9] = 1 << 7; hero[0x11] = (long)a; hero[0x12] = (long)(a + 1); ((char*)light)[0x1c] = 1; g_day = true; CHECK(((const CTCStealth*)stealth)->GetVisibilityMultiplier() == 0.75f); g_read = 2; END; long c[2][2] = { { 5, 0 }, { 0, (long)stats } }; hero[9] = 0; hero[8] = 1 << 4; hero[0x11] = (long)c; hero[0x12] = (long)(c + 1); CHECK(((const CTCStealth*)stealth)->GetVisibilityMultiplier() == 3.0f); END;
    if (g_bad) { printf("00747660 FAIL\n"); return 1; }
    printf("00747660_TEST PASS\n");
    return 0;
}
