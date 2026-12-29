// Behaviour test of 0x0056F177, run on the object of the row: the component UI_RING_PIC is made and gets the picture of the statistic from the graphics bank, whose count is back afterwards; a statistic without a picture asks for an empty name
#define ROW "0056f177"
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
static long g_pic, g_manager; static const char* g_wanted;
class CTCInventoryExperience;
namespace NUISystem { class CComponent; }
enum EHeroTrainableStatType { };
class CGraphicDataBank;
template <class> class CCountedPointer;
class CBankFile;
class CCharString;
namespace NUISystem { class CManager; }
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1); public: CCharString const & operator=(char const * a0); public: CCharString();  public: const char* Text; friend int __cdecl ::main(); };
class CTCInventoryExperience { public: NUISystem::CComponent * GetExperienceStatPic(EHeroTrainableStatType a0);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CGraphicDataBank> { public: void ReleaseData();  friend int __cdecl ::main(); };
class CBankFile { public: unsigned long FindIndexBySymbol(CCharString const & a0) const;  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: NUISystem::CComponent * CreateComponent(CCharString const & a0, bool a1); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
void CCountedPointer<CGraphicDataBank>::ReleaseData() { long* p = *(long**)((long*)this + 1); Did('r', *(long*)this, p ? *p : 0); }
unsigned long CBankFile::FindIndexBySymbol(CCharString const & a0) const { Did('F', (long)this, !strcmp(a0.Text, g_wanted)); return 0x77; }
CCharString::~CCharString() { --g_live; }
NUISystem::CComponent * NUISystem::CManager::CreateComponent(CCharString const & a0, bool a1) { Did('C', (long)this, a1); CHECK(!strcmp(a0.Text, "UI_RING_PIC")); return (NUISystem::CComponent*)g_pic; }
CCharString::CCharString(char const * a0, long a1) { Text = a0; ++g_live; CHECK(a1 == -1); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Did('M'); return (NUISystem::CManager*)g_manager; }
CCharString const & CCharString::operator=(char const * a0) { Text = a0; return *this; }
CCharString::CCharString() { Text = ""; ++g_live; }
int main()
{
    static void* table[0x92]; Clear(table, 0x92); SLOT(table, 145, 1); long pic[1] = { (long)table }, info[1], manager[6]; int stat; g_pic = (long)pic; g_manager = (long)manager;
    static const char* const name[11] = { "UI_RING_PIC_PHYSIQUE", "UI_RING_PIC_HEALTH", "UI_RING_PIC_TOUGHNESS", "UI_RING_PIC_SPEED", "UI_RING_PIC_ACCURACY", "UI_RING_PIC_GUILE", "", "", "", "UI_RING_PIC_MAGIC_POWER", "" };
    for (stat = 0; stat < 11; ++stat) for (int counted = 0; counted < 2; ++counted) {
        info[0] = 3; manager[4] = 0x400; manager[5] = counted ? (long)info : 0; g_wanted = name[stat]; g_live = 0; CHECK((long)((CTCInventoryExperience*)0)->GetExperienceStatPic((EHeroTrainableStatType)stat) == (long)pic);
        WAS 'M'); WAS 'C', (long)manager, 0); WAS 'F', 0x400, 1); WAS 'v', (long)pic, 145, 0x77, 0); WAS 'r', 0x400, counted ? 4 : 0); END; CHECK(g_live == 0);
    }
    if (g_bad) { printf("0056f177 FAIL\n"); return 1; }
    printf("0056f177_TEST PASS\n");
    return 0;
}
