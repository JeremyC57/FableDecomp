// Behaviour test for 0x0077C2A0 CTCGraphicAppearanceStaticMeshFadeOutOnProximity `scalar deleting destructor': runs the row's own function: the destructor in line, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCSMFADE_PASS22
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceStaticMeshFadeOutOnProximity.h"
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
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
namespace NGraphicAppearance {
class CTCGraphicAppearance { public: void RegisterComponent(CAGraphicAppearanceComponent& component); void UnregisterComponent(CAGraphicAppearanceComponent& component); };
}
using namespace NGraphicAppearance;
static int g_registered = 0, g_unregistered = 0; static void* g_appearanceSelf = 0; static void* g_component = 0;
void NGraphicAppearance::CTCGraphicAppearance::RegisterComponent(CAGraphicAppearanceComponent& c) { ++g_registered; g_appearanceSelf = this; g_component = &c; }
void NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent(CAGraphicAppearanceComponent& c) { ++g_unregistered; g_appearanceSelf = this; g_component = &c; }
void NGraphicAppearance::CAGraphicAppearanceComponent::GetMeshesUsed(std::vector<CMeshInfo>&) const STUB
void NGraphicAppearance::CAGraphicAppearanceComponent::GetTexturesUsed(std::vector<long>&) const STUB
bool NGraphicAppearance::CAGraphicAppearanceComponent::IsAppearanceSentEveryRenderFrame() STUBR(false)
ETCInterfaceType NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::GetInterfaceType() const { Unexpected(__LINE__); return (ETCInterfaceType)0; }
CCharString NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
bool NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::OnAppearanceDraw(CTCGraphicAppearance&, const CGraphicAppearanceDrawInfo&) STUBR(false)
void NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::OnAppearanceClear() STUB
void NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::GetMeshesUsed(std::vector<CMeshInfo>&) const STUB
typedef NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity CFade;
static unsigned char g_thingMemory[0x98], g_appearanceMemory[16], g_memory[sizeof(CFade)];
static CFade* MakeFade(bool dead)
{
    std::memset(g_memory, 0xaa, sizeof(g_memory)); *(void**)(g_thingMemory + 0x64) = g_appearanceMemory; g_thingMemory[0x91] = dead ? 1 : 0;
    return new (g_memory) CFade(*(CThing*)g_thingMemory);
}
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
int main()
{
    CFade* fade = MakeFade(false);
    CHECK(RunSlot0(fade, 0) == fade && g_freed == 0);
    CHECK(g_unregistered == 1 && g_appearanceSelf == g_appearanceMemory && g_component == g_memory + 0x0c && g_baseDtors == 1 && g_lastBaseDtor == fade);
    fade = MakeFade(true);                                          // a dead owner: the component is not unregistered
    CHECK(RunSlot0(fade, 1) == fade && g_freed == 1 && g_lastFreed == fade);
    CHECK(g_unregistered == 1 && g_baseDtors == 2);
    std::printf(g_failed ? "0077c2a0_TEST FAIL\n" : "0077c2a0_TEST PASS\n");
    return g_failed;
}
