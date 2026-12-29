// Behaviour test of 0x004DCEDD, run on the object of the row: the spline, the definition (destroyed with its last user), both pointers, the base
#define ROW "004dcedd"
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
static void __fastcall Destroy(void* self, int) { Did('D', (long)self); }
class CTCLightningOrb;
class CBaseIntelligentPointer;
class CTCBase;
namespace NTCMessages { class CMessageBase; }
class CCharString;
enum ETCInterfaceType { };
class CEnginePrimitivePrepareInfo;
class CTCParamsBase;
class CPersistContext;
class CThing;
namespace NBBBMaths { class CLinearSpline; }
template <class> class CCountedPointer;
class CTCLightningOrb { public: virtual ~CTCLightningOrb(); public: virtual CCharString GetClassTypeName() const; public: virtual ETCInterfaceType GetInterfaceType() const; public: virtual void OnDie(); public: virtual void FrameUpdate(); public: virtual bool HasFrameUpdate() const; public: virtual void OnInitialActivate();  public: char Raw[0x30]; CTCLightningOrb(); friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseIntelligentPointer();  friend int __cdecl ::main(); };
class CTCBase { public: virtual void HandleMessage(NTCMessages::CMessageBase const & a0); public: virtual void GlobalUpdate(bool a0); public: virtual bool IsCopyable() const; public: virtual bool IsDriver() const; public: virtual bool IsComponentSerialisable() const; public: virtual bool IsSerialisableForHeroState() const; public: virtual bool IsSerialiseCreatable() const; public: virtual bool IsFreeForDeletion() const; public: virtual bool Validate(CCharString & a0) const; public: virtual void OnSetInLimbo(bool a0); public: virtual void OnLevelUnload(); public: virtual void OnKill(); public: virtual void Copy(CTCBase const & a0); public: virtual void DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0); public: virtual void BulletTimeFrameUpdate(); public: virtual void RenderUpdate(float a0); public: virtual void InitialActivate(); public: virtual void OnCreate(); public: virtual void ConstructFromParams(CTCParamsBase const & a0); public: virtual void OnRemove(); protected: virtual void OnSerialise(CPersistContext & a0, bool a1); public: CTCBase(CThing & a0); public: virtual ~CTCBase();  friend int __cdecl ::main(); };
class CCharString { public: long v; };
template<> class CCountedPointer<NBBBMaths::CLinearSpline> { public: ~CCountedPointer();  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('p', (long)this); }
CBaseIntelligentPointer::CBaseIntelligentPointer() { }
void __cdecl operator delete(void * a0) { }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const & a0) { }
void CTCBase::GlobalUpdate(bool a0) { }
bool CTCBase::IsCopyable() const { return (bool)0; }
bool CTCBase::IsDriver() const { return (bool)0; }
bool CTCBase::IsComponentSerialisable() const { return (bool)0; }
CCharString CTCLightningOrb::GetClassTypeName() const { return *(CCharString*)0; }
ETCInterfaceType CTCLightningOrb::GetInterfaceType() const { return (ETCInterfaceType)0; }
bool CTCBase::IsSerialisableForHeroState() const { return (bool)0; }
bool CTCBase::IsSerialiseCreatable() const { return (bool)0; }
bool CTCBase::IsFreeForDeletion() const { return (bool)0; }
bool CTCBase::Validate(CCharString & a0) const { return (bool)0; }
void CTCBase::OnSetInLimbo(bool a0) { }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnKill() { }
void CTCLightningOrb::OnDie() { }
void CTCBase::Copy(CTCBase const & a0) { }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0) { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCLightningOrb::FrameUpdate() { }
bool CTCLightningOrb::HasFrameUpdate() const { return (bool)0; }
void CTCBase::RenderUpdate(float a0) { }
void CTCLightningOrb::OnInitialActivate() { }
void CTCBase::InitialActivate() { }
void CTCBase::OnCreate() { }
void CTCBase::ConstructFromParams(CTCParamsBase const & a0) { }
void CTCBase::OnRemove() { }
void CTCBase::OnSerialise(CPersistContext & a0, bool a1) { }
CTCBase::CTCBase(CThing & a0) { }
CTCBase::~CTCBase() { Did('b', (long)this); }
CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer() { Did('s', (long)this); }
void * __cdecl operator new(unsigned int a0) { return (void *)0; }
int main()
{
    struct Holder { CTCLightningOrb Part; ~Holder() { } }; static long m[0x40 / 4], def[2]; static void* table[2] = { 0, (void*)Destroy }; long p = (long)m; def[0] = (long)table;
    for (int users = 3; users >= 0; --users) {
        def[1] = users; m[0x1c / 4] = users ? (long)def : 0; ((Holder*)m)->~Holder(); WAS 's', p + 0x2c); if (users == 1) WAS 'D', (long)def); WAS 'p', p + 0x14); WAS 'p', p + 0x0c); WAS 'b', p); END; CHECK(m[0x1c / 4] == 0 && (!users || def[1] == users - 1));
    }
    if (g_bad) { printf("004dcedd FAIL\n"); return 1; }
    printf("004dcedd_TEST PASS\n");
    return 0;
}
