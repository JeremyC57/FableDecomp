// Behaviour test for 0x0079DC90 CTCBulletTime::`scalar deleting destructor': runs the row's own function: ~CTCBulletTime (0x0079D110, in the same object), then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
class CThing { public: unsigned char body[0x98]; };
class CWorld { public: unsigned char body[0x70]; };
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo; class CBaseObject;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The class table in the row's object refers to every virtual function of the class (separate rows in retail): stubs for the link
void CTCBase::OnSerialise(CPersistContext&, bool) STUB
void CTCBase::OnRemove() STUB
void CTCBase::ConstructFromParams(const CTCParamsBase&) STUB
void CTCBase::OnCreate() STUB
void CTCBase::InitialActivate() STUB
void CTCBase::OnInitialActivate() STUB
void CTCBase::RenderUpdate(float) STUB
bool CTCBase::HasFrameUpdate() const STUBR(false)
void CTCBase::FrameUpdate() STUB
void CTCBase::BulletTimeFrameUpdate() STUB
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) STUB
void CTCBase::Copy(const CTCBase&) STUB
void CTCBase::OnDie() STUB
void CTCBase::OnKill() STUB
void CTCBase::OnLevelUnload() STUB
void CTCBase::OnSetInLimbo(bool) STUB
bool CTCBase::Validate(CCharString&) const STUBR(false)
bool CTCBase::IsFreeForDeletion() const STUBR(false)
bool CTCBase::IsSerialiseCreatable() const STUBR(false)
bool CTCBase::IsSerialisableForHeroState() const STUBR(false)
bool CTCBase::IsComponentSerialisable() const STUBR(false)
bool CTCBase::IsDriver() const STUBR(false)
bool CTCBase::IsCopyable() const STUBR(false)
void CTCBase::GlobalUpdate(bool) STUB
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) STUB
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static int g_bases = 0, g_baseDtors = 0; static void* g_lastBaseDtor = 0; static CThing* g_baseThing = 0;
CTCBase::CTCBase(CThing& thing) { ++g_bases; g_baseThing = &thing; ParentThing = &thing; ToBeRemoved = false; IsInGlobalUpdateTCs = false; }
CTCBase::~CTCBase() { ++g_baseDtors; g_lastBaseDtor = this; }
static CWorld g_world; static CThing g_thing;
CWorld& CTCBase::GetWorld() const { return g_world; }
CCharString::~CCharString() { }
class CDefStringTable { public: CCharString GetString(long id) const; };
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long id) const { Unexpected(__LINE__); return GetString(id); }
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); void* data; };
static int g_pointerDtors = 0;
CBaseIntelligentPointer::CBaseIntelligentPointer() STUB
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_pointerDtors; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return 0; }
void CBaseIntelligentPointer::SetPItem(CBaseObject*) STUB
class CTCSoundPlayer { public: void StopAttachedSound(unsigned long); };
void CTCSoundPlayer::StopAttachedSound(unsigned long) STUB
namespace NParticleEngine { class CParticleEmitter { public: void Kill(); }; void CParticleEmitter::Kill() STUB }
static int g_slowdowns = 0, g_fades = 0; static void* g_key = 0; static void* g_filter = 0; static float g_seconds = -1.0f;
class CBulletTimeManager { public: void RemoveBulletTimeSlowdownMultiplier(void* key); };
void CBulletTimeManager::RemoveBulletTimeSlowdownMultiplier(void* key) { ++g_slowdowns; g_key = key; }
class CEnvironmentSpellEffectInterpolator { public: void ScreenFilterFadeOut(float seconds, void* filter); };
void CEnvironmentSpellEffectInterpolator::ScreenFilterFadeOut(float seconds, void* filter) { ++g_fades; g_seconds = seconds; g_filter = filter; }
class CTCBulletTime : public CTCBase { public:
    CTCBulletTime(CThing& thing) : CTCBase(thing) { }
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBulletTime();                               // 0x0079D110, in the row's object
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
private:
    unsigned long PlaySoundW(const CCharString& name, bool loop);
};
unsigned long CTCBulletTime::PlaySoundW(const CCharString&, bool) STUBR(0)
ETCInterfaceType CTCBulletTime::GetInterfaceType() const { Unexpected(__LINE__); return (ETCInterfaceType)0; }
CCharString CTCBulletTime::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
bool CTCBulletTime::HasFrameUpdate() const STUBR(false)
void CTCBulletTime::FrameUpdate() STUB
void CTCBulletTime::OnKill() STUB
void CTCBulletTime::OnRemove() STUB
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
static unsigned char g_memory[0x58];
// No sound component, a cutscene that cancelled the spell (the filter goes at once, no end sound), no looping effect
static void* MakeSpell()
{
    std::memset(g_memory, 0, sizeof(g_memory)); CTCBulletTime* spell = new (g_memory) CTCBulletTime(g_thing);
    *(void**)(g_memory + 0x50) = &g_filter; g_memory[0x56] = 1; g_seconds = -1.0f; return spell;
}
int main()
{
    static unsigned char environment[0x1968], effects[4], manager[4];
    *(void**)(g_world.body + 0x68) = manager; *(void**)(g_world.body + 0x18) = environment; *(void**)(environment + 0x1964) = effects;
    for (int i = 0; i < 3; ++i) {
        void* spell = MakeSpell();
        CHECK(RunSlot0(spell, i) == spell);
        CHECK(g_slowdowns == i + 1 && g_key == spell && g_fades == i + 1 && g_seconds == 0.0f && g_filter == &g_filter);
        CHECK(g_pointerDtors == 3 * (i + 1) && g_baseDtors == i + 1 && g_lastBaseDtor == spell && g_freed == (i == 0 ? 0 : 1));
    }
    CHECK(g_lastFreed == g_memory);
    std::printf(g_failed ? "0079dc90_TEST FAIL\n" : "CLandscapeBackgroundPatch_0079dc90_TEST PASS\n");
    return g_failed;
}
