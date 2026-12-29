// Behaviour test of 0x006B1960, run on the object of the row: the members start empty; with a sound manager the map of the atmosphere is set up with the two values of MAIN_SOUND_SETUP, then palette and reverb; the definition is let go
#define ROW "006b1960"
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
static void __cdecl None() { printf("%s: an entry of the table that is not expected\n", ROW); fflush(stdout); exit(1); }
static long g_ret[0x100];                                                                        // the answer of an entry
template <int S> static long __fastcall V0(void* self, int) { Did('v', (long)self, S); return g_ret[S]; }
template <int S> static long __fastcall V1(void* self, int, long a) { Did('v', (long)self, S, a); return g_ret[S]; }
template <int S> static long __fastcall V2(void* self, int, long a, long b) { Did('v', (long)self, S, a, b); return g_ret[S]; }
template <int S> static long __fastcall V4(void* self, int, long a, long b, long c, long d) { Did('v', (long)self, S, a, b); Did('+', c, d); return g_ret[S]; }
template <int S> static long __fastcall V5(void* self, int, long a, long b, long c, long d, long e) { Did('v', (long)self, S, a, b); Did('+', c, d, e); return g_ret[S]; }
typedef long (__fastcall* P0)(void*, int); typedef long (__fastcall* P1)(void*, int, long); typedef long (__fastcall* P2)(void*, int, long, long); typedef long (__fastcall* P4)(void*, int, long, long, long, long); typedef long (__fastcall* P5)(void*, int, long, long, long, long, long);
#define SLOT(table, n, kind) { P##kind entry = V##kind<n>; table[n] = (void*)entry; }
static void Clear(void** table, int count) { for (int i = 0; i < count; ++i) table[i] = (void*)None; }
static long* g_def; static long g_name;
class CAtmosProcess;
class CBaseIntelligentPointer;
class C2DCoordI;
class CCharString;
class CDefinitionManager;
class CSoundDef;
template <class> class CDefPointer;
class CGameDefinitionManager;
class CASoundManager;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseIntelligentPointer();  public:  friend int __cdecl ::main(); };
class CAtmosProcess { public: class CMyAtmosMap; public: CAtmosProcess(); private: void ApplyReverbSettings(); public: void RegisterAtmosPalette();  friend int __cdecl ::main(); };
class CAtmosProcess::CMyAtmosMap { public: virtual float GetBlockHeight(C2DCoordI const & a0); public: virtual long GetBlockValue(C2DCoordI const & a0);  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  friend int __cdecl ::main(); };
class CDefinitionManager { public: template <class A0> bool GetDef(CCharString const & a0, CDefPointer<CSoundDef const> * a1) const;  friend int __cdecl ::main(); };
class CGameDefinitionManager { public: static CGameDefinitionManager & __fastcall Get();  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', (long)this); }
CBaseIntelligentPointer::CBaseIntelligentPointer() { *(long*)this = 0x66; W(this, 4) = 0x77; Did('c', (long)this); }
void __cdecl operator delete(void * a0) { }
float CAtmosProcess::CMyAtmosMap::GetBlockHeight(C2DCoordI const & a0) { return (float)0; }
long CAtmosProcess::CMyAtmosMap::GetBlockValue(C2DCoordI const & a0) { Did('b', (long)this, (long)&a0); return 0x44; }
void CAtmosProcess::ApplyReverbSettings() { Did('R', (long)this); }
void CAtmosProcess::RegisterAtmosPalette() { Did('P', (long)this); }
CCharString::~CCharString() { Did('~', (long)this); }
template<> bool CDefinitionManager::GetDef<CSoundDef>(CCharString const & a0, CDefPointer<CSoundDef const> * a1) const { Did('D', (long)this, (long)&a0); *(long**)a1 = g_def; return true; }
CGameDefinitionManager & __fastcall CGameDefinitionManager::Get() { Did('M'); return *(CGameDefinitionManager*)0x99; }
CCharString::CCharString(char const * a0, long a1) { CHECK(!strcmp(a0, "MAIN_SOUND_SETUP")); g_name = (long)this; Did('T', (long)this, a1); }
CASoundManager * PSoundManager;
int main()
{
    static void* table[0x30]; void* gone[2] = { (void*)None, 0 }; Clear(table, 0x30); SLOT(table, 36, 4); SLOT(gone, 1, 0); long sound[2] = { (long)table, 0 }; static long def[0x20]; def[0] = (long)gone; def[0x1e] = 0x111; def[0x1f] = 0x222; g_def = def; int k, i;
    for (k = 0; k < 3; ++k) {
        unsigned char raw[0x28]; memset(raw, 0x55, sizeof raw); PSoundManager = k ? (CASoundManager*)sound : 0; def[1] = k; void* got = new (raw) CAtmosProcess; CHECK(got == raw); WAS 'c', (long)raw + 0xa);
        if (k) { WAS 'T', g_name, -1); WAS 'M'); WAS 'D', 0x99, g_name); WAS '~', g_name); WAS 'v', (long)sound, 36, (long)raw + 4, 0x111); WAS '+', 0x222, 0x8010); WAS 'P', (long)raw); WAS 'R', (long)raw); if (k == 1) WAS 'v', (long)def, 1, 0, 0); } END; CHECK(def[1] == (k ? k - 1 : 0));
        CHECK(W(raw, 0) == 0 && raw[8] == 0 && raw[9] == 0 && W(raw, 0x14) == -1 && W(raw, 0x18) == 0 && W(raw, 0x1c) == 0 && W(raw, 0xe) == 0x77 && W(raw, 0xa) != 0x66); for (i = 0x12; i < 0x14; ++i) CHECK(raw[i] == 0x55); for (i = 0x20; i < 0x28; ++i) CHECK(raw[i] == 0x55);
        P1* map = *(P1**)(raw + 4); CHECK(map[0](raw + 4, 0, 0x33) == 0x44); WAS 'b', (long)raw + 4, 0x33); END; long pointer[2] = { 0, 0 }; (*(void (__fastcall**)(void*, int, unsigned))W(raw, 0xa))(pointer, 0, 0); WAS 'x', (long)pointer); END;
    }
    if (g_bad) { printf("006b1960 FAIL\n"); return 1; }
    printf("006b1960_TEST PASS\n");
    return 0;
}
