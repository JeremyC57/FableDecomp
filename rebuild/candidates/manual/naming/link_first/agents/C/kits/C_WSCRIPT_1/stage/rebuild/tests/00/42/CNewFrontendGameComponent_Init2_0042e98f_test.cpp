// Behaviour test of 0x0042E98F, run on the object of the row: the manager of the front end is told of the game and of the way it was left, graphics, sounds and input are set up, the text bank is opened, the manager gets the banks, the input and the definitions, the screen gets 1024 x 768 in 16 bits
#define ROW "0042e98f"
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
static long g_manager, g_bank, g_name; static void* g_table;
class CNewFrontendGameComponent;
class CGraphicDataBank;
template <class> class CCountedPointer;
class CMeshDataBank;
class CDisplayManager;
class C2DExtentsI;
enum ESurfaceMultisampleType { };
namespace NUISystem { class CFrontEndManager; }
class CInputManager;
class CDefinitionManager;
class CStartupDefinitionManager;
namespace NUISystem { class CManager; }
class CCharString;
namespace NGameText { class CDataBank; }
template<> class CCountedPointer<CGraphicDataBank> { public: void ReleaseData();  public: void* Data; long* Info; friend int __cdecl ::main(); };
template<> class CCountedPointer<CMeshDataBank> { public: void ReleaseData();  public: void* Data; long* Info; friend int __cdecl ::main(); };
class CCharString { public: ~CCharString();  public: long Watched; explicit CCharString(long* where) : Watched(1) { *where = (long)this; } friend int __cdecl ::main(); };
class CNewFrontendGameComponent { private: void Init2(); private: void InitialiseInput(); private: void InitialiseSounds(); private: bool InitialiseGraphics();  friend int __cdecl ::main(); };
class CDisplayManager { public: enum ECreateDeviceSuccess { }; public: CDisplayManager::ECreateDeviceSuccess SetDisplayMode(C2DExtentsI const & a0, unsigned long a1, ESurfaceMultisampleType a2, unsigned long a3);  friend int __cdecl ::main(); };
namespace NUISystem { class CFrontEndManager { public: void BuildComponents(bool a0); public: void Init(CCountedPointer<CGraphicDataBank> a0, CCountedPointer<CMeshDataBank> a1, CInputManager * a2, CDefinitionManager * a3); public: static NUISystem::CFrontEndManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
class CStartupDefinitionManager { public: static CStartupDefinitionManager & __fastcall Get();  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: static void __fastcall Clear();  friend int __cdecl ::main(); }; }
namespace NGameText { class CDataBank { public: CDataBank();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NGameText::CDataBank> { public: void Reset(NGameText::CDataBank * a0);  friend int __cdecl ::main(); };
void CCountedPointer<CGraphicDataBank>::ReleaseData() { }
void CCountedPointer<CMeshDataBank>::ReleaseData() { }
CDisplayManager::ECreateDeviceSuccess CDisplayManager::SetDisplayMode(C2DExtentsI const & a0, unsigned long a1, ESurfaceMultisampleType a2, unsigned long a3) { const long* p = (const long*)&a0; Did('S', (long)this, p[0], p[1], a1); Did('S', a2, a3); return (ECreateDeviceSuccess)0; }
CDisplayManager * GPDisplayManager;
void NUISystem::CFrontEndManager::BuildComponents(bool a0) { Did('B', (long)this, a0); }
void NUISystem::CFrontEndManager::Init(CCountedPointer<CGraphicDataBank> a0, CCountedPointer<CMeshDataBank> a1, CInputManager * a2, CDefinitionManager * a3) { Did('I', (long)this, (long)a2, (long)a3); Did('J', (long)a0.Data, (long)a0.Info, (long)a1.Data, (long)a1.Info); }
CStartupDefinitionManager & __fastcall CStartupDefinitionManager::Get() { Did('D'); return *(CStartupDefinitionManager*)0x990; }
void __fastcall NUISystem::CManager::Clear() { Did('C'); }
CCharString::~CCharString() { if (Watched) Did('~', (long)this); }
namespace NLocalisation { CCharString __fastcall GetTextBankName() { Did('N'); return CCharString(&g_name); } }
void CCountedPointer<NGameText::CDataBank>::Reset(NGameText::CDataBank * a0) { Did('r', (long)this, (long)a0); *(void**)this = a0; }
NGameText::CDataBank::CDataBank() { g_bank = (long)this; *(void**)this = g_table; Did('t', (long)this); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return malloc(a0); }
namespace NParticleEngine { void __fastcall SetGraphicBank(CGraphicDataBank const & a0) { Did('b', (long)&a0); } }
void CNewFrontendGameComponent::InitialiseInput() { Did('i', (long)this); }
void CNewFrontendGameComponent::InitialiseSounds() { Did('s', (long)this); }
bool CNewFrontendGameComponent::InitialiseGraphics() { Did('g', (long)this); return true; }
bool g_bFrontEndFlag_01375448;
NUISystem::CFrontEndManager * __fastcall NUISystem::CFrontEndManager::GetInstance() { Did('M'); return (NUISystem::CFrontEndManager*)g_manager; }
int main()
{
    static long raw[0x60], manager[0x40]; static void* table[4]; Clear(table, 4); SLOT(table, 1, 2); static void* other[2]; int k, i; g_manager = (long)manager; g_table = table; GPDisplayManager = (CDisplayManager*)0x830;
    for (k = 0; k < 4; ++k) {
        long left[3] = { 5, 0, 0 }, right[3] = { 7, 0, 0 }; for (i = 0; i < 0x60; ++i) raw[i] = 0x55555555; for (i = 0; i < 0x40; ++i) manager[i] = 0x55555555; W(raw, 0x40) = 0x400; W(raw, 0x44) = k & 1 ? (long)left : 0; W(raw, 0x48) = 0x480; W(raw, 0x4c) = k & 1 ? (long)right : 0; W(raw, 0x68) = 0x680; W(raw, 0x144) = k & 2 ? 0x55555501 : 0x55555500; g_bFrontEndFlag_01375448 = k == 1 || k == 2;
        ((CNewFrontendGameComponent*)raw)->Init2(); WAS 'M'); WAS 'g', (long)raw); WAS 's', (long)raw); WAS 'i', (long)raw); WAS 'b', 0x400); WAS 'n', 0x214); WAS 't', g_bank); WAS 'r', (long)raw + 0x60, g_bank); WAS 'N'); WAS 'v', g_bank, 1, g_name, 0x100); WAS '~', g_name); WAS 'C'); WAS 'D');
        WAS 'I', (long)manager, 0x680, 0x990); WAS 'J', 0x400, W(raw, 0x44), 0x480, W(raw, 0x4c)); WAS 'B', (long)manager, !(k & 2)); WAS 'S', 0x830, 1024, 768, 16); WAS 'S', 0, 60); END;
        CHECK(left[0] == 5 + (k & 1) && right[0] == 7 + (k & 1)); CHECK(W(raw, 0xb4) == (long)manager && manager[7] == (long)raw && manager[0x30] == (0x55555500 | !(k == 1 || k == 2)) && manager[6] == 0x55555555 && manager[8] == 0x55555555); CHECK(W(raw, 0x60) == g_bank && W(raw, 0x5c) == 0x55555555);
    }
    if (g_bad) { printf("0042e98f FAIL\n"); return 1; }
    printf("0042e98f_TEST PASS\n");
    return 0;
}
