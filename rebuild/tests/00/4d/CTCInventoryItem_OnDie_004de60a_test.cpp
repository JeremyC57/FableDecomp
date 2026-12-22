// Behaviour test for 0x004DE60A, the compiler-generated destructor of CTCActivationReceptorBase: it frees the storage of the vector Triggers (+0x10) and runs ~CTCBase.
// The row's own source is compiled in; `free` is replaced by a counter. The other definitions only satisfy vftables; none of them may run.
#include <stdio.h>
#include <stdlib.h>
static int g_freed = 0;
static void* g_freed_ptr = 0;
extern "C" void __cdecl CountFree(void* p) { if (p) { g_freed++; g_freed_ptr = p; } }
#define free CountFree
#include "../src/compiled/00/4d/CTCInventoryItem_OnDie_004de60a.cpp"
#undef free
#pragma optimize("", on)

static int g_dtor_called = 0;
static void* g_dtor_self = 0;
static void Trap() { printf("FAIL unexpected call\n"); exit(3); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::~CTCBase() { g_dtor_called++; g_dtor_self = this; }
void CTCBase::OnSerialise(CPersistContext&, bool) { Trap(); }
void CTCBase::OnRemove() { Trap(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { Trap(); }
void CTCBase::OnCreate() { Trap(); }
void CTCBase::InitialActivate() { Trap(); }
void CTCBase::OnInitialActivate() { Trap(); }
void CTCBase::RenderUpdate(float) { Trap(); }
bool CTCBase::HasFrameUpdate() const { Trap(); return false; }
void CTCBase::FrameUpdate() { Trap(); }
void CTCBase::BulletTimeFrameUpdate() { Trap(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { Trap(); }
void CTCBase::Copy(const CTCBase&) { Trap(); }
void CTCBase::OnDie() { Trap(); }
void CTCBase::OnKill() { Trap(); }
void CTCBase::OnLevelUnload() { Trap(); }
void CTCBase::OnSetInLimbo(bool) { Trap(); }
bool CTCBase::Validate(CCharString&) const { Trap(); return false; }
bool CTCBase::IsFreeForDeletion() const { Trap(); return false; }
bool CTCBase::IsSerialiseCreatable() const { Trap(); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Trap(); return false; }
bool CTCBase::IsComponentSerialisable() const { Trap(); return false; }
bool CTCBase::IsDriver() const { Trap(); return false; }
bool CTCBase::IsCopyable() const { Trap(); return false; }
void CTCBase::GlobalUpdate(bool) { Trap(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { Trap(); }
static bool Run(void* storage)
{
    static unsigned char raw[sizeof(CTCActivationReceptorBase)];
    CTCActivationReceptorBase* receptor = (CTCActivationReceptorBase*)raw;
    *(void**)(raw + 0x10) = storage;
    g_freed = 0; g_freed_ptr = 0; g_dtor_called = 0; g_dtor_self = 0;
    DestroyCTCActivationReceptorBase(receptor);
    return g_freed == (storage ? 1 : 0) && g_freed_ptr == storage && g_dtor_called == 1 && g_dtor_self == receptor;
}

int main()
{
    static int dummy;
    bool ok = Run(&dummy) && Run(0);
    printf(ok ? "004de60a_TEST PASS\n" : "FAIL\n");
    return ok ? 0 : 1;
}
